/// @addtogroup fastregexp FastRegExp
/// @brief Faster drop-in versions of RegExpMatch(), RegExpIterate() and RegExpReplace(), on Boost.Regex.
/// @remark Same parameters, flags (REGEXP_*, REGEXP_MATCH_*, REGEXP_FORMAT_*) and results as the base game functions.
/// Compiled expressions are cached (NWNX_FASTREGEXP_CACHE_SIZE, default 256), so a call with an expression used
/// before skips the compile, which is most of the cost of the base game functions.
/// @{
/// @file nwnx_fastregexp.nss

const string NWNX_FastRegExp = "NWNX_FastRegExp"; ///< @private

/// @brief Applies sRegExp on sValue, as RegExpMatch().
/// @param sRegExp The regular expression.
/// @param sValue The string to search (the expression is not bounded: "t" matches "test").
/// @param nSyntaxFlags A mask of REGEXP_* constants.
/// @param nMatchFlags A mask of REGEXP_MATCH_* constants.
/// @return A json array with the full match then each group (an empty string for a group that took no part);
/// an empty array if there is no match; json null with an error (JsonGetError()) if the expression is invalid.
json NWNX_FastRegExp_Match(string sRegExp, string sValue, int nSyntaxFlags = REGEXP_ECMASCRIPT, int nMatchFlags = REGEXP_FORMAT_DEFAULT);

/// @brief Every match of sRegExp in sValue, as RegExpIterate().
/// @param sRegExp The regular expression.
/// @param sValue The string to search.
/// @param nSyntaxFlags A mask of REGEXP_* constants.
/// @param nMatchFlags A mask of REGEXP_MATCH_* constants.
/// @return A json array of arrays, each the full match then each group; an empty array if there is no match;
/// json null with an error (JsonGetError()) if the expression is invalid.
json NWNX_FastRegExp_Iterate(string sRegExp, string sValue, int nSyntaxFlags = REGEXP_ECMASCRIPT, int nMatchFlags = REGEXP_FORMAT_DEFAULT);

/// @brief Replaces each match of sRegExp in sValue with sReplacement, as RegExpReplace().
/// @param sRegExp The regular expression.
/// @param sValue The string to search.
/// @param sReplacement The replacement: $& the match, $1-$99 a group, $` before it, $' after it, $$ a $
/// (with REGEXP_FORMAT_SED: & the match, \1-\9 a group).
/// @param nSyntaxFlags A mask of REGEXP_* constants.
/// @param nMatchFlags A mask of REGEXP_MATCH_* and REGEXP_FORMAT_* constants.
/// @return The new string; "" if the expression is invalid.
string NWNX_FastRegExp_Replace(string sRegExp, string sValue, string sReplacement, int nSyntaxFlags = REGEXP_ECMASCRIPT, int nMatchFlags = REGEXP_FORMAT_DEFAULT);

/// @brief Empties the cache of compiled expressions.
void NWNX_FastRegExp_ClearCache();

/// @brief Sets how many compiled expressions are kept (0 or less turns the cache off). Overrides NWNX_FASTREGEXP_CACHE_SIZE.
/// @param nSize The number of expressions to keep.
void NWNX_FastRegExp_SetCacheSize(int nSize);

/// @brief The number of compiled expressions in the cache now.
/// @return The number of cached expressions.
int NWNX_FastRegExp_GetCacheSize();

/// @}

json NWNX_FastRegExp_Match(string sRegExp, string sValue, int nSyntaxFlags = REGEXP_ECMASCRIPT, int nMatchFlags = REGEXP_FORMAT_DEFAULT)
{
    NWNXPushInt(nMatchFlags);
    NWNXPushInt(nSyntaxFlags);
    NWNXPushString(sValue);
    NWNXPushString(sRegExp);
    NWNXCall(NWNX_FastRegExp, "Match");
    return NWNXPopJson();
}

json NWNX_FastRegExp_Iterate(string sRegExp, string sValue, int nSyntaxFlags = REGEXP_ECMASCRIPT, int nMatchFlags = REGEXP_FORMAT_DEFAULT)
{
    NWNXPushInt(nMatchFlags);
    NWNXPushInt(nSyntaxFlags);
    NWNXPushString(sValue);
    NWNXPushString(sRegExp);
    NWNXCall(NWNX_FastRegExp, "Iterate");
    return NWNXPopJson();
}

string NWNX_FastRegExp_Replace(string sRegExp, string sValue, string sReplacement, int nSyntaxFlags = REGEXP_ECMASCRIPT, int nMatchFlags = REGEXP_FORMAT_DEFAULT)
{
    NWNXPushInt(nMatchFlags);
    NWNXPushInt(nSyntaxFlags);
    NWNXPushString(sReplacement);
    NWNXPushString(sValue);
    NWNXPushString(sRegExp);
    NWNXCall(NWNX_FastRegExp, "Replace");
    return NWNXPopString();
}

void NWNX_FastRegExp_ClearCache()
{
    NWNXCall(NWNX_FastRegExp, "ClearCache");
}

void NWNX_FastRegExp_SetCacheSize(int nSize)
{
    NWNXPushInt(nSize);
    NWNXCall(NWNX_FastRegExp, "SetCacheSize");
}

int NWNX_FastRegExp_GetCacheSize()
{
    NWNXCall(NWNX_FastRegExp, "GetCacheSize");
    return NWNXPopInt();
}
