#include "nwnx.hpp"
#include "FastRegExp.hpp"

#include <algorithm>

using namespace NWNXLib;
using namespace NWNXLib::API;

// Compiled expressions are kept, most recently used first; NWNX_FASTREGEXP_CACHE_SIZE sets how many (0: none).
static FastRegExp::Cache s_cache(static_cast<std::size_t>(std::max(0, Config::Get<int>("CACHE_SIZE", 256))));

// Script strings are in the server's locale (cp1252 by default); json strings are UTF-8. Converting as JsonString()
// does means JsonGetString() gives back the script's text. (The engine's RegExpMatch puts the bytes into the json
// as they are, so JsonDump() of a match with a character above 127 aborts the server.)
static json ToJson(const FastRegExp::Groups& groups)
{
    json array = json::array();
    for (const auto& group : groups)
        array.push_back(String::ToUTF8(group));
    return array;
}

static JsonEngineStructure JsonResult(json&& j, const std::string& error = std::string())
{
    return JsonEngineStructure(std::move(j), CExoString(error));
}

NWNX_EXPORT ArgumentStack Match(ArgumentStack&& args)
{
    const auto sRegExp = args.extract<std::string>();
    const auto sValue = args.extract<std::string>();
    const auto nSyntaxFlags = args.extract<int32_t>();
    const auto nMatchFlags = args.extract<int32_t>();

    std::string error;
    auto re = s_cache.Get(sRegExp, nSyntaxFlags, &error);
    if (!re)
        return JsonResult(json(), error);

    FastRegExp::Groups groups;
    if (!FastRegExp::Match(*re, sValue, nMatchFlags, &groups, &error))
        return JsonResult(json(), error);

    return JsonResult(ToJson(groups));
}

NWNX_EXPORT ArgumentStack Iterate(ArgumentStack&& args)
{
    const auto sRegExp = args.extract<std::string>();
    const auto sValue = args.extract<std::string>();
    const auto nSyntaxFlags = args.extract<int32_t>();
    const auto nMatchFlags = args.extract<int32_t>();

    std::string error;
    auto re = s_cache.Get(sRegExp, nSyntaxFlags, &error);
    if (!re)
        return JsonResult(json(), error);

    std::vector<FastRegExp::Groups> matches;
    if (!FastRegExp::Iterate(*re, sValue, nMatchFlags, &matches, &error))
        return JsonResult(json(), error);

    json array = json::array();
    for (const auto& groups : matches)
        array.push_back(ToJson(groups));
    return JsonResult(std::move(array));
}

NWNX_EXPORT ArgumentStack Replace(ArgumentStack&& args)
{
    const auto sRegExp = args.extract<std::string>();
    const auto sValue = args.extract<std::string>();
    const auto sReplacement = args.extract<std::string>();
    const auto nSyntaxFlags = args.extract<int32_t>();
    const auto nMatchFlags = args.extract<int32_t>();

    // As RegExpReplace: "" on an error.
    std::string error, result;
    auto re = s_cache.Get(sRegExp, nSyntaxFlags, &error);
    if (!re || !FastRegExp::Replace(*re, sValue, sReplacement, nMatchFlags, &result, &error))
    {
        LOG_DEBUG("Replace: %s (expression: %s)", error, sRegExp);
        return std::string();
    }
    return result;
}

NWNX_EXPORT ArgumentStack ClearCache(ArgumentStack&&)
{
    s_cache.Clear();
    return {};
}

NWNX_EXPORT ArgumentStack SetCacheSize(ArgumentStack&& args)
{
    const auto nSize = args.extract<int32_t>();
    ASSERT_OR_THROW(nSize >= 0);
    s_cache.SetCapacity(static_cast<std::size_t>(nSize));
    return {};
}

NWNX_EXPORT ArgumentStack GetCacheSize(ArgumentStack&&)
{
    return static_cast<int32_t>(s_cache.Size());
}
