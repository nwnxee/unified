#pragma once
#include "nwn_api.hpp"

#include "BOOL.hpp"
#include "CExoResMan.hpp"
#include "CRes.hpp"
#include "CResRef.hpp"
#include "Support.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CResHelper)
#endif

template<class T,RESTYPE nType>
struct CResHelper
{
    T * m_pRes;
    CResRef m_cResRef;

    CResHelper();
    CResHelper(const CResRef & cNewResRef, BOOL bThisDoesNothing = true);
    virtual ~CResHelper();
    void SetResRef(const CResRef & cNewResRef, BOOL bThisDoesNothing = true);
    T * GetRes()
    {
        return m_pRes;
    }
    const CResRef & GetResRef() const
    {
        return m_cResRef;
    }
    bool ClearResHelper();

#ifdef NWN_CLASS_EXTENSION_CResHelper
    NWN_CLASS_EXTENSION_CResHelper
#endif
};

template<class T,RESTYPE nType>
CResHelper<T, nType>::CResHelper()
{
    m_pRes = nullptr;
    m_cResRef = "";
}

template<class T,RESTYPE nType>
CResHelper<T, nType>::CResHelper(const CResRef & cNewResRef, BOOL bThisDoesNothing)
{
    m_pRes = nullptr;
    m_cResRef = "";
    SetResRef(cNewResRef);
}

template<class T,RESTYPE nType>
CResHelper<T, nType>::~CResHelper()
{
    ClearResHelper();
}

template<class T,RESTYPE nType>
void CResHelper<T, nType>::SetResRef(const CResRef & cNewResRef, BOOL bThisDoesNothing)
{
    T *pNewRes;

    if(cNewResRef == m_cResRef)
    {
        return;
    }

    if(m_pRes && m_cResRef != "")
    {
        ((CRes*)m_pRes)->Release();
        if (!g_pExoResMan->ReleaseResObject((CRes *)m_pRes, !(m_pRes->GetAllowCaching())))
        {
            if (!m_pRes->GetAllowCaching())
            {
                delete m_pRes;
            }

            m_pRes = nullptr;
        }
    }

    if(cNewResRef == "")
    {
        m_pRes = nullptr;
        m_cResRef = "";
    }
    else
    {
        pNewRes = (T *) g_pExoResMan->GetResObject(cNewResRef,nType);

        if(pNewRes == nullptr)
        {
            pNewRes = new T;
            g_pExoResMan->SetResObject(cNewResRef,nType,pNewRes);
        }

        if(pNewRes)
        {
            m_pRes = pNewRes;
            m_cResRef = cNewResRef;
        }
    }
}

template<class T,RESTYPE nType>
bool CResHelper<T, nType>::ClearResHelper()
{
    if(m_pRes && m_cResRef != "")
    {
        const bool bDontCache = ((CRes*)m_pRes)->GetData() == nullptr;

        ((CRes*)m_pRes)->Release();
        if (!g_pExoResMan->ReleaseResObject((CRes *)m_pRes, bDontCache))
        {
            delete (CRes *) m_pRes;
            m_pRes = nullptr;
            return true;
        }
    }
    return false;
}

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CResHelper)
#endif
