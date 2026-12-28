#pragma once
#include "nwn_api.hpp"

#include "CExoString.hpp"
#include "KEYFILE_HEADER.hpp"
#include "KEYFILE_RESFILENAME.hpp"
#include "KeyFileHeader_st.hpp"

struct CExoFile;
struct KeyFileResFileName_st;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CKeyTableInfo)
#endif

struct CKeyTableInfo
{
    CExoString m_sName;
    CExoFile * m_pFile;
    KEYFILE_HEADER m_header;
    KEYFILE_RESFILENAME * m_pResFileNames;

#ifdef NWN_CLASS_EXTENSION_CKeyTableInfo
    NWN_CLASS_EXTENSION_CKeyTableInfo
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CKeyTableInfo)
#endif
