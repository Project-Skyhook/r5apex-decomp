#pragma once

#include "tier1/keyvalues_system.h"

namespace KeyValueTree
{
struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    const char* string;
    const wchar_t* wideString;
    union
    {
        void* value;
        int integer;
        float number;
    };
    byte reserved[8];
    union
    {
        int flags;
        struct { signed char type; byte options; u16 nameHigh; };
    };
    Key* peer;
    static FORCEINLINE Key* Next(Key* key) { return key ? key->peer : nullptr; }
    Key* child;
    Key* chain;
    void* data;

    static void* operator new(size_t size) noexcept
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->Alloc(int(size));
    }

    FORCEINLINE Key(const char* name)
    {
        symbol = 0;
        nameLow = 0;
        flags = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        string = nullptr;
        wideString = nullptr;
        value = nullptr;
        int id = -1;
        int exact = reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetSymbol(&id, name, true);
        symbol = id;
        nameLow = exact;
        nameHigh = exact >> 8;
    }
};

static_assert(sizeof(Key) == 0x50, "KeyValues size");
static_assert(offsetof(Key, value) == 0x18, "KeyValues value offset");
static_assert(offsetof(Key, flags) == 0x28, "KeyValues type offset");
static_assert(offsetof(Key, peer) == 0x30, "KeyValues peer offset");
static_assert(offsetof(Key, child) == 0x38, "KeyValues child offset");

static FORCEINLINE Key* NewKey(const char* name)
{
    return new Key(name);
}
}
