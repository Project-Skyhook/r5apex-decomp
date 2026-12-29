// Source Engine: Recursively destroys a KeyValues hierarchy and frees its nodes.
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

// @decomp va=0x140473210 symbol=DestroyKeyValues_140473210 status=cleaned name=DestroyKeyValues subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyKeyValues_140473210(Key* key)
{
    for (Key* node = key->child; node; )
    {
        Key* next = node->peer;
        node->peer = nullptr;
        DestroyKeyValues_140473210(node);
        reinterpret_cast<System*>(g_KeyValues_141F105C0)->FreeKey(node);
        node = next;
    }
    for (Key* node = key->peer; node && node != key; )
    {
        Key* next = node->peer;
        node->peer = nullptr;
        DestroyKeyValues_140473210(node);
        reinterpret_cast<System*>(g_KeyValues_141F105C0)->FreeKey(node);
        node = next;
    }
    Release(key->string);
    Allocator* alloc = g_pMemAlloc;
    key->string = nullptr;
    auto* old = key->wideString;
    if (!alloc)
        g_pMemAlloc = alloc = CreateGlobalMemAlloc();
    alloc->Free(old);
    key->wideString = nullptr;
}
