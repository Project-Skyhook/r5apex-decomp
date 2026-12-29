// Source Engine game/shared: ScriptMenu::FindIndexedPointers implementation.
#include "tier1/utl_tree_ops.h"
#include <emmintrin.h>
#include <string.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 48>;
struct PointerArray
{
    void** data;
    s64 capacity;
    s64 growth;
    s32 size;
};
struct String
{
    char* text;
    s64 capacity;
    s64 growth;
    s64 length;
};
struct Table
{
    byte reserved[0x3d8];
    Tree keys;
};
struct Allocator
{
    void (**vtable)(Allocator*, void*);
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void SetString_14047FA30(String*, const char*, size_t);
extern "C" u16 FindTreeString_140A24B80(Tree*, const String*);
}

// @decomp va=0x140a24a90 symbol=FindIndexedPointers_140A24A90 status=cleaned name=ScriptMenu::FindIndexedPointers subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int FindIndexedPointers_140A24A90(Table* table, const char* name, void*** result)
{
    String key;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&key), _mm_setzero_si128());
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&key.growth), _mm_castps_si128(_mm_setzero_ps()));
    SetString_14047FA30(&key, name, name ? strlen(name) + 1 : 0);
    u16 index = FindTreeString_140A24B80(&table->keys, &key);
    int count = 0;
    if (index == 0xffffu)
        *result = nullptr;
    else
    {
        *result = (*reinterpret_cast<PointerArray**>(table->keys.m_pElements[index].m_pad + 0x20))->data;
        count = (*reinterpret_cast<PointerArray**>(table->keys.m_pElements[index].m_pad + 0x20))->size;
    }

    if (key.growth >= 0)
    {
        char* text = key.text;
        if (text)
        {
            Allocator* allocator = g_MemAlloc_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_MemAlloc_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, text);
        }
    }
    return count;
}
