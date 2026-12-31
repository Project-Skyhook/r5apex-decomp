// Source Engine: KeyValues::SetWString finds or creates a child key and replaces its wide string buffer.

#include "keyvalues_storage.h"
#include <string.h>
#include <wchar.h>

using namespace KeyValueStorage;

// @decomp va=0x1404750f0 symbol=SetWString_1404750F0 status=cleaned name=SetWString_1404750F0 subsys=engine_core
extern "C" DECOMP_NOINLINE void SetWString_1404750F0(Key* key, const char* name, const wchar_t* value)
{
    key = KeyValueTree::FindKey<Key>(key, name, true);
    if (!key)
        return;
    Release(key->wideString);
    IMemAlloc* alloc = g_pMemAlloc;
    key->wideString = nullptr;
    auto* old = key->string;
    if (!alloc)
        g_pMemAlloc = alloc = CreateGlobalMemAlloc();
    alloc->FreeImpl(old);
    key->string = nullptr;
    if (!value)
        value = L"";
    size_t n = wcslen(value);
    key->wideString = new (StringAllocation{}) wchar_t[n + 1];
    Copy_14119E100(key->wideString, value, (n + 1) * sizeof(wchar_t));
    key->type = 5;
}
