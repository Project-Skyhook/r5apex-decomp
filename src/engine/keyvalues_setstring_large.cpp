// Source Engine: Assigns a string value to a KeyValues node, replacing previous storage.
#include "keyvalues_storage.h"
#include <string.h>
#include <wchar.h>

using namespace KeyValueStorage;

// @decomp va=0x140474fd0 symbol=SetString_140474FD0 status=cleaned name=SetString subsys=engine_core
extern "C" DECOMP_NOINLINE void SetString_140474FD0(Key* key, const char* value)
{
    Release(key->string);
    IMemAlloc* alloc = g_pMemAlloc;
    key->string = nullptr;
    auto* old = key->wideString;
    if (!alloc)
        g_pMemAlloc = alloc = CreateGlobalMemAlloc();
    alloc->FreeImpl(old);
    key->wideString = nullptr;
    if (!value)
        value = "";
    size_t n = strlen(value);
    key->string = static_cast<char*>(Memory()->AllocImpl(n + 1));
    Copy_14119E100(key->string, value, n + 1);
    key->type = 1;
}
