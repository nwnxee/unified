#pragma once

// FastRegExp core: the engine's RegExpMatch / RegExpIterate / RegExpReplace semantics on Boost.Regex, with a cache of
// compiled expressions. No NWNX dependencies, so it can be tested on its own against std::regex.

#include <boost/regex.hpp>

#include <algorithm>
#include <cstdint>
#include <iterator>
#include <list>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace FastRegExp
{

// NWScript REGEXP_* (syntax) flags, as in nwscript.nss.
namespace SyntaxFlag
{
    constexpr int32_t ECMAScript  = 0;  // REGEXP_ECMASCRIPT
    constexpr int32_t Basic       = 1;  // REGEXP_BASIC
    constexpr int32_t Extended    = 2;  // REGEXP_EXTENDED
    constexpr int32_t Awk         = 4;  // REGEXP_AWK
    constexpr int32_t Grep        = 8;  // REGEXP_GREP
    constexpr int32_t EGrep       = 16; // REGEXP_EGREP
    constexpr int32_t ICase       = 32; // REGEXP_ICASE
    constexpr int32_t NoSubs      = 64; // REGEXP_NOSUBS
    constexpr int32_t GrammarMask = Basic | Extended | Awk | Grep | EGrep;
    constexpr int32_t Mask        = GrammarMask | ICase | NoSubs;
}

// NWScript REGEXP_MATCH_* and REGEXP_FORMAT_* flags, as in nwscript.nss.
namespace MatchFlag
{
    constexpr int32_t NotBol          = 1;    // REGEXP_MATCH_NOT_BOL
    constexpr int32_t NotEol          = 2;    // REGEXP_MATCH_NOT_EOL
    constexpr int32_t NotBow          = 4;    // REGEXP_MATCH_NOT_BOW
    constexpr int32_t NotEow          = 8;    // REGEXP_MATCH_NOT_EOW
    constexpr int32_t Any             = 16;   // REGEXP_MATCH_ANY
    constexpr int32_t NotNull         = 32;   // REGEXP_MATCH_NOT_NULL
    constexpr int32_t Continuous      = 64;   // REGEXP_MATCH_CONTINUOUS
    constexpr int32_t PrevAvail       = 128;  // REGEXP_MATCH_PREV_AVAIL
    constexpr int32_t FormatDefault   = 0;    // REGEXP_FORMAT_DEFAULT
    constexpr int32_t FormatSed       = 256;  // REGEXP_FORMAT_SED
    constexpr int32_t FormatNoCopy    = 512;  // REGEXP_FORMAT_NO_COPY
    constexpr int32_t FormatFirstOnly = 1024; // REGEXP_FORMAT_FIRST_ONLY
}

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

// REGEXP_* -> Boost syntax options. The engine adds ECMAScript to whatever grammar is asked for, and libstdc++ then reads
// them all as ECMAScript (see TranslateExpression for what is left of basic and grep), so Boost's POSIX modes aren't used.
inline Regex::flag_type ToSyntaxFlags(int32_t nSyntaxFlags)
{
    // ECMAScript as std::regex reads it: ^ and $ only at the ends of the input (no multiline), and . does not
    // match a line break. (Boost's Perl syntax is a superset: it also accepts look-behind, named groups, etc.)
    Regex::flag_type flags = Regex::ECMAScript | Regex::no_mod_m | Regex::no_mod_s;
    if (nSyntaxFlags & SyntaxFlag::ICase)  flags |= Regex::icase;
    if (nSyntaxFlags & SyntaxFlag::NoSubs) flags |= Regex::nosubs;
    return flags;
}

// An expression as the engine reads it, rewritten for Boost's Perl syntax, where many escapes mean something
// else (\v: any vertical space, \< and \>: word boundaries, \u: an upper case letter, \a, \h, \A, \Q...). In the engine
// (libstdc++) an escape that isn't one of its own is the character itself. Anything the engine has an error for is left
// to Boost, except a bad \u, which would be read as Boost's, and a bad interval in basic and grep.
// The grammars are all read as ECMAScript, but with basic or grep \( and \) are the same as ( and ), and an interval
// starts with \{ or { and ends with \} only. Of more than one grammar the engine takes the first of basic, extended, awk,
// grep, egrep.
inline std::string TranslateExpression(const std::string& sRegExp, int32_t nSyntaxFlags)
{
    const bool bBasic = (nSyntaxFlags & SyntaxFlag::Basic) ||
        (nSyntaxFlags & (SyntaxFlag::Extended | SyntaxFlag::Awk | SyntaxFlag::Grep)) == SyntaxFlag::Grep;
    std::string out;
    out.reserve(sRegExp.size() + 16);

    auto literal = [&](unsigned char c)
    {
        static const char hex[] = "0123456789abcdef";
        out += "\\x";
        out += hex[c >> 4];
        out += hex[c & 15];
    };
    // The value of the nDigits hex digits at pos, or -1.
    auto hexValue = [&](std::size_t pos, std::size_t nDigits)
    {
        if (pos + nDigits > sRegExp.size())
            return -1;
        int value = 0;
        for (std::size_t i = pos; i < pos + nDigits; ++i)
        {
            const char c = sRegExp[i];
            if (c >= '0' && c <= '9')      value = value * 16 + (c - '0');
            else if (c >= 'a' && c <= 'f') value = value * 16 + (c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') value = value * 16 + (c - 'A' + 10);
            else return -1;
        }
        return value;
    };

    bool inBracket = false;
    for (std::size_t i = 0; i < sRegExp.size(); ++i)
    {
        const char c = sRegExp[i];
        const char next = i + 1 < sRegExp.size() ? sRegExp[i + 1] : '\0';
        if (bBasic && !inBracket && c == '\\' && (next == '(' || next == ')'))
        {
            out += next;
            ++i;
        }
        else if (bBasic && !inBracket && (c == '{' || (c == '\\' && next == '{')))
        {
            const auto first = i + (c == '{' ? 1 : 2);
            const auto last = sRegExp.find_first_not_of("0123456789,", first);
            if (last == std::string::npos)
                throw std::runtime_error("Unexpected end of regex when in brace expression.");
            if (sRegExp.compare(last, 2, "\\}") != 0)
                throw std::runtime_error("Unexpected character in brace expression.");
            out += '{';
            out.append(sRegExp, first, last - first);
            out += '}';
            i = last + 1;
        }
        else if (c == '\\' && i + 1 < sRegExp.size())
        {
            const char e = sRegExp[++i];
            int value;
            switch (e)
            {
                // The same in both. (\b is a backspace in brackets, \B an error.)
                case 'd': case 'D': case 's': case 'S': case 'w': case 'W':
                case 'b': case 'B': case 'f': case 'n': case 'r': case 't':
                case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
                    out += c;
                    out += e;
                    break;
                case '0':
                    literal(0); // Boost would read the digits after it as octal.
                    break;
                case 'v':
                    literal('\v');
                    break;
                case 'x':
                    if ((value = hexValue(i + 1, 2)) >= 0)
                    {
                        literal(static_cast<unsigned char>(value));
                        i += 2;
                    }
                    else
                        out += "\\x";
                    break;
                case 'u':
                    if ((value = hexValue(i + 1, 4)) < 0)
                        throw std::runtime_error("Unexpected end of regex when ascii character.");
                    literal(static_cast<unsigned char>(value)); // The engine keeps the low byte only.
                    i += 4;
                    break;
                case 'c':
                    // The engine takes the character after \c as it is, not as a control character.
                    if (i + 1 < sRegExp.size())
                        literal(static_cast<unsigned char>(sRegExp[++i]));
                    else
                        out += "\\c";
                    break;
                default:
                    literal(static_cast<unsigned char>(e));
                    break;
            }
        }
        else if (!inBracket && c == '[')
        {
            // [] matches nothing and [^] any character; Boost would take the ] as the first character of the set.
            if (sRegExp.compare(i, 2, "[]") == 0)
            {
                out += "[^\\s\\S]";
                i += 1;
            }
            else if (sRegExp.compare(i, 3, "[^]") == 0)
            {
                out += "[\\s\\S]";
                i += 2;
            }
            else
            {
                inBracket = true;
                out += c;
            }
        }
        else if (inBracket && c == '[' && i + 1 < sRegExp.size() && std::string(":.=").find(sRegExp[i + 1]) != std::string::npos)
        {
            // [:class:], [.x.] or [=x=]: copied whole, so its ] doesn't end the set.
            const auto end = sRegExp.find(std::string(1, sRegExp[i + 1]) + ']', i + 2);
            const auto last = end == std::string::npos ? sRegExp.size() : end + 2;
            out.append(sRegExp, i, last - i);
            i = last - 1;
        }
        else
        {
            if (inBracket && c == ']')
                inBracket = false;
            out += c;
        }
    }
    return out;
}

// REGEXP_MATCH_* / REGEXP_FORMAT_* -> Boost match flags (the format syntax itself is handled by Formatter).
inline boost::match_flag_type ToMatchFlags(int32_t nMatchFlags)
{
    boost::match_flag_type flags = boost::match_default;

    // PREV_AVAIL says the character before the input may be read, so the start of the input isn't the start of a line:
    // in the engine ^ then never matches there, and NOT_BOW is ignored. Script strings have nothing before them (the
    // engine reads past the start of its buffer for \b), so that character itself isn't looked at.
    if (nMatchFlags & MatchFlag::PrevAvail)
    {
        nMatchFlags |= MatchFlag::NotBol;
        nMatchFlags &= ~MatchFlag::NotBow;
    }

    // ^ and $ are compiled as start / end of buffer (no_mod_m), which Boost checks with
    // match_not_bob / match_not_eob rather than match_not_bol / match_not_eol: set both.
    if (nMatchFlags & MatchFlag::NotBol)          flags |= boost::match_not_bol | boost::match_not_bob;
    if (nMatchFlags & MatchFlag::NotEol)          flags |= boost::match_not_eol | boost::match_not_eob;
    if (nMatchFlags & MatchFlag::NotBow)          flags |= boost::match_not_bow;
    if (nMatchFlags & MatchFlag::NotEow)          flags |= boost::match_not_eow;
    if (nMatchFlags & MatchFlag::Any)             flags |= boost::match_any;
    if (nMatchFlags & MatchFlag::NotNull)         flags |= boost::match_not_null;
    if (nMatchFlags & MatchFlag::Continuous)      flags |= boost::match_continuous;
    if (nMatchFlags & MatchFlag::FormatNoCopy)    flags |= boost::format_no_copy;
    if (nMatchFlags & MatchFlag::FormatFirstOnly) flags |= boost::format_first_only;
    return flags;
}

// Replacement text as std::match_results::format builds it (libstdc++): ECMAScript rules by default
// ($$, $&, $`, $', $n, $nn; a backslash is literal), or sed rules (&, \n) with REGEXP_FORMAT_SED (MatchFlag::FormatSed). Boost's own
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
    explicit Cache(std::size_t capacity) : m_capacity(capacity)
    {
    }

    void SetCapacity(std::size_t capacity)
    {
        m_capacity = capacity;
        Trim();
    }

    std::size_t Size() const
    {
        return m_map.size();
    }

    void Clear()
    {
        m_map.clear();
        m_lru.clear();
    }

    // The compiled expression, or nullptr with *pError set.
    RegexPtr Get(const std::string& sRegExp, int32_t nSyntaxFlags, std::string* pError)
    {
        nSyntaxFlags &= SyntaxFlag::Mask;
        std::string key = std::to_string(nSyntaxFlags) + ':' + sRegExp;

        if (m_capacity > 0)
        {
            auto it = m_map.find(key);
            if (it != m_map.end())
            {
                m_lru.splice(m_lru.begin(), m_lru, it->second);
                *pError = it->second->error;
                return it->second->regex;
            }
        }

        Entry entry;
        entry.regex = Compile(sRegExp, nSyntaxFlags, &entry.error);
        *pError = entry.error;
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

    static RegexPtr Compile(const std::string& sRegExp, int32_t nSyntaxFlags, std::string* pError)
    {
        try
        {
            return std::make_shared<const Regex>(TranslateExpression(sRegExp, nSyntaxFlags), ToSyntaxFlags(nSyntaxFlags));
        }
        catch (const boost::regex_error& e)
        {
            const char* text = ErrorText(e.code());
            *pError = text ? text : e.what();
        }
        catch (const std::exception& e)
        {
            *pError = e.what();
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
// Empty when there is no match. false (with *pError set) on an error.
inline bool Match(const Regex& re, const std::string& sValue, int32_t nMatchFlags, Groups* pResult, std::string* pError)
{
    try
    {
        boost::smatch m;
        pResult->clear();
        if (boost::regex_search(sValue, m, re, ToMatchFlags(nMatchFlags)))
            *pResult = ToGroups(m);
        return true;
    }
    catch (const std::exception& e)
    {
        *pError = e.what();
        return false;
    }
}

// RegExpIterate: every match, each as the match and then each group.
inline bool Iterate(const Regex& re, const std::string& sValue, int32_t nMatchFlags, std::vector<Groups>* pResult, std::string* pError)
{
    try
    {
        pResult->clear();
        boost::sregex_iterator it(sValue.begin(), sValue.end(), re, ToMatchFlags(nMatchFlags)), end;
        for (; it != end; ++it)
            pResult->emplace_back(ToGroups(*it));
        return true;
    }
    catch (const std::exception& e)
    {
        *pError = e.what();
        return false;
    }
}

// RegExpReplace: every match (or the first, with REGEXP_FORMAT_FIRST_ONLY) replaced by sReplacement.
inline bool Replace(const Regex& re, const std::string& sValue, const std::string& sReplacement, int32_t nMatchFlags, std::string* pResult, std::string* pError)
{
    try
    {
        pResult->clear();
        pResult->reserve(sValue.size());
        Formatter fmt{&sReplacement, (nMatchFlags & MatchFlag::FormatSed) != 0};
        boost::regex_replace(std::back_inserter(*pResult), sValue.cbegin(), sValue.cend(), re, fmt, ToMatchFlags(nMatchFlags));
        return true;
    }
    catch (const std::exception& e)
    {
        *pError = e.what();
        return false;
    }
}

} // namespace FastRegExp
