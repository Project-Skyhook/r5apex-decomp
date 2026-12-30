// VGUI panel wrappers, tree selection, frame cursors, inline edit, and menu item helpers.

#include <stdint.h>
#include <string.h>
#include "tier0/platform.h"
#include "tier0/memalloc_init.h"
#include "tier0/sized_delete.h"

// Straight-line and low-branch VGUI panel, tree, menu, scrollbar, and control helpers.


struct IMemAllocG
{
    void** vtable;
    void* Alloc(size_t sz)
    {
        typedef void* (*Fn)(IMemAllocG*, size_t);
        return (*(Fn*)((uint8_t*)vtable + 0x08))(this, sz);
    }
    void* Realloc(void* p, size_t sz)
    {
        typedef void* (*Fn)(IMemAllocG*, void*, size_t);
        return (*(Fn*)((uint8_t*)vtable + 0x18))(this, p, sz);
    }
};

extern "C" IMemAllocG* g_pMemAllocG;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

static __forceinline IMemAllocG* GetMemAllocG()
{
    IMemAllocG* a = g_pMemAllocG;
    if (!a)
    {
        a = MemAlloc_CreateAs<IMemAllocG>();
        g_pMemAllocG = a;
    }
    return a;
}

struct IScaleG
{
    void** vtable;
    void Scale(int& x, int& y)
    {
        typedef void (*Fn)(IScaleG*, int&, int&);
        (*(Fn*)((uint8_t*)vtable + 0x548))(this, x, y);
    }
    bool IsScaled(int id)
    {
        typedef bool (*Fn)(IScaleG*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x580))(this, id);
    }
    void GetScaledSize(int id, int& w, int& h, void* extra)
    {
        typedef void (*Fn)(IScaleG*, int, int&, int&, void*);
        (*(Fn*)((uint8_t*)vtable + 0x588))(this, id, w, h, extra);
    }
    void* LookupPanel(void* vp, void* ctx)
    {
        typedef void* (*Fn)(IScaleG*, void*, void*);
        return (*(Fn*)((uint8_t*)vtable + 0x270))(this, vp, ctx);
    }
};

struct IVGuiPanelMgr
{
    void** vtable;
    void* GetPanel(int64_t handle)
    {
        typedef void* (*Fn)(IVGuiPanelMgr*, int64_t);
        return (*(Fn*)((uint8_t*)vtable + 0x98))(this, handle);
    }
};

struct ISurfaceG
{
    void** vtable;
    uint16_t FindChar(const char* s)
    {
        typedef uint16_t (*Fn)(ISurfaceG*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x500))(this, s);
    }
};

struct ICmdLine
{
    void** vtable;
    int CheckParm(const char* p)
    {
        typedef int (*Fn)(ICmdLine*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x58))(this, p);
    }
};

struct IInputG
{
    void** vtable;
    void SetCursorPos(int x, int y)
    {
        typedef void (*Fn)(IInputG*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x260))(this, x, y);
    }
    void GetCursorPos(int& x, int& y)
    {
        typedef void (*Fn)(IInputG*, int&, int&);
        (*(Fn*)((uint8_t*)vtable + 0xc0))(this, x, y);
    }
    void vfunc_2e0(int a)
    {
        typedef void (*Fn)(IInputG*, int);
        (*(Fn*)((uint8_t*)vtable + 0x2e0))(this, a);
    }
    void vfunc_320(int a)
    {
        typedef void (*Fn)(IInputG*, int);
        (*(Fn*)((uint8_t*)vtable + 0x320))(this, a);
    }
};

extern "C" IScaleG* g_pScaleG;
extern "C" IVGuiPanelMgr* g_pPanelMgrG;
extern "C" ISurfaceG* g_pSurfaceG;
extern "C" IInputG g_InputG;
extern "C" uint8_t g_PanelCtxTable[];
extern "C" uint8_t g_bToolsEnabled;
extern "C" ICmdLine g_CommandLine;
extern "C" uint8_t g_bCursorLocked;
extern "C" uint8_t g_PolyEntries[];

struct VPanelG
{
    void** vtable;
    uint8_t pad008[0x64];
    int16_t m_s6c;
    int16_t m_s6e;
    uint8_t pad070[0x14];
    uint8_t m_polyIdx; // +0x84
};

struct VPanelWrapperG
{
    void** vtable;
    void* GetClient(void* vp)
    {
        typedef void* (*Fn)(VPanelWrapperG*, void*);
        return (*(Fn*)((uint8_t*)vtable + 0x2b0))(this, vp);
    }
};

struct IClientG
{
    void** vtable;
    void PaintTraverse(bool a, bool b, bool c)
    {
        typedef void (*Fn)(IClientG*, bool, bool, bool);
        (*(Fn*)((uint8_t*)vtable + 0x20))(this, a, b, c);
    }
    void IsWithinTraverse(int x, int y, bool popups)
    {
        typedef void (*Fn)(IClientG*, int, int, bool);
        (*(Fn*)((uint8_t*)vtable + 0x38))(this, x, y, popups);
    }
    void OnSizeChanged(int w, int h)
    {
        typedef void (*Fn)(IClientG*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x58))(this, w, h);
    }
    void InternalFocusChanged(bool lost)
    {
        typedef void (*Fn)(IClientG*, bool);
        (*(Fn*)((uint8_t*)vtable + 0x68))(this, lost);
    }
    bool RequestInfo(void* data)
    {
        typedef bool (*Fn)(IClientG*, void*);
        return (*(Fn*)((uint8_t*)vtable + 0x70))(this, data);
    }
};

struct CVGuiCtxEntry
{
    int32_t m_ctx;
    int32_t m_pad;
};

struct CVGuiG
{
    uint8_t pad00[0x88];
    CVGuiCtxEntry* m_pContexts; // +0x88
    uint8_t pad90[0x2c];
    int32_t m_defaultCtx;       // +0xbc
};

struct CVGuiTreeNode
{
    uint8_t pad00[0x27c];
    int32_t m_itemIndex; // +0x27c
    uint8_t pad280[0x10];
    CVGuiTreeNode** m_children; // +0x290
    uint8_t pad298[0x10];
    int32_t m_parentIdx; // +0x2a8
};

struct CVGuiTreeSlot { CVGuiTreeNode* node; uint64_t pad; };

struct CVGuiTreeG
{
    uint8_t pad00[0x280];
    CVGuiTreeSlot* m_nodes;      // +0x280
    uint8_t pad288[0x68];
    CVGuiTreeNode** m_selected;  // +0x2f0
    uint8_t pad2f8[0x10];
    int32_t m_selectedCount;     // +0x308
};

struct BitmapG
{
    void** vtable;
    int32_t m_id;        // +0x08
    uint8_t pad0c;
    uint8_t m_valid;     // +0x0d
    uint8_t pad0e[0x26];
    uint8_t m_bounds[8]; // +0x34
};

struct RichTextTSG
{
    uint8_t pad00[0x28c];
    uint8_t m_b28c;            // +0x28c
    uint8_t pad28d[0x1b];
    int32_t m_i2a8;            // +0x2a8
    uint32_t pad2ac;
    int32_t* m_pLineBreaks;    // +0x2b0
    uint8_t pad2b8[0x10];
    int32_t m_nLineBreaks;     // +0x2c8
    uint8_t pad2cc[0xfc];
    uint8_t m_cs[0x28];        // +0x3c8
};

struct RichTextCommonG
{
    void** vtable;
    uint8_t pad008[0x2a0];
    int32_t m_textLen;         // +0x2a8
    uint32_t pad2ac;
    int32_t* m_pLineBreaks;    // +0x2b0
    int64_t m_lineBreakAlloc;  // +0x2b8
    uint64_t pad2c0;
    int32_t m_nLineBreaks;     // +0x2c8
    uint32_t pad2cc;
    uint8_t* m_pFormatStream;  // +0x2d0
    uint8_t pad2d8[0x10];
    int32_t m_nFormatStream;   // +0x2e8
    uint32_t pad2ec;
    uint8_t m_bRecalc;         // +0x2f0
    uint8_t pad2f1[3];
    int32_t m_i2f4;            // +0x2f4
};

extern "C" void UtlVecInt_Grow(void* vec);
extern "C" void FormatStream_Insert(void* vec, const void* elem);

struct PanelListPanelG
{
    uint8_t pad00[0x2d8];
    void* m_pScrollBar; // +0x2d8
    uint8_t pad2e0[0x21];
    uint8_t m_bEnabled; // +0x301
};

struct ScrollBarChildG
{
    void** vtable;
    uint8_t pad008[0x36f];
    uint8_t m_b377; // +0x377
};

struct ScrollBarG
{
    uint8_t pad00[0x280];
    ScrollBarChildG* m_pButtons[2]; // +0x280
};

struct SliderG
{
    void** vtable;
    uint8_t pad008[0x274];
    int32_t m_i27c; // +0x27c
};

struct SectionedListItemG
{
    uint8_t pad00[0x328];
    int32_t m_id; // +0x328
};

struct SectionedListHeaderG
{
    void** vtable;
    uint8_t pad008[0x318];
    int32_t m_val; // +0x320
};

struct SectionEntryG
{
    uint64_t pad00;
    SectionedListHeaderG* m_pHeader; // +0x08
    uint8_t pad10[0x28];
};

struct SectionedListPanelG
{
    uint8_t pad00[0x298];
    SectionEntryG* m_pSections; // +0x298
    uint8_t pad2a0[0x10];
    int32_t m_nSections;        // +0x2b0
    uint8_t pad2b4[0x74];
    SectionedListItemG** m_pItems; // +0x328
    uint8_t pad330[0x10];
    int32_t m_nItems;           // +0x340
};

struct MenuG
{
    void** vtable;
    uint8_t pad008[0x2e8];
    int32_t* m_pItems;  // +0x2f0
    uint8_t pad2f8[0x10];
    int32_t m_nItems;   // +0x308
};

struct MenuItemHolderG
{
    uint8_t pad00[0x478];
    uint8_t m_b478;
    uint8_t m_b479;
};

struct MenuItemsG
{
    uint8_t pad00[0x298];
    MenuItemHolderG** m_items; // +0x298
};

struct WStrBufG
{
    uint16_t* m_pData; // +0x00
    uint8_t pad08[0x10];
    int32_t m_nLen;    // +0x18
};

struct PanelLinkNodeG
{
    uint8_t pad00[0x28];
    struct PanelLinkParentG* m_parent; // +0x28
    uint8_t pad30[0x78];
    PanelLinkNodeG* m_prev;            // +0xa8
    PanelLinkNodeG* m_next;            // +0xb0
    uint8_t padb8[0x14];
    uint8_t m_bCC;                     // +0xcc
    uint8_t m_bCD;                     // +0xcd
};

struct PanelLinkParentG
{
    uint8_t pad00[0xb8];
    PanelLinkNodeG* m_headA; // +0xb8
    PanelLinkNodeG* m_headB; // +0xc0
    int32_t m_countA;        // +0xc8
};

struct HandleSlotG
{
    int64_t m_handle;
    uint8_t pad08[0x20];
};

extern "C" void HandleSlot_Set(HandleSlotG* slot, void* val);
extern "C" void* Obj4E39A0_Ctor(void* p, void* a, void* b, bool flag);
extern "C" void Panel_4D02A0_Reset(void* self, int a, int b, int c);

// @decomp va=0x14052b0a0 symbol=VPanel_GetPolyData status=cleaned name=vgui::VPanel::GetPolyData subsys=vgui_and_input
extern "C" void VPanel_GetPolyData(VPanelG* self, void** outEntry, int* outCount)
{
    *outEntry = g_PolyEntries + (uint64_t)self->m_polyIdx * 0xb0;
    *outCount = *(int32_t*)(g_PolyEntries + (uint64_t)self->m_polyIdx * 0xb0 + 0x30);
}

// @decomp va=0x140507e80 symbol=CVGuiTree_GetChildItemID status=cleaned name=CVGuiTree::GetChildItemID subsys=vgui_and_input
extern "C" int CVGuiTree_GetChildItemID(CVGuiTreeG* self, int parentIdx, int childIdx)
{
    return self->m_nodes[parentIdx].node->m_children[childIdx]->m_itemIndex;
}

// @decomp va=0x140507e50 symbol=CVGuiTree_GetParentItemID status=cleaned name=CVGuiTree::GetParentItemID subsys=vgui_and_input
extern "C" int CVGuiTree_GetParentItemID(CVGuiTreeG* self, int itemIdx)
{
    if (itemIdx == -1)
        return 0;
    return self->m_nodes[itemIdx].node->m_parentIdx;
}

// @decomp va=0x140509400 symbol=CVGuiTree_IsOnlySelected status=cleaned name=CVGuiTree::IsOnlySelected subsys=vgui_and_input
extern "C" bool CVGuiTree_IsOnlySelected(CVGuiTreeG* self, int itemId)
{
    if (self->m_selectedCount == 1)
        return self->m_selected[0]->m_itemIndex == itemId;
    return false;
}

// @decomp va=0x140509f30 symbol=CVGuiTree_GetFirstSelected status=cleaned name=CVGuiTree::GetFirstSelected subsys=vgui_and_input
extern "C" int CVGuiTree_GetFirstSelected(CVGuiTreeG* self)
{
    if (self->m_selectedCount <= 0)
        return -1;
    return self->m_selected[0]->m_itemIndex;
}

// @decomp va=0x140509f50 symbol=CVGuiTree_GetSelectedItem status=cleaned name=CVGuiTree::GetSelectedItem subsys=vgui_and_input
extern "C" int CVGuiTree_GetSelectedItem(CVGuiTreeG* self, int idx)
{
    if (idx < 0 || self->m_selectedCount <= idx)
        return -1;
    return self->m_selected[idx]->m_itemIndex;
}

// @decomp va=0x14052c910 symbol=VPanelWrapper_PaintTraverse status=cleaned name=VPanelWrapper::PaintTraverse subsys=vgui_and_input
extern "C" void VPanelWrapper_PaintTraverse(VPanelWrapperG* self, void* vp, bool forceRepaint, bool allowForce, bool b3)
{
    IClientG* client = (IClientG*)self->GetClient(vp);
    client->PaintTraverse(forceRepaint, allowForce, b3);
}

// @decomp va=0x14052c970 symbol=VPanelWrapper_IsWithinTraverse status=cleaned name=VPanelWrapper::IsWithinTraverse subsys=vgui_and_input
extern "C" void VPanelWrapper_IsWithinTraverse(VPanelWrapperG* self, void* vp, int x, int y, bool popups)
{
    IClientG* client = (IClientG*)self->GetClient(vp);
    client->IsWithinTraverse(x, y, popups);
}

// @decomp va=0x14052c9e0 symbol=VPanelWrapper_OnSizeChanged status=cleaned name=VPanelWrapper::OnSizeChanged subsys=vgui_and_input
extern "C" void VPanelWrapper_OnSizeChanged(VPanelWrapperG* self, void* vp, int w, int h)
{
    IClientG* client = (IClientG*)self->GetClient(vp);
    client->OnSizeChanged(w, h);
}

// @decomp va=0x14052ca20 symbol=VPanelWrapper_InternalFocusChanged status=cleaned name=VPanelWrapper::InternalFocusChanged subsys=vgui_and_input
extern "C" void VPanelWrapper_InternalFocusChanged(VPanelWrapperG* self, void* vp, bool lost)
{
    IClientG* client = (IClientG*)self->GetClient(vp);
    client->InternalFocusChanged(lost);
}

// @decomp va=0x14052ca50 symbol=VPanelWrapper_RequestInfo status=cleaned name=VPanelWrapper::RequestInfo subsys=vgui_and_input
extern "C" bool VPanelWrapper_RequestInfo(VPanelWrapperG* self, void* vp, void* data)
{
    if (!vp)
        return false;
    IClientG* client = (IClientG*)self->GetClient(vp);
    return client->RequestInfo(data);
}

// @decomp va=0x1404ecb60 symbol=Slider_vfunc_264 status=cleaned name=vgui::Slider::vfunc_264 subsys=vgui_and_input
extern "C" void Slider_vfunc_264(SliderG* self)
{
    typedef int (*FnGet)(SliderG*, int, int);
    int v = (*(FnGet*)((uint8_t*)self->vtable + 0x7c8))(self, self->m_i27c, 0);
    (*(void (**)(SliderG*, int, bool))((uint8_t*)self->vtable + 0x778))(self, v, true);
}

// @decomp va=0x140528100 symbol=CVGui_vfunc_28 status=cleaned name=CVGui::vfunc_28 subsys=vgui_and_input
extern "C" void CVGui_vfunc_28(CVGuiG* self, int ctxHandle)
{
    int* p = (ctxHandle == -1) ? &self->m_defaultCtx : &self->m_pContexts[(uint16_t)ctxHandle].m_ctx;
    g_InputG.vfunc_2e0(*p);
}

// @decomp va=0x1405281d0 symbol=CVGui_vfunc_32 status=cleaned name=CVGui::vfunc_32 subsys=vgui_and_input
extern "C" void CVGui_vfunc_32(CVGuiG* self, int ctxHandle)
{
    int* p = (ctxHandle == -1) ? &self->m_defaultCtx : &self->m_pContexts[(uint16_t)ctxHandle].m_ctx;
    g_InputG.vfunc_320(*p);
}

// @decomp va=0x1404eb570 symbol=SectionedListPanel_GetItemID status=cleaned name=vgui::SectionedListPanel::GetItemID subsys=vgui_and_input
extern "C" int SectionedListPanel_GetItemID(SectionedListPanelG* self, int itemIdx)
{
    if (itemIdx < 0 || itemIdx >= self->m_nItems)
        return -1;
    return self->m_pItems[itemIdx]->m_id;
}

// @decomp va=0x1405108a0 symbol=Menu_ActivateItemByPos status=cleaned name=vgui::Menu::ActivateItemByPos subsys=vgui_and_input
extern "C" void Menu_ActivateItemByPos(MenuG* self, int pos)
{
    if (pos >= 0 && pos < self->m_nItems)
    {
        int itemId = self->m_pItems[pos];
        (*(void (**)(MenuG*, int))((uint8_t*)self->vtable + 0x8b8))(self, itemId);
    }
}

// @decomp va=0x1404e3900 symbol=CreateObj4E39A0_True status=cleaned name=sub_1404e3900 subsys=vgui_and_input
extern "C" void* CreateObj4E39A0_True()
{
    void* p = GetMemAllocG()->Alloc(0x2c8);
    if (p)
        return Obj4E39A0_Ctor(p, nullptr, nullptr, true);
    return nullptr;
}

// @decomp va=0x1404e3950 symbol=CreateObj4E39A0_False status=cleaned name=sub_1404e3950 subsys=vgui_and_input
extern "C" void* CreateObj4E39A0_False()
{
    void* p = GetMemAllocG()->Alloc(0x2c8);
    if (p)
        return Obj4E39A0_Ctor(p, nullptr, nullptr, false);
    return nullptr;
}

// @decomp va=0x1404d3730 symbol=PanelSlot_Set180 status=cleaned name=sub_1404d3730 subsys=vgui_and_input
extern "C" void* PanelSlot_Set180(uint8_t* self, void* val)
{
    HandleSlotG* slot = (HandleSlotG*)(self + 0x180);
    void* prev;
    if (slot->m_handle != -1)
    {
        void* p = g_pPanelMgrG->GetPanel(slot->m_handle);
        prev = p ? g_pScaleG->LookupPanel(p, g_PanelCtxTable) : nullptr;
    }
    else
    {
        prev = nullptr;
    }
    HandleSlot_Set(slot, val);
    return prev;
}

// @decomp va=0x1404d37b0 symbol=PanelSlot_Set1A8 status=cleaned name=sub_1404d37b0 subsys=vgui_and_input
extern "C" void* PanelSlot_Set1A8(uint8_t* self, void* val)
{
    HandleSlotG* slot = (HandleSlotG*)(self + 0x1a8);
    void* prev;
    if (slot->m_handle != -1)
    {
        void* p = g_pPanelMgrG->GetPanel(slot->m_handle);
        prev = p ? g_pScaleG->LookupPanel(p, g_PanelCtxTable) : nullptr;
    }
    else
    {
        prev = nullptr;
    }
    HandleSlot_Set(slot, val);
    return prev;
}

// @decomp va=0x1404d3830 symbol=PanelSlot_Set1D0 status=cleaned name=sub_1404d3830 subsys=vgui_and_input
extern "C" void* PanelSlot_Set1D0(uint8_t* self, void* val)
{
    HandleSlotG* slot = (HandleSlotG*)(self + 0x1d0);
    void* prev;
    if (slot->m_handle != -1)
    {
        void* p = g_pPanelMgrG->GetPanel(slot->m_handle);
        prev = p ? g_pScaleG->LookupPanel(p, g_PanelCtxTable) : nullptr;
    }
    else
    {
        prev = nullptr;
    }
    HandleSlot_Set(slot, val);
    return prev;
}

// @decomp va=0x1404d38b0 symbol=PanelSlot_Set1F8 status=cleaned name=sub_1404d38b0 subsys=vgui_and_input
extern "C" void* PanelSlot_Set1F8(uint8_t* self, void* val)
{
    HandleSlotG* slot = (HandleSlotG*)(self + 0x1f8);
    void* prev;
    if (slot->m_handle != -1)
    {
        void* p = g_pPanelMgrG->GetPanel(slot->m_handle);
        prev = p ? g_pScaleG->LookupPanel(p, g_PanelCtxTable) : nullptr;
    }
    else
    {
        prev = nullptr;
    }
    HandleSlot_Set(slot, val);
    return prev;
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Low-branch and straight-line VGUI control helpers
// ---------------------------------------------------------------------------

namespace VguiStraightControlsImpl
{

struct ISurface
{
    virtual void vf000() = 0; virtual void vf008() = 0;
    virtual void SetPos(u64 vpanel, int x, int y) = 0;         // +0x10
    virtual void GetPos(u64 vpanel, int& x, int& y) = 0;       // +0x18
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0;
    virtual void SetSize(u64 vpanel, int wide, int tall) = 0;  // +0x58
    virtual void GetSize(u64 vpanel, int& wide, int& tall) = 0;// +0x60
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0;
    virtual void Vf0b0(u64 vpanel, void* a, void* b, void* c, void* d) = 0; // +0xb0
    virtual void vf0b8() = 0;
    virtual void Vf0c0(u64 vpanel, void* a, void* b, void* c, void* d) = 0; // +0xc0
};

struct PanelBase
{
    virtual u64 GetVPanel() = 0;                                                         // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void SetBgColorOrInit() = 0;                                                 // +0x028
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0; virtual void vf068() = 0;
    virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void SetCursor(int cursor) = 0;                                              // +0x220
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0;
    virtual void SetPaintBackgroundEnabled(bool state) = 0;                              // +0x268
    virtual void SetPaintBorderEnabled(bool state) = 0;                                  // +0x270
};

struct FrameChildPanel : PanelBase
{
    u8 pad_008[0x890];
    virtual bool IsMaximizable() = 0;                                                    // +0x898
};

struct GripFrameObj
{
    void** vtbl;
    u8     pad_008[0x2f8];
    PanelBase* m_p0; // +0x300
    PanelBase* m_p1; // +0x308
    PanelBase* m_p2; // +0x310
    PanelBase* m_p3; // +0x318
    PanelBase* m_p4; // +0x320
    PanelBase* m_p5; // +0x328
    PanelBase* m_p6; // +0x330
    PanelBase* m_p7; // +0x338

    bool IsSizeable()
    {
        return reinterpret_cast<bool(*)(GripFrameObj*)>(vtbl[0x898 / 8])(this);
    }
};

struct GridSnapObj
{
    u8  pad_000[0x10];
    int m_nGridX; // +0x10
    int m_nGridY; // +0x14
};

struct LabelObj : PanelBase
{
#pragma pack(push, 1)
    u8   pad_008[0x278];
    u32  m_280;           // +0x280
    u8   pad_284[0x02c];
    u64  m_2b0;           // +0x2b0
    u32  m_disFg1;        // +0x2b8
    u32  m_disFg2;        // +0x2bc
    u8   pad_2c0[0x008];
    u32  m_2c8;           // +0x2c8
    u8   pad_2cc[0x004];
    s64  m_2d0;           // +0x2d0
    u64  m_2d8;           // +0x2d8
    u64  m_2e0;           // +0x2e0
    u64  m_2e8;           // +0x2e8
    u64  m_2f0;           // +0x2f0
    u8   pad_2f8;         // +0x2f8
    u16  m_2f9;           // +0x2f9
    u32  m_2fb;           // +0x2fb
    u8   pad_2ff;         // +0x2ff
    u16  m_300;           // +0x300
    u8   pad_302[2];
    u32  m_304;           // +0x304
    u64  m_308;           // +0x308
    u64  m_310;           // +0x310
#pragma pack(pop)
};

struct ListPanelCol
{
    void* pTextImage; // +0x00
    u8    pad_08[0x70];
};
static_assert(sizeof(ListPanelCol) == 0x78, "ListPanelCol must be 0x78");

struct ListPanelColWrap
{
    ListPanelCol* m_pData; // +0x00
};

struct ListPanelObj
{
    u8            pad_000[0x288];
    ListPanelCol* m_pColumns;       // +0x288
    u8            pad_290[0x040];
    u8*           m_pColOrder;      // +0x2d0
    u8            pad_2d8[0x120];
    void***       m_ppItemPtrTable; // +0x3f8
};

struct TextImageSlot
{
    u8 pad_00[0x34];
    int m_nWidth; // +0x34
    u8 pad_38[0x18];
    u8 m_flags;   // +0x50
};

struct PanelInner30
{
    u8 pad_00[0x78];
    u8 m_b78;     // +0x78
};

struct FrameSysBtnParent
{
    void** vtbl;
    bool IsSmallCaption()
    {
        return reinterpret_cast<bool(*)(FrameSysBtnParent*)>(vtbl[0x910 / 8])(this);
    }
};

struct FrameSysBtnObj
{
    void**         vtbl;          // +0x000
    u8             pad_008[0x28]; // +0x008
    PanelInner30*  m_p30;         // +0x030
    u8             pad_038[0x248];// +0x038
    u32            m_280;         // +0x280
    u8             pad_284[0x04]; // +0x284
    TextImageSlot* m_pTextImage;  // +0x288
    u8             pad_290[0x20]; // +0x290
    int            m_nPadX;       // +0x2b0
    int            m_nPadY;       // +0x2b4
    u8             pad_2b8[0x1b0];// +0x2b8
    u64            m_468;         // +0x468
    u64            m_470;         // +0x470
    u64            m_478;         // +0x478
    u64            m_480;         // +0x480
    u64            m_488;         // +0x488
    u8             m_490;         // +0x490

    u64 GetVPanel() { return reinterpret_cast<u64(*)(FrameSysBtnObj*)>(vtbl[0])(this); }
    void CallVf28() { reinterpret_cast<void(*)(FrameSysBtnObj*)>(vtbl[0x28 / 8])(this); }
};

} // namespace VguiStraightControlsImpl

namespace VguiStraightControlsImpl {

extern "C"
{
    extern ISurface* g_pVGuiSurface_14D40B358;
    extern void* g_vtable_FrameSysBtn;
    void vsc_button_ctor(FrameSysBtnObj* self, FrameSysBtnParent* parent, const char* name, void* a4, void* a5, void* a6);
    void vsc_register_color_prop(LabelObj* self, u32* pField, const char* name);
}

// @decomp va=0x1404a4d60 symbol=Frame_UpdateGripCursors status=cleaned name=vgui::Frame::UpdateGripCursors subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_UpdateGripCursors(GripFrameObj* self)
{
    if (self->IsSizeable())
    {
        self->m_p0->SetCursor(11);
        self->m_p1->SetCursor(11);
        self->m_p2->SetCursor(10);
        self->m_p3->SetCursor(10);
        self->m_p4->SetCursor(8);
        self->m_p5->SetCursor(9);
        self->m_p6->SetCursor(9);
        self->m_p7->SetCursor(8);
        self->m_p7->SetPaintBorderEnabled(true);
        self->m_p7->SetPaintBackgroundEnabled(true);
    }
    else
    {
        self->m_p0->SetCursor(2);
        self->m_p1->SetCursor(2);
        self->m_p2->SetCursor(2);
        self->m_p3->SetCursor(2);
        self->m_p4->SetCursor(2);
        self->m_p5->SetCursor(2);
        self->m_p6->SetCursor(2);
        self->m_p7->SetCursor(2);
        self->m_p7->SetPaintBorderEnabled(false);
        self->m_p7->SetPaintBackgroundEnabled(false);
    }
}

// @decomp va=0x1404b0570 symbol=ListPanel_SetColumnText status=cleaned name=vgui::ListPanel::SetColumnText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_SetColumnText(ListPanelObj* self, int col, int row)
{
    void* pImg = self->m_pColumns[self->m_pColOrder[col]].pTextImage;
    void** vt = *reinterpret_cast<void***>(pImg);
    reinterpret_cast<void(*)(void*, int)>(vt[0x870 / 8])(pImg, -1);

    void* pImg2 = self->m_pColumns[self->m_pColOrder[col]].pTextImage;
    void** vt2 = *reinterpret_cast<void***>(pImg2);
    void* pItem = (*self->m_ppItemPtrTable)[row];
    reinterpret_cast<void(*)(void*, int, void*, int)>(vt2[0x828 / 8])(pImg2, 0, pItem, 0);
}

// @decomp va=0x1404c8b90 symbol=VGuiPanel_ForwardVf0c0 status=cleaned name=shared_vfunc_4c8b90 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_ForwardVf0c0(PanelBase* self, void* a, void* b, void* c, void* d)
{
    ISurface* s = g_pVGuiSurface_14D40B358;
    s->Vf0c0(self->GetVPanel(), a, b, c, d);
}

// @decomp va=0x1404c83c0 symbol=VGuiPanel_ForwardVf0b0 status=cleaned name=shared_vfunc_4c83c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_ForwardVf0b0(PanelBase* self, void* a, void* b, void* c, void* d)
{
    ISurface* s = g_pVGuiSurface_14D40B358;
    s->Vf0b0(self->GetVPanel(), a, b, c, d);
}
} // namespace VguiStraightControlsImpl

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// VGUI MenuItem, ListPanel, GuiMessageBox, BuildModeDialog, and Panel border helpers
// ---------------------------------------------------------------------------

namespace VguiControlsExtImpl
{

struct IKeyValuesSystem
{
    virtual void vf000() = 0;
    virtual void* AllocKeyValuesMemory(int size) = 0;   // +0x08
    virtual void FreeKeyValuesMemory(void* pMem) = 0;   // +0x10
};

struct IPanelVGui
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void GetSize(u64 vpanel, int& w, int& h) = 0;                                   // +0x60
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0;
    virtual void SetInset(u64 vpanel, int left, int top, int right, int bottom) = 0;        // +0xb8
};

struct ILocalize
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0;
    virtual const wchar_t* Find(const char* tokenName) = 0;                                 // +0x58
};

struct IBorder
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void GetInset(int& left, int& top, int& right, int& bottom) = 0;                // +0x28
    virtual void vf030() = 0;
    virtual const char* GetName() = 0;                                                      // +0x38
    virtual void vf040() = 0;
    virtual int GetBackgroundType() = 0;                                                    // +0x48
};

struct GenericVObj
{
    virtual u64 GetVPanel() = 0;                                                            // +0x00
    virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void* Vf018() = 0;                                                              // +0x18
    virtual void vf020() = 0;
    virtual void OnTextChanged() = 0;                                                       // +0x28
    virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void Vf040() = 0;                                                               // +0x40
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0;
    virtual const char* GetText() = 0;                                                      // +0xc8
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual GenericVObj* GetParent() = 0;                                                   // +0x170
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void SetEnabled(bool state) = 0;                                                // +0x1f0
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void InvalidateLayout(bool layoutNow, bool reload) = 0;                         // +0x240
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void SetPaintBackgroundType(int type) = 0;                                      // +0x280
};

struct BigVObj : GenericVObj
{
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void Repaint() = 0;                                                             // +0x458
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual int GetScrollVal() = 0;                                                         // +0x780
    virtual void vf788() = 0;
    virtual void PostActionSignal(void* msg, void* sender, void* extra) = 0;                // +0x790
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0;
    virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void SetColorOrFlags(u16 v) = 0;                                                // +0x800
    virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0;
    virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0;
    virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual u16 SetTextW(const wchar_t* text) = 0;                                          // +0x880
    virtual u16 SetTextA(const char* text) = 0;                                             // +0x888
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0;
    virtual void SetArmed(bool state) = 0;                                                  // +0x8c8
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void vf8f0() = 0; virtual void vf8f8() = 0; virtual void vf900() = 0; virtual void vf908() = 0;
    virtual void vf910() = 0; virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0;
    virtual void vf930() = 0; virtual void vf938() = 0; virtual void vf940() = 0; virtual void vf948() = 0;
    virtual void vf950() = 0; virtual void vf958() = 0; virtual void vf960() = 0; virtual void vf968() = 0;
    virtual void vf970() = 0; virtual void vf978() = 0; virtual void vf980() = 0; virtual void vf988() = 0;
    virtual void vf990() = 0;
    virtual void ApplyDialogData(void* data) = 0;                                           // +0x998
    virtual float GetItemsPerPage() = 0;                                                    // +0x9a0
    virtual void* CreateTempKV() = 0;                                                       // +0x9a8
};

struct MenuParent : BigVObj
{
    u8 pad_008[0x348];
    u8 m_flags350; // +0x350
};

struct LabelObj : BigVObj
{
    u8    pad_008[0x280];
    void* m_pTextImage; // +0x288
    u8    pad_290[0x069];
    u8    m_b2f9;       // +0x2f9
    u8    m_b2fa;       // +0x2fa
    u8    m_b2fb;       // +0x2fb
    u8    m_b2fc;       // +0x2fc
};

struct ListPanelCol
{
    LabelObj* pHeader; // +0x00
    u8        pad_08[0x70];
};
static_assert(sizeof(ListPanelCol) == 0x78, "ListPanelCol must be 0x78");

struct ListPanelObj : BigVObj
{
    u8            pad_008[0x280];
    ListPanelCol* m_pCols;          // +0x288
    u8            pad_290[0x040];
    u8*           m_pColMap;        // +0x2d0
    u8            pad_2d8[0x070];
    int           m_nItemCount;     // +0x348
    u8            pad_34c[0x02c];
    BigVObj*      m_pVBar;          // +0x378
    u8            pad_380[0x008];
    int           m_nHeaderHeight;  // +0x388
    int           m_nRowHeight;     // +0x38c
};

struct IColHeaderFn
{
    virtual void vf000() = 0;
    virtual void SetText(const char* text) = 0; // +0x08
    u8  pad_008[0x2c];
    int m_n34;  // +0x34
    u8  m_f38;  // +0x38
};

struct GuiMessageBoxObj : BigVObj
{
    u8        pad_008[0x3b0];
    LabelObj* m_pLabel; // +0x3b8
};

struct NavComboObj : BigVObj
{
    u8       pad_008[0x768];
    BigVObj* m_pMenu; // +0x770
};

struct BuildModeDialogObj : BigVObj
{
    u8           pad_008[0x3c0];
    GenericVObj* m_pNameEntry; // +0x3c8
    GenericVObj* m_pCtrlList;  // +0x3d0
    u8           pad_3d8[0x020];
    GenericVObj* m_pBtn3f8;    // +0x3f8
    u8           pad_400[0x038];
    void*        m_pKV438;     // +0x438
    void*        m_pKV440;     // +0x440
    char         m_szName[0xfe];// +0x448
    bool         m_b546;       // +0x546
};

struct PanelWithBorder : GenericVObj
{
    u8       pad_008[0x088];
    IBorder* m_pBorder; // +0x090
    u8       pad_098[0x0a0];
    u16      m_hSym138; // +0x138
};

} // namespace VguiControlsExtImpl

namespace VguiControlsExtImpl {

extern "C"
{
    extern IPanelVGui* g_pVGuiPanel;
    extern ILocalize* g_pLocalize;
    extern u8 g_KVSystem[];

    void vc_Menu_RemoveItem(GenericVObj* menu, BigVObj* item);
    void vc_Menu_Invalidate(GenericVObj* menu);
    void vc_SetTextVars(void* pTextImg, const char* text, const char** args, int count);
    IColHeaderFn* vc_GetColHeaderFn(LabelObj* header);
    void* vc_KV_InitMsg(void* mem, const char* name, const char* key, void* val);
    void vc_KV_DeleteThis(void* kv);
    void vc_strncpy(char* dst, const char* src, size_t maxLen);
    void vc_CopyBorderName(u16* pSym, const char* name);
}

static __forceinline void SetLabelText(LabelObj* pLabel, const char* text)
{
    vc_SetTextVars(pLabel->m_pTextImage, text, nullptr, 0);
    u16 res;
    if (text[0] == '#')
        res = pLabel->SetTextW(g_pLocalize->Find(text));
    else
        res = pLabel->SetTextA(text);
    pLabel->SetColorOrFlags(res);
    pLabel->m_b2fa = pLabel->m_b2f9;
    pLabel->m_b2fc = pLabel->m_b2fb;
    pLabel->InvalidateLayout(false, false);
    pLabel->OnTextChanged();
}

// @decomp va=0x1404bd200 symbol=MenuItem_ArmItem status=cleaned name=vgui::MenuItem::ArmItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuItem_ArmItem(BigVObj* self)
{
    vc_Menu_RemoveItem(self->GetParent(), self);
    self->SetArmed(true);
    MenuParent* parent = reinterpret_cast<MenuParent*>(self->GetParent());
    if (parent)
    {
        parent->m_flags350 |= 4;
        vc_Menu_Invalidate(parent);
        parent->Repaint();
    }
    self->OnTextChanged();
}

// @decomp va=0x1404b5480 symbol=ListPanel_GetItemsPerPage status=cleaned name=vgui::ListPanel::GetItemsPerPage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE float ListPanel_GetItemsPerPage(ListPanelObj* self)
{
    int h, w;
    IPanelVGui* p = g_pVGuiPanel;
    p->GetSize(self->GetVPanel(), w, h);
    return (float)(h - self->m_nHeaderHeight - 1) / (float)self->m_nRowHeight;
}

// @decomp va=0x1404c8c00 symbol=Panel_GetSizeNoBorder status=cleaned name=vgui::Panel::GetSizeNoBorder subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_GetSizeNoBorder(PanelWithBorder* self, int& w, int& h)
{
    IPanelVGui* p = g_pVGuiPanel;
    p->GetSize(self->GetVPanel(), w, h);
    if (self->m_pBorder)
    {
        int left, top, right, bottom;
        self->m_pBorder->GetInset(left, top, right, bottom);
        w -= left + right;
        h -= top + bottom;
    }
}
} // namespace VguiControlsExtImpl

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Small single-branch VGUI control helpers (InlineEdit, Combo, Dragger, MenuItem)
// ---------------------------------------------------------------------------

namespace VguiSmallControlsImpl
{

struct Color32
{
    u8 r, g, b, a;
    Color32() {}
    Color32(u8 r_, u8 g_, u8 b_, u8 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct IInput
{
    virtual void vf000() = 0; virtual void vf008() = 0;
    virtual void SetMouseCapture(u64 vpanel) = 0;           // +0x10
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void GetCursorPos(int& x, int& y) = 0;          // +0x40
};

struct ISystem
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual int GetTimeMillis() = 0;                        // +0x30
};

struct ChildDtor
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0;
    virtual void Destroy() = 0;                             // +0xe8
};

struct ParentEditTarget
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void OnMousePressed(int code) = 0;              // +0x370
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0;
    virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0;
    virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void OnKeyCodeTyped(int code) = 0;              // +0x408
};

struct PanelWithParent
{
    virtual u64 GetVPanel() = 0;                            // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0;
    virtual ParentEditTarget* GetParent() = 0;              // +0x170
};

struct ComboBoxObj
{
    void*      vtbl;        // +0x000
    u8         pad_008[0x768];
    ChildDtor* m_pChild770; // +0x770
    ChildDtor* m_pChild778; // +0x778
};

struct IConVar
{
    virtual void vf000() = 0;
    virtual void SetInt(int val) = 0;                       // +0x008
};

struct CvarToggleObj
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0;
    virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0; virtual void vf8b8() = 0;
    virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0; virtual void vf8d8() = 0;
    virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0;
    virtual bool IsSelected() = 0;                          // +0x8f8

    u8       pad_008[0x490];
    IConVar* m_pConVar;     // +0x498
    u8       pad_4a0[0x008];
    bool     m_bStartVal;   // +0x4a8
};

struct BuildModeDialogObj
{
    u8  pad_000[0x548];
    int m_nX; // +0x548
    int m_nY; // +0x54c
};

struct DraggerObj : PanelWithParent
{
    u8   pad_008[0x274];
    bool m_bDragging; // +0x27c
    u8   pad_27d[0x003];
    int  m_nStartX;   // +0x280
    bool m_bEnabled;  // +0x284
};

struct CaptionParent
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0;
    virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0; virtual void vf8b8() = 0;
    virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0; virtual void vf8d8() = 0;
    virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0; virtual void vf8f8() = 0;
    virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0; virtual void vf918() = 0;
    virtual void vf920() = 0; virtual void vf928() = 0; virtual void vf930() = 0; virtual void vf938() = 0;
    virtual void vf940() = 0;
    virtual void OnDoubleClick() = 0;                       // +0x948
};

struct CaptionTimer
{
    u8  pad_00[0x30];
    int m_nEndTime; // +0x30
    int m_nDelay;   // +0x34
    u8  m_flags;    // +0x38
};

struct CaptionGripObj
{
    u8             pad_000[0x40];
    CaptionTimer*  m_pTimer;   // +0x040
    u8             pad_048[0x230];
    CaptionParent* m_pParent;  // +0x278
    u8             pad_280[0x008];
    bool           m_b288;     // +0x288
};

struct MenuCheckImg
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void GetContentSize(int& w, int& h) = 0;        // +0x18
    virtual void vf020() = 0;
    virtual void SetColor(Color32 col) = 0;                 // +0x28
};

struct MenuItemObj
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0;
    virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0; virtual void vf8b8() = 0;
    virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0; virtual void vf8d8() = 0;
    virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0; virtual void vf8f8() = 0;
    virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0; virtual void vf918() = 0;
    virtual void vf920() = 0; virtual void vf928() = 0; virtual void vf930() = 0; virtual void vf938() = 0;
    virtual void vf940() = 0; virtual void vf948() = 0; virtual void vf950() = 0; virtual void vf958() = 0;
    virtual void vf960() = 0; virtual void vf968() = 0; virtual void vf970() = 0; virtual void vf978() = 0;
    virtual void vf980() = 0; virtual void vf988() = 0; virtual void vf990() = 0; virtual void vf998() = 0;
    virtual void vf9a0() = 0; virtual void vf9a8() = 0;
    virtual Color32 GetButtonFgColor() = 0;                 // +0x9b0

    u8            pad_008[0x478];
    MenuCheckImg* m_pCheckImg480; // +0x480
    u8            pad_488[0x010];
    MenuCheckImg* m_pCheckImg498; // +0x498
};

} // namespace VguiSmallControlsImpl

namespace VguiSmallControlsImpl {

extern "C"
{
    extern void* g_pComboBoxVtbl;
    extern u8 g_NullConVar[];
    extern IInput* g_pVGuiInput;
    extern ISystem* g_pVGuiSystem;

    void vsc_TextEntry_Dtor(ComboBoxObj* self);
    int vsc_stricmp(const char* a, const char* b);
    void vsc_BuildMode_ApplyProperty(BuildModeDialogObj* self, const char* prop, int x, int y);
    void vsc_Button_PaintBg(MenuItemObj* self);
    void vsc_Button_GetContentSize(MenuItemObj* self, int& wide, int& tall);
}

// @decomp va=0x1404aa770 symbol=CInlineEditPanel_OnKeyCodeTyped status=cleaned name=CInlineEditPanel::OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInlineEditPanel_OnKeyCodeTyped(PanelWithParent* self, int code)
{
    if (self->GetParent())
        self->GetParent()->OnKeyCodeTyped(code);
}

// @decomp va=0x1404aa810 symbol=CInlineEditPanel_OnMousePressed status=cleaned name=CInlineEditPanel::OnMousePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInlineEditPanel_OnMousePressed(PanelWithParent* self, int code)
{
    if (self->GetParent())
        self->GetParent()->OnMousePressed(code);
}

template <size_t ObjSize>
static __forceinline ComboBoxObj* ComboBox_ScalarDtor(ComboBoxObj* self, u32 flags)
{
    self->vtbl = &g_pComboBoxVtbl;
    self->m_pChild770->Destroy();
    self->m_pChild778->Destroy();
    vsc_TextEntry_Dtor(self);
    if (flags & 1)
        operator_delete_sized(self, ObjSize);
    return self;
}

// @decomp va=0x1404918f0 symbol=CBuildModeNavCombo_ScalarDtor status=cleaned name=CBuildModeNavCombo::ScalarDeletingDtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ComboBoxObj* CBuildModeNavCombo_ScalarDtor(ComboBoxObj* self, u32 flags)
{
    return ComboBox_ScalarDtor<0x7a0>(self, flags);
}

// @decomp va=0x14049b840 symbol=ComboBox_ScalarDtor status=cleaned name=vgui::ComboBox::ScalarDeletingDtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ComboBoxObj* ComboBox_ScalarDtor(ComboBoxObj* self, u32 flags)
{
    return ComboBox_ScalarDtor<0x790>(self, flags);
}

// @decomp va=0x1404bceb0 symbol=MenuItem_PaintBackground status=cleaned name=vgui::MenuItem::PaintBackground subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuItem_PaintBackground(MenuItemObj* self)
{
    vsc_Button_PaintBg(self);
    if (self->m_pCheckImg480)
        self->m_pCheckImg480->SetColor(self->GetButtonFgColor());
}

// @decomp va=0x1404bdaf0 symbol=MenuItem_GetContentSize status=cleaned name=vgui::MenuItem::GetContentSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuItem_GetContentSize(MenuItemObj* self, int& wide, int& tall)
{
    vsc_Button_GetContentSize(self, wide, tall);
    if (self->m_pCheckImg498)
    {
        int w, h;
        self->m_pCheckImg498->GetContentSize(w, h);
        wide += w + 5;
        tall = (tall > h) ? tall : h;
    }
}
} // namespace VguiSmallControlsImpl