// VGUI tree selection and panel handle flag helpers (vgui_and_input).
#include "tier0/platform.h"

namespace AgW5kVguiExact
{
struct VPanelHandleEntry
{
    u32   serial;
    u32   pad04;
    void* panel;
};

template <typename T>
struct UtlLLSlot
{
    T*  m_Element;
    s32 m_Previous;
    s32 m_Next;
};

template <typename T>
struct UtlLL
{
    UtlLLSlot<T>* m_pMemory;
    s32           m_nAllocationCount;
    u8            pad0C[0x20];
    s32           m_MaxElement;

    bool IsInMemory(s32 elem) const
    {
        return (m_pMemory[elem].m_Previous != elem) || (m_pMemory[elem].m_Next == elem);
    }
    bool IsValidIndex(s32 elem) const
    {
        return (static_cast<u32>(elem) < static_cast<u32>(m_nAllocationCount)) && (elem <= m_MaxElement) && IsInMemory(elem);
    }
    T* Element(s32 elem) const { return m_pMemory[elem].m_Element; }
};

struct TreeItem
{
    u8  pad00[0x2c0];
    u8* m_pSub;
};

struct CVGuiTree
{
    u8              pad00[0x280];
    UtlLL<TreeItem> m_Items;
};

extern "C"
{
    extern VPanelHandleEntry* g_VPanelEntries;
    extern u32                g_VPanelCount;

    void TreeSelect_140504240(void* self);
}

static FORCEINLINE void* HandleToObj(u32 h)
{
    if (h != 0xffffffffu)
    {
        u32 idx = h & 0xfffffu;
        if (idx < g_VPanelCount)
        {
            VPanelHandleEntry* e = &g_VPanelEntries[idx];
            u32 ser = h >> 20;
            u32 raw = e->serial;
            if ((raw & 0x7fffffffu) == ser && static_cast<s32>(raw) >= 0)
                return e->panel;
        }
    }
    return nullptr;
}
} // namespace AgW5kVguiExact

using namespace AgW5kVguiExact;

// @decomp va=0x14050a050 size=77 symbol=CVGuiTree_CheckSelect_14050A050 status=cleaned name=CVGuiTree__vfunc_285 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGuiTree_CheckSelect_14050A050(CVGuiTree* self, s32 idx)
{
    if (self->m_Items.IsValidIndex(idx))
    {
        u8* p = self->m_Items.Element(idx)->m_pSub;
        if (p[0x790] && !p[0x76c])
            TreeSelect_140504240(p);
    }
}

// @decomp va=0x1404c8360 size=84 symbol=Panel_CheckHandleFlag_1404C8360 status=cleaned name=sub_1404c8360 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_CheckHandleFlag_1404C8360(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 0xe8);
    if (h != 0xffffffffu)
    {
        void* obj = HandleToObj(h);
        auto vtbl = *reinterpret_cast<void***>(obj);
        return reinterpret_cast<bool(*)(void*)>(vtbl[0x10 / 8])(obj);
    }
    return false;
}
