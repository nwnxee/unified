#pragma once

// FastRegExp core: the engine's RegExpMatch / RegExpIterate / RegExpReplace semantics on Boost.Regex, with a cache of
// compiled expressions. No NWNX dependencies, so it can be tested on its own against std::regex.

#include <boost/regex.hpp>

#include <algorithm>
#include <cstdint>
#include <iterator>
#include <list>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace FastRegExp
{

// NWScript REGEXP_* (syntax) flags, as in nwscript.nss.
constexpr int32_t REGEXP_ECMASCRIPT = 0;
constexpr int32_t REGEXP_BASIC      = 1;
constexpr int32_t REGEXP_EXTENDED   = 2;
constexpr int32_t REGEXP_AWK        = 4;
constexpr int32_t REGEXP_GREP       = 8;
constexpr int32_t REGEXP_EGREP      = 16;
constexpr int32_t REGEXP_ICASE      = 32;
constexpr int32_t REGEXP_NOSUBS     = 64;
constexpr int32_t REGEXP_GRAMMAR_MASK = REGEXP_BASIC | REGEXP_EXTENDED | REGEXP_AWK | REGEXP_GREP | REGEXP_EGREP;
constexpr int32_t REGEXP_SYNTAX_MASK  = REGEXP_GRAMMAR_MASK | REGEXP_ICASE | REGEXP_NOSUBS;

// NWScript REGEXP_MATCH_* and REGEXP_FORMAT_* flags, as in nwscript.nss.
constexpr int32_t REGEXP_MATCH_NOT_BOL      = 1;
constexpr int32_t REGEXP_MATCH_NOT_EOL      = 2;
constexpr int32_t REGEXP_MATCH_NOT_BOW      = 4;
constexpr int32_t REGEXP_MATCH_NOT_EOW      = 8;
constexpr int32_t REGEXP_MATCH_ANY          = 16;
constexpr int32_t REGEXP_MATCH_NOT_NULL     = 32;
constexpr int32_t REGEXP_MATCH_CONTINUOUS   = 64;
constexpr int32_t REGEXP_MATCH_PREV_AVAIL   = 128;
constexpr int32_t REGEXP_FORMAT_DEFAULT     = 0;
constexpr int32_t REGEXP_FORMAT_SED         = 256;
constexpr int32_t REGEXP_FORMAT_NO_COPY     = 512;
constexpr int32_t REGEXP_FORMAT_FIRST_ONLY  = 1024;

using Regex = boost::regex;
using RegexPtr = std::shared_ptr<const Regex>;

// Error text as the engine reports it. The engine's std::regex (libstdc++) throws with a message for the place it
// failed; Boost reports a code, so each code gets the engine's message for its most common cause (e.g. "[" ->
// "Unexpected character in bracket expression.", "(" -> "Parenthesis is not closed.").
inline const char* ErrorText(boost::regex_constants::error_type code)
{
    namespace rc = boost::regex_constants;
    switch (code)
    {
        case rc::error_collate:        return "Invalid collate element.";
        case rc::error_ctype:          return "Invalid character class.";
        case rc::error_escape:         return "Unexpected end of regex when escaping.";
        case rc::error_backref:        return "Back-reference index exceeds current sub-expression count.";
        case rc::error_brack:          return "Unexpected character in bracket expression.";
        case rc::error_paren:          return "Parenthesis is not closed.";
        case rc::error_brace:          return "Unexpected end of regex when in brace expression.";
        case rc::error_badbrace:       return "Invalid range in brace expression.";
        case rc::error_range:          return "Invalid range in bracket expression.";
        case rc::error_space:          return "Insufficient memory to compile regular expression";
        case rc::error_badrepeat:      return "Nothing to repeat before a quantifier.";
        case rc::error_complexity:     return "Matching would exceed the maximum regex complexity";
        case rc::error_stack:          return "Insufficient memory to determine regex match";
        case rc::error_perl_extension: return "Invalid special open parenthesis.";
        default:                       return nullptr; // Other Boost-only codes: Boost's own message.
    }
}

// REGEXP_* -> Boost syntax options. The engine doesn't reject more than one grammar; libstdc++ then reads the
// expression by the first of basic, extended, grep, egrep, awk that is set, so the same order is used here.
inline void ToSyntaxFlags(int32_t nSyntaxFlags, Regex::flag_type& flags)
{
    int32_t grammar = nSyntaxFlags & REGEXP_GRAMMAR_MASK;
    for (int32_t g : {REGEXP_BASIC, REGEXP_EXTENDED, REGEXP_GREP, REGEXP_EGREP, REGEXP_AWK})
    {
        if (grammar & g)
        {
            grammar = g;
            break;
        }
    }

    switch (grammar)
    {
        // ECMAScript as std::regex reads it: ^ and $ only at the ends of the input (no multiline), and . does not
        // match a line break. (Boost's Perl syntax is a superset: it also accepts look-behind, named groups, etc.)
        default:                flags = Regex::ECMAScript | Regex::no_mod_m | Regex::no_mod_s; break;
        case REGEXP_BASIC:      flags = Regex::basic;    break;
        case REGEXP_EXTENDED:   flags = Regex::extended; break;
        case REGEXP_AWK:        flags = Regex::awk;      break;
        case REGEXP_GREP:       flags = Regex::grep;     break;
        case REGEXP_EGREP:      flags = Regex::egrep;    break;
    }

    if (nSyntaxFlags & REGEXP_ICASE)  flags |= Regex::icase;
    if (nSyntaxFlags & REGEXP_NOSUBS) flags |= Regex::nosubs;
}

// REGEXP_MATCH_* / REGEXP_FORMAT_* -> Boost match flags (the format syntax itself is handled by Formatter).
inline boost::match_flag_type ToMatchFlags(int32_t nMatchFlags)
{
    // The engine's std::regex takes the first alternative that matches for every grammar, also the POSIX ones
    // (REGEXP_EXTENDED: "a|ab" on "abc" is "a"), where Boost would take the longest: match_perl keeps the engine's rule.
    boost::match_flag_type flags = boost::match_default | boost::match_perl;

    // PREV_AVAIL says the character before the input may be read. Script strings have nothing before them (the
    // engine reads past the start of its buffer), so it is taken only for what it also does: ignore NOT_BOL / NOT_BOW.
    if (nMatchFlags & REGEXP_MATCH_PREV_AVAIL)
        nMatchFlags &= ~(REGEXP_MATCH_NOT_BOL | REGEXP_MATCH_NOT_BOW);

    // In ECMAScript mode ^ and $ are compiled as start / end of buffer (no_mod_m), which Boost checks with
    // match_not_bob / match_not_eob rather than match_not_bol / match_not_eol: set both.
    if (nMatchFlags & REGEXP_MATCH_NOT_BOL)     flags |= boost::match_not_bol | boost::match_not_bob;
    if (nMatchFlags & REGEXP_MATCH_NOT_EOL)     flags |= boost::match_not_eol | boost::match_not_eob;
    if (nMatchFlags & REGEXP_MATCH_NOT_BOW)     flags |= boost::match_not_bow;
    if (nMatchFlags & REGEXP_MATCH_NOT_EOW)     flags |= boost::match_not_eow;
    if (nMatchFlags & REGEXP_MATCH_ANY)         flags |= boost::match_any;
    if (nMatchFlags & REGEXP_MATCH_NOT_NULL)    flags |= boost::match_not_null;
    if (nMatchFlags & REGEXP_MATCH_CONTINUOUS)  flags |= boost::match_continuous;
    if (nMatchFlags & REGEXP_FORMAT_NO_COPY)    flags |= boost::format_no_copy;
    if (nMatchFlags & REGEXP_FORMAT_FIRST_ONLY) flags |= boost::format_first_only;
    return flags;
}

// Replacement text as std::match_results::format builds it (libstdc++): ECMAScript rules by default
// ($$, $&, $`, $', $n, $nn; a backslash is literal), or sed rules (&, \n) with REGEXP_FORMAT_SED. Boost's own
// default format is Perl's, which also treats backslashes as escapes, so it isn't used.
struct Formatter
{
    const std::string* m_format;
    bool m_sed;

    template <typename Match, typename OutputIt>
    OutputIt operator()(const Match& m, OutputIt out, boost::match_flag_type) const
    {
        auto output = [&](std::size_t idx)
        {
            if (idx < m.size() && m[idx].matched)
                out = std::copy(m[idx].first, m[idx].second, out);
        };

        auto first = m_format->cbegin();
        const auto last = m_format->cend();

        if (m_sed)
        {
            // & is the match; \n (one digit) is group n; a backslash before anything else is copied as it is and
            // the character after it is read normally (so "\\\\" gives two backslashes), as the engine does.
            while (first != last)
            {
                if (*first == '&')
                {
                    output(0);
                    ++first;
                }
                else if (*first == '\\')
                {
                    if (++first != last && *first >= '0' && *first <= '9')
                        output(static_cast<std::size_t>(*first++ - '0'));
                    else
                        *out++ = '\\';
                }
                else
                    *out++ = *first++;
            }
            return out;
        }

        while (true)
        {
            auto next = std::find(first, last, '$');
            if (next == last)
                break;

            out = std::copy(first, next, out);

            if (++next == last)
                *out++ = '$';
            else if (*next == '$')
            {
                *out++ = '$';
                ++next;
            }
            else if (*next == '&')
            {
                output(0);
                ++next;
            }
            else if (*next == '`')
            {
                const auto& pre = m.prefix();
                if (pre.matched)
                    out = std::copy(pre.first, pre.second, out);
                ++next;
            }
            else if (*next == '\'')
            {
                const auto& suf = m.suffix();
                if (suf.matched)
                    out = std::copy(suf.first, suf.second, out);
                ++next;
            }
            else if (*next >= '0' && *next <= '9')
            {
                std::size_t num = static_cast<std::size_t>(*next - '0');
                if (++next != last && *next >= '0' && *next <= '9')
                {
                    num = num * 10 + static_cast<std::size_t>(*next - '0');
                    ++next;
                }
                if (num < m.size())
                    output(num);
            }
            else
                *out++ = '$';

            first = next;
        }

        return std::copy(first, last, out);
    }
};

// Least-recently-used cache of compiled expressions, keyed by expression and syntax flags. Failed compiles are cached
// too (with their error), so a bad expression in a loop isn't compiled again each time.
class Cache
{
public:
    explicit Cache(std::size_t capacity = 256) : m_capacity(capacity) {}

    void SetCapacity(std::size_t capacity) { m_capacity = capacity; Trim(); }
    std::size_t Capacity() const { return m_capacity; }
    std::size_t Size() const { return m_map.size(); }
    void Clear() { m_map.clear(); m_lru.clear(); }

    // The compiled expression, or nullptr with sError set.
    RegexPtr Get(const std::string& sRegExp, int32_t nSyntaxFlags, std::string& sError)
    {
        nSyntaxFlags &= REGEXP_SYNTAX_MASK;
        std::string key(reinterpret_cast<const char*>(&nSyntaxFlags), sizeof(nSyntaxFlags));
        key += sRegExp;

        if (m_capacity > 0)
        {
            auto it = m_map.find(key);
            if (it != m_map.end())
            {
                m_lru.splice(m_lru.begin(), m_lru, it->second);
                sError = it->second->error;
                return it->second->regex;
            }
        }

        Entry entry;
        entry.regex = Compile(sRegExp, nSyntaxFlags, entry.error);
        sError = entry.error;
        RegexPtr result = entry.regex;

        if (m_capacity > 0)
        {
            entry.key = std::move(key);
            m_lru.push_front(std::move(entry));
            m_map.emplace(m_lru.front().key, m_lru.begin());
            Trim();
        }
        return result;
    }

    static RegexPtr Compile(const std::string& sRegExp, int32_t nSyntaxFlags, std::string& sError)
    {
        Regex::flag_type flags;
        ToSyntaxFlags(nSyntaxFlags, flags);

        try
        {
            return std::make_shared<const Regex>(sRegExp, flags);
        }
        catch (const boost::regex_error& e)
        {
            const char* text = ErrorText(e.code());
            sError = text ? text : e.what();
        }
        catch (const std::exception& e)
        {
            sError = e.what();
        }
        return nullptr;
    }

private:
    struct Entry
    {
        std::string key;
        RegexPtr regex;
        std::string error;
    };

    void Trim()
    {
        while (m_map.size() > m_capacity && !m_lru.empty())
        {
            m_map.erase(m_lru.back().key);
            m_lru.pop_back();
        }
    }

    std::size_t m_capacity;
    std::list<Entry> m_lru;
    std::unordered_map<std::string, std::list<Entry>::iterator> m_map;
};

using Groups = std::vector<std::string>;

template <typename Match>
inline Groups ToGroups(const Match& m)
{
    Groups groups;
    groups.reserve(m.size());
    for (std::size_t i = 0; i < m.size(); ++i)
        groups.emplace_back(m[i].matched ? m[i].str() : std::string());
    return groups;
}

// RegExpMatch: the first match anywhere in sValue (a search, not a whole-string match): the match, then each group.
// Empty when there is no match. false (with sError) on an error.
inline bool Match(const Regex& re, const std::string& sValue, int32_t nMatchFlags, Groups& result, std::string& sError)
{
    try
    {
        boost::smatch m;
        result.clear();
        if (boost::regex_search(sValue, m, re, ToMatchFlags(nMatchFlags)))
            result = ToGroups(m);
        return true;
    }
    catch (const std::exception& e)
    {
        sError = e.what();
        return false;
    }
}

// RegExpIterate: every match, each as the match and then each group.
inline bool Iterate(const Regex& re, const std::string& sValue, int32_t nMatchFlags, std::vector<Groups>& result, std::string& sError)
{
    try
    {
        result.clear();
        boost::sregex_iterator it(sValue.begin(), sValue.end(), re, ToMatchFlags(nMatchFlags)), end;
        for (; it != end; ++it)
            result.emplace_back(ToGroups(*it));
        return true;
    }
    catch (const std::exception& e)
    {
        sError = e.what();
        return false;
    }
}

// RegExpReplace: every match (or the first, with REGEXP_FORMAT_FIRST_ONLY) replaced by sReplacement.
inline bool Replace(const Regex& re, const std::string& sValue, const std::string& sReplacement, int32_t nMatchFlags, std::string& result, std::string& sError)
{
    try
    {
        result.clear();
        result.reserve(sValue.size());
        Formatter fmt{&sReplacement, (nMatchFlags & REGEXP_FORMAT_SED) != 0};
        boost::regex_replace(std::back_inserter(result), sValue.cbegin(), sValue.cend(), re, fmt, ToMatchFlags(nMatchFlags));
        return true;
    }
    catch (const std::exception& e)
    {
        sError = e.what();
        return false;
    }
}

} // namespace FastRegExp
