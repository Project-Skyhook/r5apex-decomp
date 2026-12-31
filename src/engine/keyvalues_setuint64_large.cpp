// Source Engine: Finds or creates a child KeyValues node and sets its uint64 value.
#include "keyvalues_storage.h"
#include <string.h>
#include <wchar.h>

using namespace KeyValueStorage;

// @decomp va=0x140475240 symbol=SetUint64_140475240 status=cleaned name=SetUint64 subsys=engine_core
extern "C" DECOMP_NOINLINE void SetUint64_140475240(Key* key, const char* name, u64 value)
{
    key = KeyValueTree::FindKey<Key>(key, name, true);
    if (!key)
        return;
    Release(key->string);
    IMemAlloc* alloc = g_pMemAlloc;
    key->string = nullptr;
    auto* old = key->wideString;
    if (!alloc)
        g_pMemAlloc = alloc = CreateGlobalMemAlloc();
    alloc->FreeImpl(old);
    auto* memory = g_pMemAlloc;
    key->wideString = nullptr;
    if (!memory)
        g_pMemAlloc = memory = CreateGlobalMemAlloc();
    key->string = static_cast<char*>(memory->AllocImpl(sizeof(value)));
    *reinterpret_cast<u64*>(key->string) = value;
    key->type = 7;
}
