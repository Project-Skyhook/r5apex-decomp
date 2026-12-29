// Straight-line and low-branch VGUI panel, tree, menu, scrollbar, and control helpers.

#include <stdint.h>
#include <string.h>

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
extern "C" IMemAllocG* CreateGlobalMemAllocG();
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

static __forceinline IMemAllocG* GetMemAllocG()
{
    IMemAllocG* a = g_pMemAllocG;
    if (!a)
    {
        a = CreateGlobalMemAllocG();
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
