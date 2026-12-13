#if defined(NWNX_SQL_POSTGRESQL_SUPPORT)

#include "nwnx.hpp"
#include <poll.h>
#include <iostream>
#include <cstdlib>
#include <memory>

#include "PostgreSQL.hpp"
using namespace NWNXLib;

static bool s_nextQueryBinaryResults;

NWNX_EXPORT ArgumentStack PostgreSQL_SetNextQueryResultsBinaryMode(ArgumentStack&&)
{
    LOG_DEBUG("Next query only: Results will be returned in binary mode.");
    s_nextQueryBinaryResults = true;
    return {};
}

namespace SQL {

PostgreSQL::PostgreSQL()
{
    // Not sure if we need to do anything here.
}

PostgreSQL::~PostgreSQL()
{
    PQfinish(m_conn);
}

void PostgreSQL::Connect()
{
    const std::string host = "host=" + Config::Get<std::string>("HOST", "localhost");
    const std::string user = "user=" + *Config::Get<std::string>("USERNAME");
    const std::string pass = "password=" + *Config::Get<std::string>("PASSWORD");
    const std::string sslmode = "sslmode=" + Config::Get<std::string>("SSL_MODE", "disable");

    // Database technically is optional.  If not given, it will connect to the default
    // database of the given USERNAME.
    const auto DB = Config::Get<std::string>("DATABASE");
    if (DB)
    {
        LOG_DEBUG("DB set to %s", (*DB));
    }
    const std::string db   = DB ? "dbname=" + (*DB) : std::string();

    const std::string port = "port=" + Config::Get<std::string>("PORT", "5432");

    // Build the connection string. It is logged before the password is added.
    std::string connectString = host + " " + port + " " + db + " " + user + " " + sslmode;

    LOG_INFO("Connect String:  %s", connectString);

    connectString += " " + pass;

    // A reconnect replaces the old connection.
    PQfinish(m_conn);

    // Connect attempt
    m_conn = PQconnectdb(connectString.c_str());

    if (PQstatus(m_conn) != CONNECTION_OK)
    {
        // A failed attempt still returns a connection object, which holds the reason.
        const std::string error = m_conn ? PQerrorMessage(m_conn) : "out of memory";
        PQfinish(m_conn);
        m_conn = nullptr;
        throw std::runtime_error("Error connecting to Postgres DB: " + error);
    }

    s_nextQueryBinaryResults = false;

    if (auto charset = Config::Get<std::string>("CHARACTER_SET"))
    {
        LOG_INFO("Connection character set is '%s'", *charset);
        if (PQsetClientEncoding(m_conn, charset->c_str()) != 0)
        {
            // Don't keep a connection that has the wrong encoding.
            const std::string error = PQerrorMessage(m_conn);
            PQfinish(m_conn);
            m_conn = nullptr;
            throw std::runtime_error("unable to set connection character set: " + error);
        }
    }
}

bool PostgreSQL::IsConnected()
{
    /*
     * This must not run a query: one between an unnamed prepare and its execute resets the
     * unnamed statement. So look at the connection itself. Between queries the socket is only
     * readable when the server has sent something on its own: a notice, or its goodbye when it
     * closes the connection (a restart, an idle timeout, pg_terminate_backend). Read while there
     * is something to read; PQconsumeInput() fails once it reaches the close. Nothing here waits.
     */
    bool bConnected = m_conn != nullptr && PQstatus(m_conn) == CONNECTION_OK;

    while (bConnected)
    {
        pollfd pfd = { PQsocket(m_conn), POLLIN, 0 };
        if (poll(&pfd, 1, 0) <= 0)
            break;

        bConnected = PQconsumeInput(m_conn) != 0 && PQstatus(m_conn) == CONNECTION_OK;
    }

    if (!bConnected)
    {
        LOG_WARNING("Disconnected state identified.");
    }
    return bConnected;
}

bool PostgreSQL::PrepareQuery(const Query& query)
{
    LOG_DEBUG("Preparing query %s\n", query);

    m_affectedRows = -1;

    PGresult *res = PQprepare(m_conn,      // connection
                        "",                // statement name, blank in this case.
                        query.c_str(),     // query string
                        0,                 // number of parameter types given below
                        nullptr);          // param types (null: the server infers them)

    if (res == nullptr)
    {
        // No result at all: out of memory, or the command could not be sent (connection lost).
        m_lastError.assign(PQerrorMessage(m_conn));
        LOG_WARNING("Query '%s' could not be prepared: '%s'", query, m_lastError);
        return false;
    }

    if (PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        // The message belongs to the result, so copy it before the result is cleared.
        m_lastError.assign(PQresultErrorMessage(res));
        PQclear(res);
        LOG_WARNING("Query '%s' failed due to error '%s'", query, m_lastError);

        return false;
    }

    PQclear(res);

    // Ask the server how many parameters the statement takes. Counting "$n" in the query text
    // gets it wrong when a parameter is used twice or "$1" appears inside a string.
    res = PQdescribePrepared(m_conn, "");

    if (res == nullptr || PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        m_lastError.assign(res ? PQresultErrorMessage(res) : PQerrorMessage(m_conn));
        PQclear(res);
        LOG_WARNING("Query '%s' could not be described: '%s'", query, m_lastError);
        return false;
    }

    m_paramCount = PQnparams(res);
    PQclear(res);

    LOG_DEBUG("Detected %d parameters.", m_paramCount);

    m_params.resize(m_paramCount);
    m_formats.resize(m_paramCount);
    m_lengths.resize(m_paramCount);

    return true;
}

std::optional<ResultSet> PostgreSQL::ExecuteQuery()
{

    m_affectedRows = -1;

    // libpq wants one C string per parameter, or null for SQL NULL. Text parameters point straight at m_params.
    std::vector<const char*> paramValues(m_params.size(), nullptr);

    // Escaped bytea values come from libpq's allocator; they are owned here until the query has run.
    std::vector<std::unique_ptr<unsigned char, void(*)(void*)>> escapedValues;

    if (m_paramCount > 0)
    {
        LOG_DEBUG("Preparing query with %d parameters", m_paramCount);

        for (size_t i = 0; i < m_params.size(); i++)
        {
            if (!m_params[i])
                continue;

            if (m_formats[i] == 1)
            {
                size_t toLen;
                unsigned char* escaped = PQescapeByteaConn(m_conn,
                    (const unsigned char*) m_params[i]->c_str(), m_params[i]->size(), &toLen);
                if (escaped == nullptr)
                {
                    m_lastError.assign(PQerrorMessage(m_conn));
                    return std::optional<ResultSet>();
                }
                escapedValues.emplace_back(escaped, PQfreemem);
                paramValues[i] = (const char*) escaped;
            }
            else
            {
                paramValues[i] = m_params[i]->c_str();
            }
        }
    }

    PGresult *res = PQexecPrepared(
        m_conn,                                 // connection
        "",                                     // statement name (same as in the prepare above)
        m_paramCount,                           // m_paramCount from previous
        paramValues.data(),                     // param data
        // NB: Both of these are null; all data passed in is text mode.
        //     bytea data gets escaped automatically by setting m_format[i] in PrepareBinary().
        nullptr,                                // param lengths - only for binary data
        nullptr,                                // param formats - server will infer text
        0);                                     // result format, 0=text, 1=binary

    // Rows returned - collect and pass on
    if (PQresultStatus(res) == PGRES_TUPLES_OK)
    {
        ResultSet results;
        const size_t rows = PQntuples(res);
        const size_t cols = PQnfields(res);
        LOG_DEBUG("Returning %d rows of %d columns.", rows, cols);

        for(int i=0; i<(int)rows; i++)
        {
            ResultRow row;
            row.reserve(cols);
            for (int j=0; j<(int)cols; j++)
            {
                const unsigned char* ptr = (unsigned char*) PQgetvalue(res, i, j);
                size_t ptrLen = PQgetlength(res, i, j);
                if (j == 0 && s_nextQueryBinaryResults)
                {
                    LOG_DEBUG("Forcefully unescaping query result column %d.", j);
                    size_t unescapedLen = 0;
                    unsigned char* unescaped = PQunescapeBytea(ptr, &unescapedLen);
                    if (unescaped != nullptr)
                    {
                        // The row keeps its own copy; the unescaped buffer is libpq's to free.
                        row.emplace_back(Result((char*) unescaped, unescapedLen));
                        PQfreemem(unescaped);
                        continue;
                    }
                    LOG_WARNING("Could not unescape query result column %d; returning it as text.", j);
                }

                row.emplace_back(Result((char*) ptr, ptrLen));
            }
            results.push(row);
        }

        // Always disable binary mode, even if no columns with it were read.
        s_nextQueryBinaryResults = false;

        PQclear(res);
        return std::make_optional<ResultSet>(std::move(results)); // Succeeded query, succeeded results.
    }

    // DML that doesn't return rows (inserts, updates, etc.)
    // Capture the rows affected if applicable.
    if (PQresultStatus(res) == PGRES_COMMAND_OK)
    {
        LOG_DEBUG("Fetching rows affected by command.");
        const char *cnt = PQcmdTuples(res);
        if (*cnt != '\0')
        {
            m_affectedRows = atoi(cnt);
        }
        PQclear(res);
        return std::make_optional<ResultSet>(ResultSet()); // Succeeded query, no results.
    }

    // Else.. something unexpected happened.

    // There is no result (or no primary message in it) when the command could not be sent,
    // for example on a lost connection. The connection has the message then.
    const char* error = PQresultErrorField(res, PG_DIAG_MESSAGE_PRIMARY);

    if (error == nullptr || *error == '\0')
    {
        error = PQerrorMessage(m_conn);
    }

    if (error == nullptr || *error == '\0')
    {
        // No valid error.
        error = "Undefined/unknown";
    }

    // Save a copy of the error.  In PgSQL, the error comes from the result we got from the server,
    // which we're about to clear.
    m_lastError.assign(error);

    PQclear(res);
    return std::optional<ResultSet>();
}

// Parameters are just passed as strings.  PgSQL figures out what it's supposed to be and casts if necessary.
void PostgreSQL::PrepareInt(int32_t position, int32_t value)
{
    ASSERT_OR_THROW(position >= 0);
    LOG_DEBUG("Assigning position %d to value '%d'", position, value);
    m_params[position] = std::to_string(value);
    m_formats[position] = 0;
}
void PostgreSQL::PrepareFloat(int32_t position, float value)
{
    ASSERT_OR_THROW(position >= 0);
    LOG_DEBUG("Assigning position %d to value '%f'", position, value);
    m_params[position] = std::to_string(value);
    m_formats[position] = 0;
}
void PostgreSQL::PrepareString(int32_t position, const std::string& value)
{
    ASSERT_OR_THROW(position >= 0);
    LOG_DEBUG("Assigning position %d to value '%s'", position, value);
    m_params[position] = value;
    m_formats[position] = 0;
}

void PostgreSQL::PrepareBinary(int32_t position, const std::vector<uint8_t> &value)
{
    ASSERT_OR_THROW(position >= 0);
    LOG_DEBUG("Assigning position %d to value '%s'", position, value.data());
    m_params[position] = std::string(value.begin(), value.end());
    m_lengths[position] = value.size();
    m_formats[position] = 1;
}
void PostgreSQL::PrepareNULL(int32_t position)
{
    ASSERT_OR_THROW(position >= 0);
    LOG_DEBUG("Assigning position %d to value NULL", position);
    m_params[position] = std::nullopt;
    m_formats[position] = 0;
}

int PostgreSQL::GetAffectedRows()
{
    return m_affectedRows;
}

std::string PostgreSQL::GetLastError(bool bClear)
{
    // This might be overkill, but copy the string here so the class stored string can be cleared
    // before returning.
    std::string temp = m_lastError;
    if (bClear)
        m_lastError.clear();
    return temp;
}

int32_t PostgreSQL::GetPreparedQueryParamCount()
{
    return m_paramCount;
}

void PostgreSQL::DestroyPreparedQuery()
{
    // No way or need to deallocate the anonymous prepared statement in PgSQL.

    // Force deallocation
    std::vector<std::optional<std::string>>().swap(m_params);
    m_paramCount = 0;

    s_nextQueryBinaryResults = false;
}

}
#endif
