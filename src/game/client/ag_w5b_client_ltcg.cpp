// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine client entities: LTCG entity factory Create() stubs and
// 16-bit CUtlRBTree rotations.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW5bClientLtcg
{
struct IMemAlloc
{
    virtual void  Reserved() = 0;
    virtual void* Alloc(size_t size) = 0;
};

struct FactObjD80
{
    void** vtbl00;
    u8     m_pad08[0x08];
    void** vtbl10;
    void** vtbl18;
    void** vtbl20;
    void** vtbl28;
    u8     m_pad30[0xD80 - 0x30];
};

struct FactEnt5fa
{
    void** vtbl00;
    u8     m_pad08[0x08];
    void** vtbl10;
    void** vtbl18;
    void** vtbl20;
    void** vtbl28;
    u8     m_pad30[0x742 - 0x30];
    u16    m_wId742;
    u8     m_pad744[0xA40 - 0x744];
};

struct FactEnt6d8
{
    void** vtbl00;
    u8     m_pad08[0x08];
    void** vtbl10;
    void** vtbl18;
    void** vtbl20;
    void** vtbl28;
    u8     m_pad30[0x742 - 0x30];
    u16    m_wId742;
    u8     m_pad744[0xA80 - 0x744];
};

struct Node24
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad08[0x10];
}; // 0x18

struct Tree16
{
    u8      m_pad00[0x08];
    Node24* m_pElements; // +0x08
    u8      m_pad10[0x10];
    u16     m_Root;      // +0x20
};

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};
} // namespace AgW5bClientLtcg

using namespace AgW5bClientLtcg;

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14d40b538;
    extern void*      g_pEnt88a_16859e480;
    extern Tree16     g_Tree_142327de0;

    extern void* g_vtbl_88a0_1414554b8;
    extern void* g_vtbl_88a1_141452be8;
    extern void* g_vtbl_88a2_141455c48;
    extern void* g_vtbl_88a3_14144d278;
    extern void* g_vtbl_88a4_141453668;
    extern void* g_vtbl_88init_1414555b8;

    extern void* g_vtbl_5fa0_1413d7c30;
    extern void* g_vtbl_5fa1_1413cb290;
    extern void* g_vtbl_5fa2_1413d7060;
    extern void* g_vtbl_5fa3_1413dc750;
    extern void* g_vtbl_5fa4_1413e5238;

    extern void* g_vtbl_6d80_1413f3530;
    extern void* g_vtbl_6d81_1413f7058;
    extern void* g_vtbl_6d82_1413f1788;
    extern void* g_vtbl_6d83_1413faab0;
    extern void* g_vtbl_6d84_1413f2160;

    extern IMemAlloc* InitMemAlloc_140462930();
    extern void       MemSet_14119FFD0(void* dst, s32 val, size_t n);
    extern void       Ent88a_Ctor_140886A00(void* self);
    extern void       BaseEnt_Ctor_1406161B0(void* self);
    extern void       Ent6d8_Ctor_1405B8F00(void* self);

    extern void g_rhSink_140000001(u16 id);
    extern DECOMP_NOINLINE void ReleaseHandle_1405C8870(void* unused, u16 id)
    {
        (void)unused;
        g_rhSink_140000001(id);
    }
}

namespace AgW5bClientLtcg
{
static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    IMemAlloc* alloc = g_pMemAlloc_14d40b538;
    if (!alloc)
    {
        alloc = InitMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = alloc;
    }
    return alloc;
}

static FORCEINLINE void* MemAllocZero(size_t size)
{
    void* mem = GetMemAlloc()->Alloc(size);
    MemSet_14119FFD0(mem, 0, size);
    return mem;
}

template <typename T>
static FORCEINLINE void* ReturnAdjusted(T* p, void* result)
{
    if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(p))))
        return nullptr;
    return result;
}

static DECOMP_NOINLINE Node24* TreeLinks_1409015C0(Tree16*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xFFFFu) ? reinterpret_cast<Node24*>(&nil) : &g_Tree_142327de0.m_pElements[index];
}

static FORCEINLINE void RotateLeft_Tree16(u16 elem)
{
    u16 right = TreeLinks_1409015C0(nullptr, elem)->m_Right;
    u16 nr = TreeLinks_1409015C0(nullptr, right)->m_Left;
    g_Tree_142327de0.m_pElements[elem].m_Right = nr;
    if (TreeLinks_1409015C0(nullptr, right)->m_Left != 0xFFFFu)
    {
        u16 child = TreeLinks_1409015C0(nullptr, right)->m_Left;
        reinterpret_cast<Node24*>(child * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_1409015C0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node24*>(right * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_142327de0.m_Root)
    {
        if (TreeLinks_1409015C0(nullptr, TreeLinks_1409015C0(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_142327de0.m_pElements[TreeLinks_1409015C0(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_142327de0.m_pElements[TreeLinks_1409015C0(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_142327de0.m_Root = right;

    static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements[promoted].m_Left = elem;
    if (elem != 0xFFFFu)
    {
        Node24* base = static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node24) + reinterpret_cast<u64>(base) + 4) = right;
    }
}

static FORCEINLINE void RotateRight_Tree16(u16 elem)
{
    u16 left = TreeLinks_1409015C0(nullptr, elem)->m_Left;
    u16 nl = TreeLinks_1409015C0(nullptr, left)->m_Right;
    g_Tree_142327de0.m_pElements[elem].m_Left = nl;
    if (TreeLinks_1409015C0(nullptr, left)->m_Right != 0xFFFFu)
    {
        u16 child = TreeLinks_1409015C0(nullptr, left)->m_Right;
        reinterpret_cast<Node24*>(child * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_1409015C0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node24*>(left * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_142327de0.m_Root)
    {
        if (TreeLinks_1409015C0(nullptr, TreeLinks_1409015C0(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_142327de0.m_pElements[TreeLinks_1409015C0(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_142327de0.m_pElements[TreeLinks_1409015C0(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_142327de0.m_Root = left;

    static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements[promoted].m_Right = elem;
    if (elem != 0xFFFFu)
    {
        Node24* base = static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node24) + reinterpret_cast<u64>(base) + 4) = left;
    }
}
} // namespace AgW5bClientLtcg

// @decomp va=0x14088ad00 symbol=CreateEnt88a_14088AD00 status=cleaned name=sub_14088ad00 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateEnt88a_14088AD00(s32 entnum, s32 serialNum)
{
    FactObjD80* p = static_cast<FactObjD80*>(MemAllocZero(0xD80));
    if (p)
    {
        Ent88a_Ctor_140886A00(p);
        void* res = &p->vtbl18;
        p->vtbl00 = &g_vtbl_88a0_1414554b8;
        g_pEnt88a_16859e480 = p;
        p->vtbl10 = &g_vtbl_88a1_141452be8;
        *static_cast<void**>(res) = &g_vtbl_88a2_141455c48;
        p->vtbl20 = &g_vtbl_88a3_14144d278;
        p->vtbl28 = &g_vtbl_88a4_141453668;
        reinterpret_cast<void (*)(void*, s32, s32, bool)>(g_vtbl_88init_1414555b8)(p, entnum, serialNum, true);
        return ReturnAdjusted(p, res);
    }
    return nullptr;
}

// @decomp va=0x1405fada0 symbol=CreateEnt5fa_1405FADA0 status=cleaned name=sub_1405fada0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateEnt5fa_1405FADA0(s32 entnum, s32 serialNum)
{
    FactEnt5fa* p = static_cast<FactEnt5fa*>(MemAllocZero(0xA40));
    if (p)
    {
        BaseEnt_Ctor_1406161B0(p);
        u16 id = p->m_wId742;
        p->vtbl00 = &g_vtbl_5fa0_1413d7c30;
        p->vtbl10 = &g_vtbl_5fa1_1413cb290;
        p->vtbl18 = &g_vtbl_5fa2_1413d7060;
        p->vtbl20 = &g_vtbl_5fa3_1413dc750;
        p->vtbl28 = &g_vtbl_5fa4_1413e5238;
        if (id != 0xFFFFu && id != 0xFFFDu)
            ReleaseHandle_1405C8870(nullptr, id);
        p->m_wId742 = 0xFFFDu;
        reinterpret_cast<void (*)(void*, s32, s32, bool)>(p->vtbl00[0x100 / 8])(p, entnum, serialNum, true);
        return ReturnAdjusted(p, &p->vtbl18);
    }
    return nullptr;
}

// @decomp va=0x1406d8df0 symbol=CreateEnt6d8_1406D8DF0 status=cleaned name=sub_1406d8df0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateEnt6d8_1406D8DF0(s32 entnum, s32 serialNum)
{
    FactEnt6d8* p = static_cast<FactEnt6d8*>(MemAllocZero(0xA80));
    if (p)
    {
        Ent6d8_Ctor_1405B8F00(p);
        u16 id = p->m_wId742;
        p->vtbl00 = &g_vtbl_6d80_1413f3530;
        p->vtbl10 = &g_vtbl_6d81_1413f7058;
        p->vtbl18 = &g_vtbl_6d82_1413f1788;
        p->vtbl20 = &g_vtbl_6d83_1413faab0;
        p->vtbl28 = &g_vtbl_6d84_1413f2160;
        if (id != 0xFFFFu && id != 0xFFFDu)
            ReleaseHandle_1405C8870(nullptr, id);
        p->m_wId742 = 0xFFFDu;
        reinterpret_cast<void (*)(void*, s32, s32, bool)>(p->vtbl00[0x100 / 8])(p, entnum, serialNum, true);
        return ReturnAdjusted(p, &p->vtbl18);
    }
    return nullptr;
}

// @decomp va=0x140903340 symbol=RbRotateLeft_140903340 status=cleaned name=sub_140903340 subsys=client_entities
extern "C" DECOMP_NOINLINE void RbRotateLeft_140903340(Tree16*, u16 elem)
{
    RotateLeft_Tree16(elem);
}

// @decomp va=0x140903490 symbol=RbRotateRight_140903490 status=cleaned name=sub_140903490 subsys=client_entities
extern "C" DECOMP_NOINLINE void RbRotateRight_140903490(Tree16*, u16 elem)
{
    RotateRight_Tree16(elem);
}
