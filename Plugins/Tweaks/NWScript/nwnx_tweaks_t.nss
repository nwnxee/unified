// NWNX_TWEAKS_FIX_CP1252_FROM_UTF8: every cp1252 byte from 0x20 to 0xFF survives JsonString() -> JsonGetString()
// and ObjectToJson() -> JsonToObject() (an item's name). Without the tweak the engine turns 0x80-0x9F (other than the
// five bytes cp1252 leaves undefined) into '?'; the test checks that too, so it passes with the tweak on or off.
// U+0080-U+009F (older tools wrote ’ as U+0092) come back as bytes 0x80-0x9F either way.
#include "nwnx_util"
#include "nwnx_tests"

const string NWNX_TWEAKS_T = "NWNX_Tweaks";

string Hex(int n)
{
    return GetSubString(IntToHexString(n), 8, 2);
}

// Bytes the engine loses without the tweak: cp1252 0x80-0x9F that map above U+00FF.
int IsLostWithoutTweak(int nByte)
{
    return nByte >= 0x80 && nByte <= 0x9F && nByte != 0x81 && nByte != 0x8D && nByte != 0x8F && nByte != 0x90 && nByte != 0x9D;
}

string Replace(string s, string sFrom, string sTo)
{
    int nAt = FindSubString(s, sFrom);
    if (nAt < 0)
        return s;
    return GetStringLeft(s, nAt) + sTo + GetStringRight(s, GetStringLength(s) - nAt - GetStringLength(sFrom));
}

// The bytes from 0x20 to 0xFF whose single-character round trip by sMode changes them, as hex.
string Changed(string sTable, string sMode, location lLoc)
{
    string sChanged;
    object oItem = CreateObject(OBJECT_TYPE_ITEM, "nw_it_gem001", lLoc);
    int nByte;
    for (nByte = 0x20; nByte <= 0xFF; nByte++)
    {
        string sChar = GetSubString(sTable, nByte, 1);
        string sBack;
        if (sMode == "json")
            sBack = JsonGetString(JsonString(sChar));
        else
        {
            SetName(oItem, "x" + sChar);
            object oCopy = JsonToObject(ObjectToJson(oItem), lLoc);
            sBack = GetSubString(GetName(oCopy), 1, 1);
            DestroyObject(oCopy);
        }
        if (sBack != sChar)
            sChanged += " " + Hex(nByte);
    }
    DestroyObject(oItem);
    return sChanged;
}

string Expected(int bTweak)
{
    if (bTweak)
        return "";
    string sExpected;
    int nByte;
    for (nByte = 0x20; nByte <= 0xFF; nByte++)
    {
        if (IsLostWithoutTweak(nByte))
            sExpected += " " + Hex(nByte);
    }
    return sExpected;
}

void main()
{
    WriteTimestampedLogEntry("NWNX_Tweaks unit test begin..");

    string sTable = NWNX_Util_GetAsciiTableString();
    // The engine's cp1252 -> UTF-8 is right on its own; other locales and an encoding.2da give other code points.
    if (ResManGetAliasFor("encoding", RESTYPE_2DA) != "")
    {
        WriteTimestampedLogEntry("NWNX_Tweaks: skipping the cp1252 tests: the module has an encoding.2da.");
        return;
    }
    if (JsonDump(JsonString(GetSubString(sTable, 0x80, 1) + GetSubString(sTable, 0xA5, 1))) != "\"\\u20ac\\u00a5\"")
    {
        WriteTimestampedLogEntry("NWNX_Tweaks: skipping the cp1252 tests: the server locale is not cp1252.");
        return;
    }

    string sEnv = GetStringLowerCase(NWNX_Util_GetEnvironmentVariable("NWNX_TWEAKS_FIX_CP1252_FROM_UTF8"));
    int bTweak = sEnv == "1" || sEnv == "t" || sEnv == "true" || sEnv == "y" || sEnv == "yes";
    location lLoc = GetStartingLocation();
    string sExpected = Expected(bTweak);

    string sJson = Changed(sTable, "json", lLoc);
    WriteTimestampedLogEntry("FIX_CP1252_FROM_UTF8=" + IntToString(bTweak) + " JsonString changed:" + sJson);
    NWNX_Tests_Report(NWNX_TWEAKS_T, "Cp1252JsonString", sJson == sExpected);

    string sObject = Changed(sTable, "object", lLoc);
    WriteTimestampedLogEntry("FIX_CP1252_FROM_UTF8=" + IntToString(bTweak) + " JsonToObject changed:" + sObject);
    NWNX_Tests_Report(NWNX_TWEAKS_T, "Cp1252JsonToObject", sObject == sExpected);

    // The whole range in one string.
    string sAll = GetSubString(sTable, 0x20, 0xE0);
    int bAll = JsonGetString(JsonString(sAll)) == sAll;
    NWNX_Tests_Report(NWNX_TWEAKS_T, "Cp1252JsonStringAll", bAll == bTweak);

    // U+0092 and U+0085 back as bytes 0x92 and 0x85; U+0081 (undefined in cp1252) as 0x81.
    string sC1 = GetSubString(sTable, 0x92, 1) + GetSubString(sTable, 0x85, 1) + GetSubString(sTable, 0x81, 1);
    string sBack = JsonGetString(JsonParse("\"a\\u0092\\u0085\\u0081b\""));
    NWNX_Tests_Report(NWNX_TWEAKS_T, "Cp1252C1JsonGetString", sBack == "a" + sC1 + "b");

    object oItem = CreateObject(OBJECT_TYPE_ITEM, "nw_it_gem001", lLoc);
    SetName(oItem, "x" + GetSubString(sTable, 0x92, 1));
    string sItem = JsonDump(ObjectToJson(oItem));
    object oCopy = JsonToObject(JsonParse(Replace(sItem, "x\\u2019", "x\\u0092")), lLoc);
    NWNX_Tests_Report(NWNX_TWEAKS_T, "Cp1252C1JsonToObject", FindSubString(sItem, "x\\u2019") >= 0 &&
                      GetName(oCopy) == "x" + GetSubString(sTable, 0x92, 1));
    DestroyObject(oCopy);
    DestroyObject(oItem);

    WriteTimestampedLogEntry("NWNX_Tweaks unit test end.");
}
