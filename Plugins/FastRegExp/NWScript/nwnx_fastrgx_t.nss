#include "nwnx_fastregexp"
#include "nwnx_tests"

// Compares each NWNX_FastRegExp_* call with the base game function on the same arguments.
// (Only ASCII text: the base game's RegExpMatch/RegExpIterate put characters above 127 into the json without
// converting them, and JsonDump() of that json aborts the server.)

void CompareMatch(string sTest, string sRegExp, string sValue, int nSyntax = REGEXP_ECMASCRIPT, int nMatch = REGEXP_FORMAT_DEFAULT)
{
    json jGame = RegExpMatch(sRegExp, sValue, nSyntax, nMatch);
    json jNWNX = NWNX_FastRegExp_Match(sRegExp, sValue, nSyntax, nMatch);
    int bSame = JsonDump(jGame) == JsonDump(jNWNX) && (JsonGetType(jGame) == JSON_TYPE_NULL) == (JsonGetType(jNWNX) == JSON_TYPE_NULL);
    if (!bSame)
        WriteTimestampedLogEntry("  game: " + JsonDump(jGame) + " " + JsonGetError(jGame) + "  nwnx: " + JsonDump(jNWNX) + " " + JsonGetError(jNWNX));
    NWNX_Tests_Report("NWNX_FastRegExp", "Match " + sTest, bSame);
}

void CompareIterate(string sTest, string sRegExp, string sValue, int nSyntax = REGEXP_ECMASCRIPT, int nMatch = REGEXP_FORMAT_DEFAULT)
{
    json jGame = RegExpIterate(sRegExp, sValue, nSyntax, nMatch);
    json jNWNX = NWNX_FastRegExp_Iterate(sRegExp, sValue, nSyntax, nMatch);
    int bSame = JsonDump(jGame) == JsonDump(jNWNX);
    if (!bSame)
        WriteTimestampedLogEntry("  game: " + JsonDump(jGame) + "  nwnx: " + JsonDump(jNWNX));
    NWNX_Tests_Report("NWNX_FastRegExp", "Iterate " + sTest, bSame);
}

void CompareReplace(string sTest, string sRegExp, string sValue, string sReplacement, int nSyntax = REGEXP_ECMASCRIPT, int nMatch = REGEXP_FORMAT_DEFAULT)
{
    string sGame = RegExpReplace(sRegExp, sValue, sReplacement, nSyntax, nMatch);
    string sNWNX = NWNX_FastRegExp_Replace(sRegExp, sValue, sReplacement, nSyntax, nMatch);
    if (sGame != sNWNX)
        WriteTimestampedLogEntry("  game: <" + sGame + ">  nwnx: <" + sNWNX + ">");
    NWNX_Tests_Report("NWNX_FastRegExp", "Replace " + sTest, sGame == sNWNX);
}

void main()
{
    WriteTimestampedLogEntry("NWNX_FastRegExp unit test begin..");

    CompareMatch("no match", "nothing", "test value");
    CompareMatch("anchored", "^test", "test value");
    CompareMatch("groups", "^(test) (.+)$", "test value");
    CompareMatch("unmatched group", "(a)|(b)", "b");
    CompareMatch("icase", "HELLO", "say hello", REGEXP_ECMASCRIPT | REGEXP_ICASE);
    CompareMatch("nosubs", "(a)(b)", "ab", REGEXP_ECMASCRIPT | REGEXP_NOSUBS);
    CompareMatch("basic", "\\(a\\)b", "ab", REGEXP_BASIC);
    CompareMatch("extended first alternative", "a|ab", "abc", REGEXP_EXTENDED);
    CompareMatch("not_bol", "^abc", "abc", REGEXP_ECMASCRIPT, REGEXP_MATCH_NOT_BOL);
    CompareMatch("prev_avail", "^abc", "abc", REGEXP_ECMASCRIPT, REGEXP_MATCH_PREV_AVAIL);
    CompareMatch("prev_avail, not_bol", "^abc", "abc", REGEXP_ECMASCRIPT, REGEXP_MATCH_PREV_AVAIL | REGEXP_MATCH_NOT_BOL);
    CompareMatch("prev_avail, no anchor", "abc", "abc", REGEXP_ECMASCRIPT, REGEXP_MATCH_PREV_AVAIL);
    CompareMatch("not_eol", "abc$", "abc", REGEXP_ECMASCRIPT, REGEXP_MATCH_NOT_EOL);
    CompareMatch("continuous", "b", "abc", REGEXP_ECMASCRIPT, REGEXP_MATCH_CONTINUOUS);
    CompareMatch("not_null", "x*", "abc", REGEXP_ECMASCRIPT, REGEXP_MATCH_NOT_NULL);
    CompareMatch("dot and newline", "a.b", "a\nb axb");
    CompareMatch("^ and newline", "^b", "a\nb");
    CompareMatch("lookahead", "\\B(?=(\\d{3})+(?!\\d))", "1234567890");
    CompareMatch("error", "[", "x");
    CompareMatch("two grammars", "a", "a", REGEXP_BASIC | REGEXP_EXTENDED);

    // The base game adds ECMAScript to the other grammars, so they are read as ECMAScript.
    CompareMatch("extended, ^ and newline", "^b", "a\nb", REGEXP_EXTENDED);
    CompareMatch("awk, $ and newline", "a$", "a\nb", REGEXP_AWK);
    CompareMatch("extended, dot and newline", "a.b", "a\nb", REGEXP_EXTENDED);
    CompareIterate("grep, alternatives", "a|b", "ab", REGEXP_GREP);
    CompareIterate("egrep, newline", "a\nb", "ab", REGEXP_EGREP);
    CompareMatch("awk, word boundary", "\\bb", "a b", REGEXP_AWK);
    CompareMatch("extended, digits in a set", "[\\d]+", "ab12", REGEXP_EXTENDED);
    CompareMatch("basic, plain group", "(a)+", "aa", REGEXP_BASIC);
    CompareMatch("basic, group and back-reference", "\\(a\\)\\1", "aa", REGEXP_BASIC);
    CompareMatch("basic, interval", "a\\{2\\}", "aaa", REGEXP_BASIC);
    CompareMatch("basic, plain interval", "a{2}", "aaa", REGEXP_BASIC);
    CompareMatch("grep, interval", "a\\{2,\\}", "aaa", REGEXP_GREP);
    CompareMatch("basic, brackets", "[\\(]+", "a((", REGEXP_BASIC);
    CompareMatch("two grammars, group", "\\(a\\)|b", "a", REGEXP_BASIC | REGEXP_EXTENDED);
    CompareMatch("extended and grep", "\\(a\\)", "a", REGEXP_EXTENDED | REGEXP_GREP);
    CompareMatch("awk and grep", "\\(a\\)", "(a)", REGEXP_AWK | REGEXP_GREP);
    CompareMatch("grep and egrep", "\\(a\\)", "a", REGEXP_GREP | REGEXP_EGREP);
    CompareReplace("extended, ^ and newline", "^b", "a\nb", "x", REGEXP_EXTENDED);
    CompareReplace("basic, group", "\\(a\\)b", "ab", "$1", REGEXP_BASIC);
    CompareReplace("extended and grep", "\\(a\\)", "(a)", "x", REGEXP_EXTENDED | REGEXP_GREP);

    // Escapes that Boost's own syntax reads in another way.
    CompareMatch("escape v, newline", "a\\vb", "a\nb");
    CompareMatch("escape v, vertical tab", "a\\v-", "a\x0b-");
    CompareMatch("escape u", "\\u0041+", "xAAy");
    CompareMatch("escape u in a set", "[\\u0041-\\u0043]+", "xABCD");
    CompareMatch("escape u, bad", "\\u00", "A");
    CompareMatch("escape x", "\\x41", "A");
    CompareMatch("escape c", "\\cA", "xA");
    CompareMatch("escaped punctuation", "\\<b\\>\\'\\`", "a <b>'` c");
    CompareMatch("escaped letters", "\\a\\e\\h\\l\\z\\A\\Q\\K", "xaehlzAQK");
    CompareMatch("escaped letters in a set", "[\\h\\l]+", "abchlz");
    CompareMatch("empty set", "a[]", "a]");
    CompareMatch("any character set", "a[^]b", "a\nb");

    CompareIterate("groups", "(\\d)(\\S+)", "1i 2am 3 4asentence");
    CompareIterate("empty matches", "x*", "abc");
    CompareIterate("emotes", "[*\\[\\]()][^*\\[\\]()]*[*\\[\\]()]", "Well met *bows* friend. [smiles] (a drink)? *waves");

    CompareReplace("simple", "a+", "vaaalue", "[$&]");
    CompareReplace("format", "b", "abcbd", "[$`|$'|$$|$|$x|$9|$01|$10]");
    CompareReplace("backslash literal", "b", "abcbd", "\\$&");
    CompareReplace("sed", "b", "abcbd", "<&|\\0|\\1|\\\\|\\n>", REGEXP_ECMASCRIPT, REGEXP_FORMAT_SED);
    CompareReplace("no_copy", "\\d+", "a1b22c333", "<$&>", REGEXP_ECMASCRIPT, REGEXP_FORMAT_NO_COPY);
    CompareReplace("first_only", "b", "abcbd", "X", REGEXP_ECMASCRIPT, REGEXP_FORMAT_FIRST_ONLY);
    CompareReplace("empty matches", "x*", "abc", "-");
    CompareReplace("trim", "^ +| +$", "   hello world   ", "");
    CompareReplace("error", "[", "abc", "x");
    CompareReplace("high characters", "caf", "café", "x");

    // Characters above 127 come back as they went in (the base game's json can't be dumped here).
    string sHigh = "café";
    NWNX_Tests_Report("NWNX_FastRegExp", "Match high characters",
        JsonGetString(JsonArrayGet(NWNX_FastRegExp_Match(".+", sHigh), 0)) == sHigh);

    NWNX_FastRegExp_ClearCache();
    NWNX_Tests_Report("NWNX_FastRegExp", "ClearCache", NWNX_FastRegExp_GetCacheSize() == 0);
    NWNX_FastRegExp_Match("a", "a");
    NWNX_FastRegExp_Match("a", "b");
    NWNX_Tests_Report("NWNX_FastRegExp", "GetCacheSize", NWNX_FastRegExp_GetCacheSize() == 1);
    NWNX_FastRegExp_SetCacheSize(0);
    NWNX_FastRegExp_Match("b", "b");
    NWNX_Tests_Report("NWNX_FastRegExp", "SetCacheSize", NWNX_FastRegExp_GetCacheSize() == 0);
    NWNX_FastRegExp_SetCacheSize(-1);
    NWNX_FastRegExp_Match("b", "b");
    NWNX_Tests_Report("NWNX_FastRegExp", "SetCacheSize negative", NWNX_FastRegExp_GetCacheSize() == 0);
    NWNX_FastRegExp_SetCacheSize(256);

    WriteTimestampedLogEntry("NWNX_FastRegExp unit test end.");
}
