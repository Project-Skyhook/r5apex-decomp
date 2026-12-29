// Source Engine game/shared: FindTreeString implementation.
#include "tier1/utl_tree_ops.h"
#include <emmintrin.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 48>;
using Node = UtlTree::RBNode<u16, 48>;

struct String
{
    char* text;
    s64 capacity;
    s64 growth;
    s64 length;
};
struct Temporary
{
    String string;
    byte extra[16];
};
struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void SetString_14047FA30(Temporary*, const char*, size_t);
extern "C" Node* TreeLinks_140A25410(Tree*, u16);
}

// @decomp va=0x140a24b80 symbol=FindTreeString_140A24B80 status=cleaned name=FindTreeString subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 FindTreeString_140A24B80(Tree* tree, const String* key)
{
    Temporary temporary;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&temporary.string), _mm_setzero_si128());
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&temporary.string.growth), _mm_castps_si128(_mm_setzero_ps()));
    SetString_14047FA30(&temporary, key->text, key->length);
    u16 index = tree->m_Root;
    while (index != 0xffffu)
    {
        if (tree->m_LessFunc(&temporary, tree->m_pElements[index].m_pad))
            index = TreeLinks_140A25410(tree, index)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[index].m_pad, &temporary))
            index = TreeLinks_140A25410(tree, index)->m_Right;
        else
            break;
    }

    temporary.string.length = 0;
    if (temporary.string.growth >= 0 && temporary.string.text)
    {
        Allocator* allocator = g_MemAlloc_14D40B538;
        char* text = temporary.string.text;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            text = temporary.string.text;
            g_MemAlloc_14D40B538 = allocator;
        }
        allocator->vtable[5](allocator, text);
    }
    return index;
}
