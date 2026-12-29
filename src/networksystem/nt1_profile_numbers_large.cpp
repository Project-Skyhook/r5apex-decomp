// Source Engine networksystem: GetBool, GetInt, GetUnsigned, and 2 more helpers.
#include "tier0/platform.h"

namespace
{
struct Value
{
    const char* key;
    unsigned type;
    s64 number;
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

// @decomp va=0x14031e670 symbol=GetBool_14031E670 status=cleaned name=GetBool subsys=network
extern "C" DECOMP_NOINLINE bool GetBool_14031E670(const Value* values, const char* key, bool* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 16 || v->type == 32 || v->type == 64))
    {
        *out = v->number > 0;
        return true;
    }
    *out = 0;
    return false;
}

// @decomp va=0x14031e6f0 symbol=GetInt_14031E6F0 status=cleaned name=GetInt subsys=network
extern "C" DECOMP_NOINLINE bool GetInt_14031E6F0(const Value* values, const char* key, int* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64))
    {
        *out = static_cast<int>(v->number);
        return true;
    }
    *out = 0;
    return false;
}

// @decomp va=0x14031e770 symbol=GetUnsigned_14031E770 status=cleaned name=GetUnsigned subsys=network
extern "C" DECOMP_NOINLINE bool GetUnsigned_14031E770(const Value* values, const char* key, unsigned* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64 || v->type == 128))
    {
        *out = static_cast<unsigned>(v->number);
        return true;
    }
    *out = 0;
    return false;
}

// @decomp va=0x14031e7f0 symbol=GetInt64_14031E7F0 status=cleaned name=GetInt64 subsys=network
extern "C" DECOMP_NOINLINE bool GetInt64_14031E7F0(const Value* values, const char* key, s64* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64))
    {
        *out = static_cast<s64>(v->number);
        return true;
    }
    *out = 0;
    return false;
}

// @decomp va=0x14031e870 symbol=GetUInt64_14031E870 status=cleaned name=GetUInt64 subsys=network
extern "C" DECOMP_NOINLINE bool GetUInt64_14031E870(const Value* values, const char* key, u64* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64 || v->type == 128))
    {
        *out = static_cast<u64>(v->number);
        return true;
    }
    *out = 0;
    return false;
}
