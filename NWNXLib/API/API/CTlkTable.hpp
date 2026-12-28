#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <unordered_map>

#include "BOOL.hpp"
#include "CExoString.hpp"
#include "STRREF.hpp"

struct CTlkFile;
struct CTlkTableToken;
struct CTlkTableTokenCustom;
struct STR_RES;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CTlkTable)
#endif

struct CTlkTable
{
    CTlkFile * m_pTlkFile[2];
    CTlkFile * m_pTlkFileAlternate[2];
    uint8_t m_currentGender;
    CTlkTableToken* m_pTokens;
    uint32_t m_nTokens;
    CTlkTableTokenCustom* m_pTokensCustom;
    uint32_t m_nTokensCustom;
    BOOL m_bRemove;
    CExoString m_sTlkFilePath;
    CExoString m_sTlkFileAlternatePath;
    std::unordered_map<STRREF, CExoString> m_overrides;

    static char * s_szDialogFontName;
    static const char * s_szFontName_Dialog_Default;
    static const char * s_szFontName_Dialog_Large;
    static const char * s_szFontName_Default;
    static const uint32_t STRING_ID_MASK;
    static const uint32_t STRING_ID_MASK_ALTERNATE;
    static const uint8_t INIT_FILESARRAY_SLOTS;
    static const uint8_t FILESARRAY_GROW_SIZE;
    static const uint16_t SND_PRESENT;
    static const uint16_t TEXT_PRESENT;
    static const uint16_t SNDLENGTH_PRESENT;
    static const int32_t CUSTOMTOKEN_RESERVED_END;
    static const uint8_t GENDER_MALE;
    static const uint8_t GENDER_FEMALE;

    virtual void GetTokenValue(const CTlkTableToken& cTlkTableToken, CExoString& sToken);
    BOOL FetchInternal(uint32_t strId, STR_RES & strRes, BOOL bParse);
    void CloseFile(CTlkFile ** pTlkFile);
    BOOL OpenFile(const CExoString & sFileName, CTlkFile ** pTlkFile);
    CTlkTable();
    virtual ~CTlkTable();
    BOOL OpenFile(CExoString sFilename);
    BOOL OpenFileAlternate(const CExoString & sFileName);
    void CloseFileAlternate();
    void SetCustomToken(int32_t nCustomTokenNumber, const CExoString& sValue);
    void ClearCustomTokens();
    void ClearOverrides();
    void SetOverride(STRREF strId, const CExoString& ovr);
    const char* RemapFontName(const char* pFontName);
    void ParseStr(CExoString & sText);
    CExoString GetSimpleString(STRREF strId);
    uint32_t GetLanguageVersion();
    BOOL SetUseLargeDialogFont(BOOL bUseIt);
    BOOL Reload();

#ifdef NWN_CLASS_EXTENSION_CTlkTable
    NWN_CLASS_EXTENSION_CTlkTable
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CTlkTable)
#endif
