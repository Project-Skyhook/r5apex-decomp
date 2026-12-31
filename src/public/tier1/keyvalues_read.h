#pragma once

#include "tier1/keyvalues_lookup.h"

struct KeyValues_t;

extern "C" const char* GetString_140474AE0(KeyValueTree::Key*, const char*, const char*);
extern "C" float KeyValues_GetFloat_140474A20(KeyValueTree::Key*, const char*, float);
extern "C" int KeyValues_GetInt(KeyValues_t*, const char*, int);

namespace KeyValueRead
{
static FORCEINLINE const char* GetString(void* key, const char* name, const char* fallback)
{
    return GetString_140474AE0(static_cast<KeyValueTree::Key*>(key), name, fallback);
}

static FORCEINLINE float GetFloat(void* key, const char* name, float fallback)
{
    return KeyValues_GetFloat_140474A20(static_cast<KeyValueTree::Key*>(key), name, fallback);
}

static FORCEINLINE int GetInt(void* key, const char* name, int fallback)
{
    return KeyValues_GetInt(static_cast<KeyValues_t*>(key), name, fallback);
}
}
