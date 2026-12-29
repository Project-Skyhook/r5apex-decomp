// @decomp-flags /GA
// Source Engine tier1: red-black tree link maintenance helpers for 32-bit keyed UtlRBTree.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct TreeLinks32
{
    int left, right, parent, color;
    TreeLinks32() { _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1)); }
};

struct Tree32
{
    void* reserved;
    u8* nodes;
};

// Each tree specialization owns its own black sentinel.
template<u64 Id>
static FORCEINLINE TreeLinks32* TreeSentinel()
{
    static TreeLinks32 sentinel;
    return &sentinel;
}
}

extern "C" u8* g_TreeNodes_14173CB98;

// @decomp va=0x14026e7c0 symbol=Tree32_Links_26E7C0 status=cleaned name=UtlRBTree32::Unlink_26E7C0 subsys=engine_core
extern "C" DECOMP_NOINLINE TreeLinks32* Tree32_Links_26E7C0(Tree32*, int index)
{
    TreeLinks32* nil = TreeSentinel<0x14026e7c0>();
    if (index != -1)
        return reinterpret_cast<TreeLinks32*>(g_TreeNodes_14173CB98 + ptrdiff_t(index) * 32);
    return nil;
}

extern "C" u8* g_TreeNodes_141F0B0D8;

// @decomp va=0x14053c220 symbol=Tree32_Links_53C220 status=cleaned name=UtlRBTree32::Unlink_53C220 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE TreeLinks32* Tree32_Links_53C220(Tree32*, int index)
{
    TreeLinks32* nil = TreeSentinel<0x14053c220>();
    if (index != -1)
        return reinterpret_cast<TreeLinks32*>(g_TreeNodes_141F0B0D8 + ptrdiff_t(index) * 32);
    return nil;
}

extern "C" u8* g_TreeNodes_1422D3B38;

// @decomp va=0x140711e40 symbol=Tree32_Links_711E40 status=cleaned name=UtlRBTree32::Unlink_711E40 subsys=client_entities
extern "C" DECOMP_NOINLINE TreeLinks32* Tree32_Links_711E40(Tree32*, int index)
{
    TreeLinks32* nil = TreeSentinel<0x140711e40>();
    if (index != -1)
        return reinterpret_cast<TreeLinks32*>(g_TreeNodes_1422D3B38 + ptrdiff_t(index) * 32);
    return nil;
}

extern "C" u8* g_TreeNodes_1422C8CF8;

// @decomp va=0x1407121a0 symbol=Tree32_Links_7121A0 status=cleaned name=UtlRBTree32::Unlink_7121A0 subsys=client_entities
extern "C" DECOMP_NOINLINE TreeLinks32* Tree32_Links_7121A0(Tree32*, int index)
{
    TreeLinks32* nil = TreeSentinel<0x1407121a0>();
    if (index != -1)
        return reinterpret_cast<TreeLinks32*>(g_TreeNodes_1422C8CF8 + ptrdiff_t(index) * 32);
    return nil;
}

extern "C" u8* g_TreeNodes_142323388;

// @decomp va=0x140901340 symbol=Tree32_Links_901340 status=cleaned name=UtlRBTree32::Unlink_901340 subsys=client_entities
extern "C" DECOMP_NOINLINE TreeLinks32* Tree32_Links_901340(Tree32*, int index)
{
    TreeLinks32* nil = TreeSentinel<0x140901340>();
    if (index != -1)
        return reinterpret_cast<TreeLinks32*>(g_TreeNodes_142323388 + ptrdiff_t(index) * 32);
    return nil;
}

extern "C" u8* g_TreeNodes_14238CDD8;

// @decomp va=0x140c91320 symbol=Tree32_Links_C91320 status=cleaned name=UtlRBTree32::Unlink_C91320 subsys=server_and_world
extern "C" DECOMP_NOINLINE TreeLinks32* Tree32_Links_C91320(Tree32*, int index)
{
    TreeLinks32* nil = TreeSentinel<0x140c91320>();
    if (index != -1)
        return reinterpret_cast<TreeLinks32*>(g_TreeNodes_14238CDD8 + ptrdiff_t(index) * 32);
    return nil;
}

extern "C" u8* g_TreeNodes_141F0A738;

// @decomp va=0x1404d4e70 symbol=Tree32_Links_4D4E70 status=cleaned name=UtlRBTree32::Unlink_4D4E70 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE TreeLinks32* Tree32_Links_4D4E70(Tree32*, int index)
{
    TreeLinks32* nil = TreeSentinel<0x1404d4e70>();
    if (index != -1)
        return reinterpret_cast<TreeLinks32*>(g_TreeNodes_141F0A738 + ptrdiff_t(index) * 56);
    return nil;
}

extern "C" u8* g_TreeNodes_1427BA0D8;

// @decomp va=0x140e7fad0 symbol=Tree32_Links_E7FAD0 status=cleaned name=UtlRBTree32::Unlink_E7FAD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE TreeLinks32* Tree32_Links_E7FAD0(Tree32*, int index)
{
    TreeLinks32* nil = TreeSentinel<0x140e7fad0>();
    if (index != -1)
        return reinterpret_cast<TreeLinks32*>(g_TreeNodes_1427BA0D8 + ptrdiff_t(index) * 40);
    return nil;
}
