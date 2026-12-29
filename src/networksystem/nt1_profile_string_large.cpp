// Source Engine networksystem: GetProfileString implementation.
#include "tier0/platform.h"

namespace
{
struct Value
{
    const char* key;
    unsigned type;
    union { s64 number; const char* text; const Value* children; };
    const Value* next;
};

extern "C" int Compare_1411BE9F4(const char*, const char*);

static FORCEINLINE const Value* Find(const Value* entry, const char* key)
{
    while (entry)
    {
        if (!Compare_1411BE9F4(entry->key, key))
            break;
        entry = entry->next;
    }
    return entry;
}
}

#include <string.h>
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

// @decomp va=0x14031e5e0 symbol=GetProfileString_14031E5E0 status=cleaned name=GetProfileString subsys=network
extern "C" DECOMP_NOINLINE bool GetProfileString_14031E5E0(
    const Value* values, const char* key, char* out, int size)
{
    const Value* v = Find(values, key);
    if (v && v->type == 2)
    {
        CopyText_1411BD6D0(out, v->text, size);
        if (size > 0)
            out[size - 1] = 0;
        return true;
    }
    memset(out, 0, size);
    return false;
}
