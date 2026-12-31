#pragma once

#include "tier0/memalloc.h"
#include "tier0/memalloc_init.h"
#include "tier1/keyvalues_lookup.h"
#include "tier1/keyvalues_system.h"

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" void* Copy_14119E100(void*, const void*, size_t);

namespace KeyValueStorage
{
struct Key
{
    u64 symbol;
    char* string;
    wchar_t* wideString;
    union { int integer; float number; u64 value; };
    byte reserved[8];
    signed char type;
    Key* peer;
    Key* child;
    Key* chain;
};

static_assert(offsetof(Key, string) == 0x08, "KeyValues string offset");
static_assert(offsetof(Key, wideString) == 0x10, "KeyValues wide string offset");
static_assert(offsetof(Key, value) == 0x18, "KeyValues value offset");
static_assert(offsetof(Key, type) == 0x28, "KeyValues type offset");
static_assert(offsetof(Key, peer) == 0x30, "KeyValues peer offset");
static_assert(offsetof(Key, child) == 0x38, "KeyValues child offset");

static FORCEINLINE IMemAlloc* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE void Release(void* p)
{
    Memory()->FreeImpl(p);
}

struct StringAllocation {};
}

FORCEINLINE void* operator new[](size_t bytes, KeyValueStorage::StringAllocation)
{
    return KeyValueStorage::Memory()->AllocImpl(bytes);
}

extern "C" void SetWString_1404750F0(KeyValueStorage::Key*, const char*, const wchar_t*);
extern "C" void SetString_140474FD0(KeyValueStorage::Key*, const char*);
extern "C" void SetUint64_140475240(KeyValueStorage::Key*, const char*, u64);
