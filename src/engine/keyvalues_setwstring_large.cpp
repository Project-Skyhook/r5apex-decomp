// Source Engine: KeyValues::SetWString finds or creates a child key and replaces its wide string buffer.

#include "tier0/platform.h"
#include <string.h>
#include <wchar.h>

namespace KeyValueStorage
{
struct Key
{
    u64 symbol;
    char* string;
    wchar_t* wideString;
    u64 value;
    byte reserved[8];
    byte type;
    Key* peer;
    Key* child;
    Key* chain;
};

struct System
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void FreeKey(Key*) = 0;
};
extern "C" byte g_KeyValues_141F105C0[];

struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}
static FORCEINLINE void Release(void* p)
{
    Memory()->Free(p);
}
extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" void* Copy_14119E100(void*, const void*, size_t);
}
using namespace KeyValueStorage;

struct KeyStorage {};
FORCEINLINE void* operator new[](size_t bytes, KeyStorage)
{
    return Memory()->Alloc(bytes);
}

// @decomp va=0x1404750f0 symbol=SetWString_1404750F0 status=cleaned name=SetWString_1404750F0 subsys=engine_core
extern "C" DECOMP_NOINLINE void SetWString_1404750F0(Key* key, const char* name, const wchar_t* value)
{
    key = FindKey_1404744E0(key, name, true);
    if (!key)
        return;
    Release(key->wideString);
    Allocator* alloc = g_pMemAlloc;
    key->wideString = nullptr;
    auto* old = key->string;
    if (!alloc)
        g_pMemAlloc = alloc = CreateGlobalMemAlloc();
    alloc->Free(old);
    key->string = nullptr;
    if (!value)
        value = L"";
    size_t n = wcslen(value);
    key->wideString = new (KeyStorage{}) wchar_t[n + 1];
    Copy_14119E100(key->wideString, value, (n + 1) * sizeof(wchar_t));
    key->type = 5;
}
