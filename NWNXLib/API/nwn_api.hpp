#pragma once

#include "Constants.hpp"
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <memory>
#include <netinet/in.h>
#include <optional>
#include <string>
#include <type_traits>
#include <vector>

#include "External/json/json.hpp"

#define NWNX_INTERNAL_EXPAND(s) #s
#define NWNX_INTERNAL_STRINGIFY(s) NWNX_INTERNAL_EXPAND(s)

#define NWNX_EXPECT_VERSION(version, revision)            \
static_assert(NWNX_TARGET_NWN_BUILD == version && NWNX_TARGET_NWN_BUILD_REVISION == revision, \
"This build-specific code targets build "       \
#version " revision " #revision                 \
" but is being compiled against build "         \
NWNX_INTERNAL_STRINGIFY(NWNX_TARGET_NWN_BUILD)  \
" revision " NWNX_INTERNAL_STRINGIFY(NWNX_TARGET_NWN_BUILD_REVISION))

#define NWN_API_PROLOGUE(...)
#define NWN_API_EPILOGUE(...)

typedef uint32_t ObjectID;
typedef uint32_t PlayerID;

using json = nlohmann::json;

#define NWN_CLASS_EXTENSION_CGameObject \
    using CleanupFunc = std::function<void(void*)>;                                                                         \
    void nwnxSet(const std::string& key, int value, bool persist = false, const char *pn = PLUGIN_NAME);                    \
    void nwnxSet(const std::string& key, float value, bool persist = false, const char *pn = PLUGIN_NAME);                  \
    void nwnxSet(const std::string& key, std::string value, bool persist = false, const char *pn = PLUGIN_NAME);            \
    void nwnxSet(const std::string& key, void *value, std::optional<CleanupFunc> cleanup, const char *pn = PLUGIN_NAME);    \
    template <typename T> std::optional<T> nwnxGet(const std::string& key, const char *pn = PLUGIN_NAME);                   \
    void nwnxRemove(const std::string& key, const char *pn = PLUGIN_NAME);                                                  \
    void nwnxRemoveRegex(const std::string& regex, const char *pn = PLUGIN_NAME);

#define NWN_CLASS_EXTENSION_Vector \
    std::string ToString() const \
    { \
        return "{" + std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z) + "}"; \
    }

#define NWN_CLASS_EXTENSION_CScriptLocation \
    std::string ToString() const \
    { \
        return "LOCATION: Area: " + std::to_string(m_oArea) + \
               ", Position: " + m_vPosition.ToString() + \
               ", Orientation: " + m_vOrientation.ToString(); \
    }
