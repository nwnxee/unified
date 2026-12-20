#include "nwnx.hpp"

#include "API/CNWRules.hpp"

#include <dlfcn.h>
#include <string.h>

namespace Tweaks {

using namespace NWNXLib;
using namespace NWNXLib::API;

// Encoding::Locale in the engine.
static constexpr int32_t EngineLocaleCp1252 = 3;

static int32_t (*s_GetDefaultLocale)();
static uint16_t s_Cp1252[256];
static bool s_TableActive;

static Hooks::Hook s_ClearCustomEncodingHook;
static Hooks::Hook s_SetCustomEncodingHook;
static Hooks::Hook s_FromUTF8Hook;

static std::string s_Reason;

// After CNWRules::LoadEncodingInfo (startup and every module load), say what it ended with, when that changed.
static Hooks::Hook s_LoadEncodingInfoHook;
static void LoadEncodingInfoHook(CNWRules* rules)
{
    s_LoadEncodingInfoHook->CallOriginal<void>(rules);
    static std::string s_logged;
    const std::string state = s_TableActive ? "the engine converts UTF-8 with the full cp1252 table" : "cp1252 table not used: " + s_Reason;
    if (state != s_logged)
        LOG_INFO("FIX_CP1252_FROM_UTF8: %s.", state);
    s_logged = state;
}

// Without an encoding.2da the engine converts UTF-8 to cp1252 as Latin-1, so ’ “ ” € and the rest of
// 0x80-0x9F become '?'. Its custom encoding path handles every byte both ways, so give it the cp1252 table.
static void ClearCustomEncodingHook()
{
    s_ClearCustomEncodingHook->CallOriginal<void>();
    const int32_t locale = s_GetDefaultLocale();
    if (locale == EngineLocaleCp1252)
        s_SetCustomEncodingHook->CallOriginal<void>(s_Cp1252);
    s_TableActive = locale == EngineLocaleCp1252;
    s_Reason = "the server locale is " + std::to_string(locale) + ", not cp1252";
}

// CNWRules::LoadEncodingInfo clears before it sets the table from encoding.2da, so a module's encoding.2da wins.
static void SetCustomEncodingHook(uint16_t* table)
{
    s_SetCustomEncodingHook->CallOriginal<void>(table);
    s_TableActive = false;
    s_Reason = "the module has an encoding.2da";
}

// The engine's table path turns U+0080-U+009F into '?', where its Latin-1 path kept them as bytes 0x80-0x9F (older
// tools wrote ’ as U+0092), so map them to the cp1252 characters with those bytes first.
static std::string FromUTF8Hook(const char* str, int32_t locale)
{
    if (s_TableActive && str)
    {
        const char* c1 = str;
        while ((c1 = strchr(c1, '\xC2')) && (static_cast<uint8_t>(c1[1]) < 0x80 || static_cast<uint8_t>(c1[1]) > 0x9F))
            c1++;
        if (c1)
        {
            std::string fixed(str, c1 - str);
            for (const char* p = c1; *p; p++)
            {
                const uint8_t next = static_cast<uint8_t>(p[1]);
                const uint16_t cp = next >= 0x80 && next <= 0x9F ? s_Cp1252[next] : 0;
                // The five bytes cp1252 leaves undefined map to themselves.
                if (*p != '\xC2' || cp < 0x100)
                {
                    fixed += *p;
                    continue;
                }
                if (cp < 0x800)
                    fixed += static_cast<char>(0xC0 | (cp >> 6));
                else
                {
                    fixed += static_cast<char>(0xE0 | (cp >> 12));
                    fixed += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                }
                fixed += static_cast<char>(0x80 | (cp & 0x3F));
                p++;
            }
            return s_FromUTF8Hook->CallOriginal<std::string>(fixed.c_str(), locale);
        }
    }
    return s_FromUTF8Hook->CallOriginal<std::string>(str, locale);
}

void FixCp1252FromUTF8() __attribute__((constructor));
void FixCp1252FromUTF8()
{
    if (!Config::Get<bool>("FIX_CP1252_FROM_UTF8", false))
        return;

    auto clear = dlsym(RTLD_DEFAULT, "_ZN8Encoding19ClearCustomEncodingEv");
    auto set = dlsym(RTLD_DEFAULT, "_ZN8Encoding17SetCustomEncodingEPt");
    // Encoding::FromUTF8(const std::string&, Locale) forwards to this one.
    auto fromUTF8 = dlsym(RTLD_DEFAULT, "_ZN8Encoding8FromUTF8B5cxx11EPKcNS_6LocaleE");
    s_GetDefaultLocale = reinterpret_cast<decltype(s_GetDefaultLocale)>(dlsym(RTLD_DEFAULT, "_ZN8Encoding16GetDefaultLocaleEv"));
    if (!clear || !set || !fromUTF8 || !s_GetDefaultLocale)
    {
        LOG_ERROR("FIX_CP1252_FROM_UTF8: engine Encoding functions not found, not enabled.");
        return;
    }

    // NWNX's own cp1252 -> UTF-8 is correct, so decode its output for the engine's table.
    for (uint32_t i = 0; i < 0x100; i++)
    {
        const auto utf8 = String::ToUTF8(std::string(1, static_cast<char>(i)), String::cp1252);
        const auto *u = reinterpret_cast<const uint8_t*>(utf8.data());
        if (utf8.size() == 2)
            s_Cp1252[i] = static_cast<uint16_t>(((u[0] & 0x1F) << 6) | (u[1] & 0x3F));
        else if (utf8.size() == 3)
            s_Cp1252[i] = static_cast<uint16_t>(((u[0] & 0x0F) << 12) | ((u[1] & 0x3F) << 6) | (u[2] & 0x3F));
        else
            s_Cp1252[i] = static_cast<uint16_t>(i);
    }

    // Plugins load before CAppManager::CreateServer constructs CNWRules, so its first LoadEncodingInfo comes through these.
    s_ClearCustomEncodingHook = Hooks::HookFunction(clear, &ClearCustomEncodingHook);
    s_SetCustomEncodingHook = Hooks::HookFunction(set, &SetCustomEncodingHook);
    s_FromUTF8Hook = Hooks::HookFunction(fromUTF8, &FromUTF8Hook);
    s_LoadEncodingInfoHook = Hooks::HookFunction(&CNWRules::LoadEncodingInfo, &LoadEncodingInfoHook);
}

}
