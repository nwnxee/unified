#pragma once
#include "nwn_api.hpp"

#include <functional>
#include <vector>

namespace InstanceLookup {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(InstanceLookup_List)
#endif

template<typename V>
struct List
{
    V* m_pthis;

    static bool IterateInstances(std::function<bool(V*)> iter)
    {
        for (unsigned idx = 0; idx < active().size(); idx++)
        {
            auto ptr = active()[idx];
            if (ptr == nullptr) continue;


            if (iter(ptr))
            {
                return true;
            }
        }

        return false;
    }
    explicit List(V* pthis, bool autostart = true) : m_pthis(pthis)
    {
        if (autostart)
        {
            RegisterInstance();
        }
    }
    ~List()
    {
        DeregisterInstance();
    }
    void RegisterInstance()
    {
        for (unsigned idx = 0; idx < active().size(); idx++)
        {
            if (active()[idx] == nullptr)
            {
                active()[idx] = m_pthis;
                return;
            }
        }

        active().push_back(m_pthis);
    }
    void DeregisterInstance()
    {
        for (unsigned idx = 0; idx < active().size(); idx++)
        {
            if (active()[idx] == m_pthis)
            {
                active()[idx] = nullptr;
                break;
            }
        }
    }
    static std::vector<V*>& active()
    {
        static std::vector<V*> s;
        return s;
    }

#ifdef NWN_CLASS_EXTENSION_InstanceLookup_List
    NWN_CLASS_EXTENSION_InstanceLookup_List
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(InstanceLookup_List)
#endif

}
