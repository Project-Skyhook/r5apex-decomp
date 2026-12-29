// @decomp-flags /GA
// Source Tier1: CUtlRBTree::Links sentinel accessors (16-bit and 32-bit index variants)

#include "tier0/platform.h"
#include <intrin.h>

template <size_t NodeSize>
struct RBNode16
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad[NodeSize - 8];

    RBNode16()
    {
        _ReadWriteBarrier();
        m_Left = 0xFFFF;
        m_Right = 0xFFFF;
        m_Parent = 0xFFFF;
        m_Tag = 1;
    }
};

template <size_t NodeSize>
struct CUtlRBTree16
{
    void*               m_LessFunc;  // +0x00
    RBNode16<NodeSize>* m_pElements; // +0x08
};

// Returns a pointer to element idx, or a per-instantiation invalid sentinel node for 0xFFFF.
template <size_t NodeSize, u64 InstId>
static __forceinline RBNode16<NodeSize>* GetRBTreeLinks16(CUtlRBTree16<NodeSize>* pTree, u16 idx)
{
    static RBNode16<NodeSize> s_InvalidNode;
    RBNode16<NodeSize>* nil = &s_InvalidNode;
    if (idx != 0xFFFF)
        return &pTree->m_pElements[idx];
    return nil;
}

struct RBNode32
{
    s32 m_Left;
    s32 m_Right;
    s32 m_Parent;
    s32 m_Tag;

    RBNode32()
    {
        _mm_storeu_si128((__m128i*)this, _mm_setr_epi32(-1, -1, -1, 1));
    }
};

struct CUtlRBTree32
{
    void* m_LessFunc;  // +0x00
    u8*   m_pElements; // +0x08
};

template <u64 InstId>
static __forceinline RBNode32* GetInvalidSentinel32()
{
    static RBNode32 s_InvalidNode;
    return &s_InvalidNode;
}

extern "C" {

// @decomp va=0x1401ea0e0 symbol=RBTree16_Links24_A status=cleaned name=CUtlRBTree<Node24,u16>::Links_A subsys=engine_core
RBNode16<24>* RBTree16_Links24_A(CUtlRBTree16<24>* pTree, u16 idx)
{
    return GetRBTreeLinks16<24, 0x1401ea0e0>(pTree, idx);
}

// @decomp va=0x14026b9c0 symbol=RBTree16_Links24_B status=cleaned name=CUtlRBTree<Node24,u16>::Links_B subsys=engine_core
RBNode16<24>* RBTree16_Links24_B(CUtlRBTree16<24>* pTree, u16 idx)
{
    return GetRBTreeLinks16<24, 0x14026b9c0>(pTree, idx);
}

// @decomp va=0x14026bf70 symbol=RBTree16_Links72_A status=cleaned name=CUtlRBTree<Node72,u16>::Links_A subsys=engine_core
RBNode16<72>* RBTree16_Links72_A(CUtlRBTree16<72>* pTree, u16 idx)
{
    return GetRBTreeLinks16<72, 0x14026bf70>(pTree, idx);
}

// @decomp va=0x1402a76a0 symbol=RBTree16_Links24_C status=cleaned name=CUtlRBTree<Node24,u16>::Links_C subsys=engine_core
RBNode16<24>* RBTree16_Links24_C(CUtlRBTree16<24>* pTree, u16 idx)
{
    return GetRBTreeLinks16<24, 0x1402a76a0>(pTree, idx);
}

// @decomp va=0x1402ce040 symbol=RBTree16_Links24_Net status=cleaned name=CUtlRBTree<Node24,u16>::Links_Net subsys=network
RBNode16<24>* RBTree16_Links24_Net(CUtlRBTree16<24>* pTree, u16 idx)
{
    return GetRBTreeLinks16<24, 0x1402ce040>(pTree, idx);
}

// @decomp va=0x1402ce560 symbol=RBTree16_Links72_Net status=cleaned name=CUtlRBTree<Node72,u16>::Links_Net subsys=network
RBNode16<72>* RBTree16_Links72_Net(CUtlRBTree16<72>* pTree, u16 idx)
{
    return GetRBTreeLinks16<72, 0x1402ce560>(pTree, idx);
}

// @decomp va=0x14033fde0 symbol=RBTree16_Links160_Net status=cleaned name=CUtlRBTree<Node160,u16>::Links_Net subsys=network
RBNode16<160>* RBTree16_Links160_Net(CUtlRBTree16<160>* pTree, u16 idx)
{
    return GetRBTreeLinks16<160, 0x14033fde0>(pTree, idx);
}

// @decomp va=0x1402244b0 symbol=RBTree16_Links16_A status=cleaned name=CUtlRBTree<Node16,u16>::Links_A subsys=engine_core
RBNode16<16>* RBTree16_Links16_A(CUtlRBTree16<16>* pTree, u16 idx)
{
    return GetRBTreeLinks16<16, 0x1402244b0>(pTree, idx);
}

// @decomp va=0x140224800 symbol=RBTree16_Links16_B status=cleaned name=CUtlRBTree<Node16,u16>::Links_B subsys=engine_core
RBNode16<16>* RBTree16_Links16_B(CUtlRBTree16<16>* pTree, u16 idx)
{
    return GetRBTreeLinks16<16, 0x140224800>(pTree, idx);
}

// @decomp va=0x140225610 symbol=RBTree16_Links32_A status=cleaned name=CUtlRBTree<Node32,u16>::Links_A subsys=engine_core
RBNode16<32>* RBTree16_Links32_A(CUtlRBTree16<32>* pTree, u16 idx)
{
    return GetRBTreeLinks16<32, 0x140225610>(pTree, idx);
}

// @decomp va=0x1402a6900 symbol=RBTree16_Links76_A status=cleaned name=CUtlRBTree<Node76,u16>::Links_A subsys=engine_core
RBNode16<76>* RBTree16_Links76_A(CUtlRBTree16<76>* pTree, u16 idx)
{
    return GetRBTreeLinks16<76, 0x1402a6900>(pTree, idx);
}

// @decomp va=0x1402ce2b0 symbol=RBTree16_Links32_Net status=cleaned name=CUtlRBTree<Node32,u16>::Links_Net subsys=network
RBNode16<32>* RBTree16_Links32_Net(CUtlRBTree16<32>* pTree, u16 idx)
{
    return GetRBTreeLinks16<32, 0x1402ce2b0>(pTree, idx);
}

// @decomp va=0x1401f8a50 symbol=RBTree32_Links24_A status=cleaned name=CUtlRBTree<Node24,s32>::Links_A subsys=engine_core
RBNode32* RBTree32_Links24_A(CUtlRBTree32* pTree, s32 idx)
{
    RBNode32* nil = GetInvalidSentinel32<0x1401f8a50>();
    if (idx != -1)
        return (RBNode32*)(pTree->m_pElements + (ptrdiff_t)idx * 24);
    return nil;
}

// @decomp va=0x140224770 symbol=RBTree32_Links24_B status=cleaned name=CUtlRBTree<Node24,s32>::Links_B subsys=engine_core
RBNode32* RBTree32_Links24_B(CUtlRBTree32* pTree, s32 idx)
{
    RBNode32* nil = GetInvalidSentinel32<0x140224770>();
    if (idx != -1)
        return (RBNode32*)(pTree->m_pElements + (ptrdiff_t)idx * 24);
    return nil;
}

// @decomp va=0x14026b570 symbol=RBTree32_Links48_A status=cleaned name=CUtlRBTree<Node48,s32>::Links_A subsys=engine_core
RBNode32* RBTree32_Links48_A(CUtlRBTree32* pTree, s32 idx)
{
    RBNode32* nil = GetInvalidSentinel32<0x14026b570>();
    if (idx != -1)
        return (RBNode32*)(pTree->m_pElements + (ptrdiff_t)idx * 48);
    return nil;
}

// @decomp va=0x1402a0e70 symbol=RBTree32_Links40_A status=cleaned name=CUtlRBTree<Node40,s32>::Links_A subsys=engine_core
RBNode32* RBTree32_Links40_A(CUtlRBTree32* pTree, s32 idx)
{
    RBNode32* nil = GetInvalidSentinel32<0x1402a0e70>();
    if (idx != -1)
        return (RBNode32*)(pTree->m_pElements + (ptrdiff_t)idx * 40);
    return nil;
}

} // extern "C"
