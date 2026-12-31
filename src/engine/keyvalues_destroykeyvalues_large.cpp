// Source Engine: Recursively destroys a KeyValues hierarchy and frees its nodes.
#include "keyvalues_storage.h"
#include <string.h>
#include <wchar.h>

using namespace KeyValueStorage;

// @decomp va=0x140473210 symbol=DestroyKeyValues_140473210 status=cleaned name=DestroyKeyValues subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyKeyValues_140473210(Key* key)
{
    for (Key* node = key->child; node; )
    {
        Key* next = node->peer;
        node->peer = nullptr;
        DestroyKeyValues_140473210(node);
        KeyValueTree::GetSystem()->Free(node);
        node = next;
    }
    for (Key* node = key->peer; node && node != key; )
    {
        Key* next = node->peer;
        node->peer = nullptr;
        DestroyKeyValues_140473210(node);
        KeyValueTree::GetSystem()->Free(node);
        node = next;
    }
    Release(key->string);
    IMemAlloc* alloc = g_pMemAlloc;
    key->string = nullptr;
    auto* old = key->wideString;
    if (!alloc)
        g_pMemAlloc = alloc = CreateGlobalMemAlloc();
    alloc->FreeImpl(old);
    key->wideString = nullptr;
}
