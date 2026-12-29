// @decomp-flags /GA
// @decomp-remove-flag /GT
// CUtlRBTree node link sentinel accessors for VGUI tree instantiations.

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// CUtlRBTree::Links sentinel accessors across VGUI tree instantiations
// ---------------------------------------------------------------------------

namespace W10RBTree
{

struct Links_t
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
};

struct Links32_t
{
    s32 m_Left;
    s32 m_Right;
    s32 m_Parent;
    s32 m_Tag;
};

template <int NodeSize>
struct Node_t
{
    u8 m_Data[NodeSize];
};

template <int NodeSize>
struct RBTree_t
{
    u8                pad_00[0x08];
    Node_t<NodeSize>* m_pElements;
};

template <int NodeSize, int kId>
static __forceinline Links_t* GetLinks(RBTree_t<NodeSize>* self, u16 i)
{
    static Links_t s_Sentinel = []() {
        Links_t l;
        l.m_Left = 0xffff;
        l.m_Right = 0xffff;
        l.m_Parent = 0xffff;
        l.m_Tag = 1;
        return l;
    }();
    if (i != 0xffff)
        return reinterpret_cast<Links_t*>(&self->m_pElements[i]);
    return &s_Sentinel;
}

template <int NodeSize, int kId>
static __forceinline Links32_t* GetLinks32(RBTree_t<NodeSize>* self, s32 i)
{
    static Links32_t s_Sentinel = []() {
        Links32_t l;
        l.m_Left = -1;
        l.m_Right = -1;
        l.m_Parent = -1;
        l.m_Tag = 1;
        return l;
    }();
    if (i != -1)
        return reinterpret_cast<Links32_t*>(&self->m_pElements[i]);
    return &s_Sentinel;
}

} // namespace W10RBTree

using namespace W10RBTree;

extern "C"
{
    extern Node_t<48>* g_pGlobalRBTreeElems_w10;
}

// @decomp va=0x140481fc0 symbol=RBTree_Links_140481fc0 status=cleaned name=CUtlRBTree16<12>::Links subsys=vgui_and_input
extern "C" Links_t* RBTree_Links_140481fc0(RBTree_t<12>* self, u16 i) { return GetLinks<12, 0>(self, i); }
// @decomp va=0x14049d570 symbol=RBTree_Links_14049d570 status=cleaned name=CUtlRBTree16<20>::Links_A subsys=vgui_and_input
extern "C" Links_t* RBTree_Links_14049d570(RBTree_t<20>* self, u16 i) { return GetLinks<20, 1>(self, i); }
// @decomp va=0x14052e2c0 symbol=RBTree_Links_14052e2c0 status=cleaned name=CUtlRBTree16<20>::Links_B subsys=vgui_and_input
extern "C" Links_t* RBTree_Links_14052e2c0(RBTree_t<20>* self, u16 i) { return GetLinks<20, 2>(self, i); }
// @decomp va=0x14052ec30 symbol=RBTree_Links_14052ec30 status=cleaned name=CUtlRBTree16<72>::Links subsys=vgui_and_input
extern "C" Links_t* RBTree_Links_14052ec30(RBTree_t<72>* self, u16 i) { return GetLinks<72, 3>(self, i); }
// @decomp va=0x14052f460 symbol=RBTree_Links_14052f460 status=cleaned name=CUtlRBTree16<24>::Links_A subsys=vgui_and_input
extern "C" Links_t* RBTree_Links_14052f460(RBTree_t<24>* self, u16 i) { return GetLinks<24, 4>(self, i); }
// @decomp va=0x140535740 symbol=RBTree_Links_140535740 status=cleaned name=CUtlRBTree16<24>::Links_B subsys=vgui_and_input
extern "C" Links_t* RBTree_Links_140535740(RBTree_t<24>* self, u16 i) { return GetLinks<24, 5>(self, i); }
// @decomp va=0x140538090 symbol=RBTree_Links_140538090 status=cleaned name=CUtlRBTree16<36>::Links subsys=vgui_and_input
extern "C" Links_t* RBTree_Links_140538090(RBTree_t<36>* self, u16 i) { return GetLinks<36, 6>(self, i); }
// @decomp va=0x140481d30 symbol=RBTree_Links_140481d30 status=cleaned name=CUtlRBTree16<16>::Links subsys=vgui_and_input
extern "C" Links_t* RBTree_Links_140481d30(RBTree_t<16>* self, u16 i) { return GetLinks<16, 7>(self, i); }
// @decomp va=0x140538300 symbol=RBTree_Links_140538300 status=cleaned name=CUtlRBTree16<32>::Links subsys=vgui_and_input
extern "C" Links_t* RBTree_Links_140538300(RBTree_t<32>* self, u16 i) { return GetLinks<32, 8>(self, i); }

// @decomp va=0x1404a10d0 symbol=RBTree_Links_1404a10d0 status=cleaned name=CUtlRBTree16<48>::LinksGlobal subsys=vgui_and_input
extern "C" Links_t* RBTree_Links_1404a10d0(void* /*self*/, u16 i)
{
    static Links_t s_Sentinel = []() {
        Links_t l;
        l.m_Left = 0xffff;
        l.m_Right = 0xffff;
        l.m_Parent = 0xffff;
        l.m_Tag = 1;
        return l;
    }();
    if (i != 0xffff)
        return reinterpret_cast<Links_t*>(&g_pGlobalRBTreeElems_w10[i]);
    return &s_Sentinel;
}

// @decomp va=0x14048aa40 symbol=RBTree_Links32_14048aa40 status=cleaned name=CUtlRBTree32<32>::Links_A subsys=vgui_and_input
extern "C" Links32_t* RBTree_Links32_14048aa40(RBTree_t<32>* self, s32 i) { return GetLinks32<32, 0>(self, i); }
// @decomp va=0x1404b6910 symbol=RBTree_Links32_1404b6910 status=cleaned name=CUtlRBTree32<32>::Links_B subsys=vgui_and_input
extern "C" Links32_t* RBTree_Links32_1404b6910(RBTree_t<32>* self, s32 i) { return GetLinks32<32, 1>(self, i); }
// @decomp va=0x1404d52e0 symbol=RBTree_Links32_1404d52e0 status=cleaned name=CUtlRBTree32<32>::Links_C subsys=vgui_and_input
extern "C" Links32_t* RBTree_Links32_1404d52e0(RBTree_t<32>* self, s32 i) { return GetLinks32<32, 2>(self, i); }
// @decomp va=0x1404d5370 symbol=RBTree_Links32_1404d5370 status=cleaned name=CUtlRBTree32<32>::Links_D subsys=vgui_and_input
extern "C" Links32_t* RBTree_Links32_1404d5370(RBTree_t<32>* self, s32 i) { return GetLinks32<32, 3>(self, i); }
// @decomp va=0x1404d5400 symbol=RBTree_Links32_1404d5400 status=cleaned name=CUtlRBTree32<32>::Links_E subsys=vgui_and_input
extern "C" Links32_t* RBTree_Links32_1404d5400(RBTree_t<32>* self, s32 i) { return GetLinks32<32, 4>(self, i); }
// @decomp va=0x1404966d0 symbol=RBTree_Links32_1404966d0 status=cleaned name=CUtlRBTree32<24>::Links_A subsys=vgui_and_input
extern "C" Links32_t* RBTree_Links32_1404966d0(RBTree_t<24>* self, s32 i) { return GetLinks32<24, 5>(self, i); }
// @decomp va=0x14052e620 symbol=RBTree_Links32_14052e620 status=cleaned name=CUtlRBTree32<24>::Links_B subsys=vgui_and_input
extern "C" Links32_t* RBTree_Links32_14052e620(RBTree_t<24>* self, s32 i) { return GetLinks32<24, 6>(self, i); }
// @decomp va=0x14048ac60 symbol=RBTree_Links32_14048ac60 status=cleaned name=CUtlRBTree32<24>::Links_C subsys=vgui_and_input
extern "C" Links32_t* RBTree_Links32_14048ac60(RBTree_t<24>* self, u32 i)
{
    struct LinksQ { s64 lr; s32 p; s32 t; };
    static LinksQ s_Sentinel = []() {
        LinksQ l;
        l.lr = -1;
        l.p = -1;
        l.t = 1;
        return l;
    }();
    if (i != static_cast<u32>(-1))
        return reinterpret_cast<Links32_t*>(&self->m_pElements[i]);
    return reinterpret_cast<Links32_t*>(&s_Sentinel);
}
