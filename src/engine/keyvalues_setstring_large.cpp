// Source Engine: Assigns a string value to a KeyValues node, replacing previous storage.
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

// @decomp va=0x140474fd0 symbol=SetString_140474FD0 status=cleaned name=SetString subsys=engine_core
extern "C" DECOMP_NOINLINE void SetString_140474FD0(Key* key, const char* value)
{
    Release(key->string);
    Allocator* alloc = g_pMemAlloc;
    key->string = nullptr;
    auto* old = key->wideString;
    if (!alloc)
        g_pMemAlloc = alloc = CreateGlobalMemAlloc();
    alloc->Free(old);
    key->wideString = nullptr;
    if (!value)
        value = "";
    size_t n = strlen(value);
    key->string = static_cast<char*>(Memory()->Alloc(n + 1));
    Copy_14119E100(key->string, value, n + 1);
    key->type = 1;
}
