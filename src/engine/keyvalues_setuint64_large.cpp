// Source Engine: Finds or creates a child KeyValues node and sets its uint64 value.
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

// @decomp va=0x140475240 symbol=SetUint64_140475240 status=cleaned name=SetUint64 subsys=engine_core
extern "C" DECOMP_NOINLINE void SetUint64_140475240(Key* key, const char* name, u64 value)
{
    key = FindKey_1404744E0(key, name, true);
    if (!key)
        return;
    Release(key->string);
    Allocator* alloc = g_pMemAlloc;
    key->string = nullptr;
    auto* old = key->wideString;
    if (!alloc)
        g_pMemAlloc = alloc = CreateGlobalMemAlloc();
    alloc->Free(old);
    auto* memory = g_pMemAlloc;
    key->wideString = nullptr;
    if (!memory)
        g_pMemAlloc = memory = CreateGlobalMemAlloc();
    key->string = static_cast<char*>(memory->Alloc(sizeof(value)));
    *reinterpret_cast<u64*>(key->string) = value;
    key->type = 7;
}
