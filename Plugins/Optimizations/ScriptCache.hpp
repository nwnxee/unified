#pragma once

#include "nwnx.hpp"

namespace Optimizations {

// Hooks every way the engine or NWNX changes which script data ResMan serves, and flushes the
// script and chunk caches on them. Safe to call more than once.
void InstallScriptCacheInvalidation();

// Defined by CacheScripts.cpp and CacheScriptChunks.cpp; no-ops while their cache is off.
void FlushScriptCache();
void FlushScriptCacheEntry(const char *sName);
void FlushScriptChunkCache();

}
