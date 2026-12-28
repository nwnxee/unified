#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <cstdlib>
#include <memory>
#include <string>

#include "DataBlockRef.hpp"
#include "DataViewRef.hpp"

struct DataBlock;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(DataView)
#endif

struct DataView
{
    struct Shared
    {
        void* m_data;
        size_t m_used;
        size_t m_allocated;
        bool m_owned;

        Shared(const void* data, size_t used, size_t allocated, bool owned) : m_data(const_cast<void*>(data)), m_used(used), m_allocated(allocated), m_owned(owned) {}
        ~Shared()
        {
            if (m_owned)
                free(m_data);
        }
    };

    using SharedRef = std::shared_ptr<Shared>;

    SharedRef m_shared;
    SharedRef m_parent;

    static DataViewRef EmptyRef();
    explicit DataView(const void* data, size_t length) : m_shared(std::make_shared<Shared>(data, length, 0, false)) {}
    const void* Data() const
    {
        return m_shared->m_data;
    }
    size_t Used() const
    {
        return m_shared->m_used;
    }
    size_t Allocated() const
    {
        return m_shared->m_allocated;
    }
    DataViewRef View(size_t offset, size_t count) const;
    DataBlockRef MakeCopy() const;
    bool empty() const
    {
        return m_shared->m_used == 0;
    }
    explicit operator bool() const
    {
        return !empty();
    }
    std::string ToBase64() const;
    std::string ToHex() const;

#ifdef NWN_CLASS_EXTENSION_DataView
    NWN_CLASS_EXTENSION_DataView
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(DataView)
#endif
