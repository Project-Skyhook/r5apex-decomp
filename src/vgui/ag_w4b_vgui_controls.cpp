// @decomp-ltcg
// VGUI controls and container helpers: ListPanel, SectionedListPanel,
// PanelListPanel, Dragger, Button, TreeNode, CVGuiTree, Menu, and property init.

#include <stdint.h>
#include "tier0/platform.h"

namespace AgW4bVguiControls {

// ---------------------------------------------------------------------------
// Shared templates and allocator / KeyValues helpers
// ---------------------------------------------------------------------------
template <typename T>
struct UtlLLSlot {
    T* m_Element;   // +0x00
    s32 m_Previous; // +0x08
    s32 m_Next;     // +0x0C
};

template <typename T>
struct UtlLL {
    UtlLLSlot<T>* m_pMemory; // +0x00
    s32 m_nAllocationCount;  // +0x08
    u8 pad0c[0x20];
    s32 m_MaxElement;        // +0x2C

    bool IsInMemory(s32 elem) const {
        return (m_pMemory[elem].m_Previous != elem) || (m_pMemory[elem].m_Next == elem);
    }
    bool IsValidIndex(s32 elem) const {
        return ((u32)elem < (u32)m_nAllocationCount) && (elem <= m_MaxElement) && IsInMemory(elem);
    }
    T* Element(s32 elem) const {
        return m_pMemory[elem].m_Element;
    }
};

template <typename T>
struct UtlVec {
    T* m_pMemory;            // +0x00
    u8 pad08[0x10];
    s32 m_Size;              // +0x18

    s32 Find(const T& src) const {
        for (s32 i = 0; i < m_Size; ++i) {
            if (m_pMemory[i] == src)
                return i;
        }
        return -1;
    }
};

struct IMemAlloc {
    void** vtable;
    void* Alloc(s32 n) {
        typedef void* (*Fn)(IMemAlloc*, s32);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x08))(this, n);
    }
};

struct IKeyValuesSym {
    void** vtable;
    const char* GetStringForSymbol(s32 sym) {
        typedef const char* (*Fn)(IKeyValuesSym*, s32);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x20))(this, sym);
    }
};

extern IMemAlloc g_KeyValuesMemAlloc;
extern IKeyValuesSym g_KVSystem;
extern void* g_pScheme;
extern void* g_pMatSys;

extern "C" {
s32 V_stricmp(const char* a, const char* b);
void* KeyValues_CtorTwo(void* kv, const char* name, const char* k1, s32 v1, const char* k2, s32 v2);
void Panel_PostMessage(void* self, void* kv);
void TreeItem_Helper4f0090(void* sub, void* arg);
void TreeItem_Helper4f00c0(void* sub, void* arg);
void TreeItem_Helper4f00f0(void* sub, void* arg);
void MenuItem_Update4ab7f0(void* item, const void* text, s32 a3);
void MenuItem_SetCmd4bd910(void* item, const char* cmd);
void Combo_Base4fc680(void* self, s32 a);
}

// ---------------------------------------------------------------------------
// ListPanel
// ---------------------------------------------------------------------------
struct KVKey {
    u8 pad_00[0x03];
    u8 symLow;   // +0x03
    u8 pad_04[0x26];
    u16 symHigh; // +0x2A
};

struct ListDataItem {
    KVKey* kv;   // +0x00
    void* ud;    // +0x08
};

struct ListPanelFind {
    u8 pad_00[0x2F8];
    UtlLL<ListDataItem> m_Items; // +0x2F8
};

struct ListPanelFindRaw {
    u8 pad_00[0x2F8];
    UtlLLSlot<ListDataItem>* m_data; // +0x2F8
    u8 pad_300[0x10];
    s32 m_dataHead;                  // +0x310
};

// ---------------------------------------------------------------------------
// SectionedListPanel / PanelListPanel / Dragger
// ---------------------------------------------------------------------------
struct SecHeader {
    void** vtbl;
    u8 pad08[0x318];
    s32 color;
    void SetColor(s32 c) {
        typedef void (*Fn)(SecHeader*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtbl) + 0x218))(this, c);
    }
};

struct SecEntry {
    u8 pad[0x08];
    SecHeader* hdr;
    u8 pad10[0x28];
};

struct SectionedListPanel {
    u8 pad[0x298];
    SecEntry* sections;
    u8 pad2a0[0x10];
    s32 count;
};

struct PanelListPanel {
    u8 pad[0x2D8];
    void* sb;
    u8 pad2[0x21];
    u8 en;
};

struct Dragger {
    void** vtbl;
    u8 pad[0x27C];
    u8 en;
};

// ---------------------------------------------------------------------------
// Property initialization
// ---------------------------------------------------------------------------
struct PropDescScheme {
    u8 pad_00[0x18];
    const char* name;          // +0x18
    u8 pad_20[0x08];
    s32* (*GetPtr)(void* obj); // +0x28
};

// ---------------------------------------------------------------------------
// Button bitfield flags
// ---------------------------------------------------------------------------
struct BtnFlags {
    u16 b0 : 1; // 0x001 armed
    u16 b1 : 1; // 0x002 depressed
    u16 b2 : 1; // 0x004 forceDepressed
    u16 b3 : 1; // 0x008 drawAsBox
    u16 b4 : 1; // 0x010
    u16 b5 : 1; // 0x020 spacePressed
    u16 b6 : 1; // 0x040 defaultButton
    u16 b7 : 1; // 0x080 mouseDown
    u16 b8 : 1; // 0x100 paintBorder
    u16 b9 : 1; // 0x200 blink
    u16 rest : 6;
};

struct BtnObj {
    void** vtbl;
    u8 pad08[0x318];
    BtnFlags m_Flags; // +0x320
};

// ---------------------------------------------------------------------------
// TreeNode / CVGuiTree
// ---------------------------------------------------------------------------
struct TreeNodeHeight {
    void** vtable;
    u8 pad_08[0x274];
    s32 m_nIdx;                  // +0x27C
    u8 pad_280[0x10];
    TreeNodeHeight** m_Children; // +0x290
    u8 pad_298[0x10];
    s32 m_nChildCount;           // +0x2A8
    u8 pad_2AC[0x34];
    void* m_pTree;               // +0x2E0
};

struct TreeItemNode {
    u8 pad00[0xE0];
    s32 m_nFgColor;   // +0xE0
    s32 m_nBgColor;   // +0xE4
    u8 padE8[0x1D8];
    u8* m_pSub;       // +0x2C0
};

struct TreeViewNode {
    void** vtbl;
    u8 pad08[0x274];
    s32 m_nItemID;             // +0x27C
    s32 m_nParentID;           // +0x280
    u8 pad284[0x0C];
    TreeViewNode** m_Children; // +0x290
    u8 pad298[0x10];
    s32 m_nChildCount;         // +0x2A8
    u8 pad2ac[0x34];
    struct VGuiTreeFull* m_pTree; // +0x2E0
};

struct VGuiTreeItems {
    u8 pad00[0x280];
    UtlLL<TreeItemNode> m_Items; // +0x280
};

struct VGuiTreeFull {
    void** vtbl;
    u8 pad08[0x278];
    UtlLL<TreeViewNode> m_Items;      // +0x280
    u8 pad2b0[0x40];
    UtlVec<TreeViewNode*> m_Selected; // +0x2F0
};

// ---------------------------------------------------------------------------
// Menu / BuildModeNavCombo
// ---------------------------------------------------------------------------
struct MenuItem {
    void** vtbl;
    u8 pad08[0x468];
    void* m_pSubMenu;  // +0x470
    u8 pad478[0x28];
    void* m_pUserData; // +0x4A0
};

struct MenuObj {
    void** vtbl;
    u8 pad08[0x290];
    UtlLL<MenuItem> m_Items; // +0x298
    u8 pad2c8[0x88];
    u8 m_nFlags;             // +0x350
    u8 pad351[0x1F];
    s32 m_nActiveItem;       // +0x370
};

struct BuildNavCombo {
    void** vtbl;
    u8 pad08[0x768];
    MenuObj* m_pMenu; // +0x770
};

// ---------------------------------------------------------------------------
// Material reference helper and generic u16 linked list
// ---------------------------------------------------------------------------
struct TextureWrapper {
    u8 pad[0x50];
    const char* name;
};

struct MatRef {
    void* p;
    explicit MatRef(void* q) : p(q) {}
    ~MatRef() {
        typedef void (*FnRelease)(void*);
        (*(FnRelease*)((u8*)(*(void***)p) + 0x08))(p);
    }
};

struct LLNode50 {
    u8 pad00[0x48];
    u16 prev; // +0x48
    u16 next; // +0x4A
    u8 pad4c[0x04];
}; // size 0x50

struct UtlLL50 {
    LLNode50* m_pMemory; // +0x00
    u16 m_nAlloc;        // +0x08
    u8 pad0a[0x0E];
    u16 m_Head;          // +0x18
    u16 m_Tail;          // +0x1A
    u8 pad1c[0x02];
    u16 m_NumElements;   // +0x1E
    u8 pad20[0x02];
    u16 m_LastAlloc;     // +0x22
};

extern "C" {

// @decomp va=0x1404b0ec0 symbol=AgW4b_ListPanel_FindItemByKey status=cleaned name=vgui::ListPanel::FindItemByKey subsys=vgui_and_input
s32 AgW4b_ListPanel_FindItemByKey(ListPanelFindRaw* self, const char* name) {
    for (s32 i = self->m_dataHead; i != -1; i = self->m_data[i].m_Next) {
        KVKey* kv = self->m_data[i].m_Element->kv;
        const char* s;
        if (kv) {
            s32 sym = (static_cast<s32>(kv->symHigh) << 8) | kv->symLow;
            s = g_KVSystem.GetStringForSymbol(sym);
        } else {
            s = "";
        }
        if (V_stricmp(s, name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x1404c70d0 symbol=AgW4b_ControllerConnectionChanged status=cleaned name=vgui::Panel::ControllerConnectionChanged subsys=vgui_and_input
void AgW4b_ControllerConnectionChanged(void* self, u8 connected, s32 controllerId) {
    void* mem = g_KeyValuesMemAlloc.Alloc(0x50);
    void* kv = mem ? KeyValues_CtorTwo(mem, "ControllerConnectionChanged", "connected", (s32)connected, "controllerId", controllerId) : nullptr;
    Panel_PostMessage(self, kv);
}

// @decomp va=0x1404cf1e0 symbol=AgW4b_TextureIdProperty_InitFromDefault status=cleaned name=CTextureIdProperty::InitFromDefault subsys=vgui_and_input
void AgW4b_TextureIdProperty_InitFromDefault(void* self, void* obj, PropDescScheme* desc) {
    (void)self;
    typedef s32 (*FnFind)(void*, const char*);
    typedef s32 (*FnCreate)(void*, const char*);
    typedef void (*FnSet)(void*, s32, const char*, s32, bool);
    s32* pOut = desc->GetPtr(obj);
    const char* name = desc->name;
    s32 id = -1;
    if (name && name[0]) {
        id = ((FnFind)(*(void***)g_pScheme)[0x130 / 8])(g_pScheme, name);
        if (id == -1)
            id = ((FnCreate)(*(void***)g_pScheme)[0x1A0 / 8])(g_pScheme, nullptr);
        ((FnSet)(*(void***)g_pScheme)[0x140 / 8])(g_pScheme, id, name, 0, false);
    }
    *pOut = id;
}

// @decomp va=0x140505dc0 symbol=AgW4b_TreeNode_CalcHeight status=cleaned name=vgui::TreeNode::CalcHeight subsys=vgui_and_input
s32 AgW4b_TreeNode_CalcHeight(TreeNodeHeight* self) {
    typedef s32 (*FnGet)(void*, s32);
    typedef bool (*FnIsVis)(void*);
    s32 total = ((FnGet)(*(void***)self->m_pTree)[0x8D8 / 8])(self->m_pTree, self->m_nIdx);
    for (s32 i = 0; i != self->m_nChildCount; ++i) {
        if (((FnIsVis)self->m_Children[i]->vtable[0x138 / 8])(self->m_Children[i])) {
            TreeNodeHeight* c = self->m_Children[i];
            total += AgW4b_TreeNode_CalcHeight(c);
        }
    }
    return total;
}

// @decomp va=0x1404ea340 symbol=AgW4b_SectionedListPanel_SetSectionFgColor status=cleaned name=vgui::SectionedListPanel::SetSectionFgColor subsys=vgui_and_input
void AgW4b_SectionedListPanel_SetSectionFgColor(SectionedListPanel* self, s32 id, s32 color) {
    if (id >= 0 && id < self->count) {
        SecHeader* h = self->sections[id].hdr;
        volatile s32* pc = &h->color;
        *pc = color;
        h->SetColor(color);
    }
}

// @decomp va=0x1404d7410 symbol=AgW4b_PanelListPanel_OnMouseWheeled status=cleaned name=vgui::PanelListPanel::OnMouseWheeled subsys=vgui_and_input
void AgW4b_PanelListPanel_OnMouseWheeled(PanelListPanel* self, s32 delta) {
    if (self->en) {
        typedef s32 (*FnG)(void*);
        typedef void (*FnS)(void*, s32);
        s32 v = (*(FnG*)((u8*)(*(void***)self->sb) + 0x780))(self->sb);
        v -= delta * 24;
        (*(FnS*)((u8*)(*(void***)self->sb) + 0x778))(self->sb, v);
    }
}

// @decomp va=0x1404ae9e0 symbol=AgW4b_Dragger_SetEnabled status=cleaned name=vgui::Dragger::SetEnabled subsys=vgui_and_input
void AgW4b_Dragger_SetEnabled(Dragger* self, bool bEn) {
    self->en = bEn;
    typedef bool (*FnV)(Dragger*);
    typedef void (*FnC)(Dragger*, s32);
    if ((*(FnV*)((u8*)self->vtbl + 0x138))(self)) {
        if (bEn)
            (*(FnC*)((u8*)self->vtbl + 0x220))(self, 10);
        else
            (*(FnC*)((u8*)self->vtbl + 0x220))(self, 2);
    }
}

// @decomp va=0x1404b0e20 symbol=AgW4b_ListPanel_SetItemUserData status=cleaned name=vgui::ListPanel::SetItemUserData subsys=vgui_and_input
void AgW4b_ListPanel_SetItemUserData(ListPanelFind* self, s32 itemID, void* userData) {
    if (self->m_Items.IsValidIndex(itemID))
        self->m_Items.m_pMemory[itemID].m_Element->ud = userData;
}

// @decomp va=0x140497ae0 symbol=AgW4b_Button_SetShouldPaintAsBox status=cleaned name=vgui::Button::SetShouldPaintAsBox subsys=vgui_and_input
void AgW4b_Button_SetShouldPaintAsBox(BtnObj* self, bool val) {
    if (val != (bool)self->m_Flags.b3) {
        u16* pf = reinterpret_cast<u16*>(&self->m_Flags);
        *pf = val ? (*pf | 8) : (*pf & ~8);
        (*(void(**)(BtnObj*, s32, s32))((u8*)self->vtbl + 0x240))(self, 0, 0);
    }
}

// @decomp va=0x14053f620 symbol=AgW4b_TextureWrapper_LoadMaterial status=cleaned name=CTextureWrapper::LoadMaterial subsys=vgui_and_input
void AgW4b_TextureWrapper_LoadMaterial(TextureWrapper* self, const char* name) {
    const char* n = name ? name : self->name;
    typedef void* (*FnFind)(void*);
    typedef void (*FnLoad)(void*, const char*, s32);
    MatRef ref((*(FnFind*)((u8*)(*(void***)g_pMatSys) + 0x3F0))(g_pMatSys));
    (*(FnLoad*)((u8*)(*(void***)ref.p) + 0x98))(ref.p, n, 0);
}

// @decomp va=0x14050a000 symbol=AgW4b_VGuiTree_SetItemFlag status=cleaned name=CVGuiTree::SetItemFlag subsys=vgui_and_input
void AgW4b_VGuiTree_SetItemFlag(VGuiTreeItems* self, s32 itemID, bool val) {
    if (self->m_Items.IsValidIndex(itemID))
        self->m_Items.Element(itemID)->m_pSub[0x790] = val;
}

// @decomp va=0x140508640 symbol=AgW4b_VGuiTree_SetItemStateC status=cleaned name=CVGuiTree::SetItemStateC subsys=vgui_and_input
void AgW4b_VGuiTree_SetItemStateC(VGuiTreeItems* self, s32 itemID, void* arg) {
    if (self->m_Items.IsValidIndex(itemID)) {
        void* sub = self->m_Items.Element(itemID)->m_pSub;
        if (sub)
            TreeItem_Helper4f00f0(sub, arg);
    }
}

// @decomp va=0x1405085a0 symbol=AgW4b_VGuiTree_SetItemStateA status=cleaned name=CVGuiTree::SetItemStateA subsys=vgui_and_input
void AgW4b_VGuiTree_SetItemStateA(VGuiTreeItems* self, s32 itemID, void* arg) {
    if (self->m_Items.IsValidIndex(itemID)) {
        void* sub = self->m_Items.Element(itemID)->m_pSub;
        if (sub)
            TreeItem_Helper4f0090(sub, arg);
    }
}

// @decomp va=0x1405085f0 symbol=AgW4b_VGuiTree_SetItemStateB status=cleaned name=CVGuiTree::SetItemStateB subsys=vgui_and_input
void AgW4b_VGuiTree_SetItemStateB(VGuiTreeItems* self, s32 itemID, void* arg) {
    if (self->m_Items.IsValidIndex(itemID)) {
        void* sub = self->m_Items.Element(itemID)->m_pSub;
        if (sub)
            TreeItem_Helper4f00c0(sub, arg);
    }
}

// @decomp va=0x140508690 symbol=AgW4b_VGuiTree_SetItemFgColor status=cleaned name=CVGuiTree::SetItemFgColor subsys=vgui_and_input
void AgW4b_VGuiTree_SetItemFgColor(VGuiTreeItems* self, s32 itemID, const s32* pColor) {
    if (self->m_Items.IsValidIndex(itemID)) {
        TreeItemNode* node = self->m_Items.Element(itemID);
        volatile s32* pc = &node->m_nFgColor;
        s32 c = *pColor;
        *pc = c;
        void* sub = node->m_pSub;
        if (sub) {
            typedef void (*Fn)(void*, s32);
            (*(Fn*)((u8*)(*(void***)sub) + 0x218))(sub, c);
        }
    }
}

// @decomp va=0x1405086f0 symbol=AgW4b_VGuiTree_SetItemBgColor status=cleaned name=CVGuiTree::SetItemBgColor subsys=vgui_and_input
void AgW4b_VGuiTree_SetItemBgColor(VGuiTreeItems* self, s32 itemID, const s32* pColor) {
    if (self->m_Items.IsValidIndex(itemID)) {
        TreeItemNode* node = self->m_Items.Element(itemID);
        volatile s32* pc = &node->m_nBgColor;
        s32 c = *pColor;
        *pc = c;
        void* sub = node->m_pSub;
        if (sub) {
            typedef void (*Fn)(void*, s32);
            (*(Fn*)((u8*)(*(void***)sub) + 0x210))(sub, c);
        }
    }
}

// @decomp va=0x140509f80 symbol=AgW4b_VGuiTree_IsItemSelected status=cleaned name=CVGuiTree::IsItemSelected subsys=vgui_and_input
bool AgW4b_VGuiTree_IsItemSelected(VGuiTreeFull* self, s32 itemID) {
    if (!self->m_Items.IsValidIndex(itemID))
        return false;
    TreeViewNode* node = self->m_Items.Element(itemID);
    return self->m_Selected.Find(node) != -1;
}

// @decomp va=0x140510820 symbol=AgW4b_Menu_ActivateItem status=cleaned name=vgui::Menu::ActivateItem subsys=vgui_and_input
void AgW4b_Menu_ActivateItem(MenuObj* self, s32 itemID) {
    if (self->m_Items.IsValidIndex(itemID)) {
        MenuItem* item = self->m_Items.Element(itemID);
        if (item) {
            typedef bool (*FnIsEn)(MenuItem*);
            typedef void (*FnAct)(MenuItem*);
            if ((*(FnIsEn*)((u8*)item->vtbl + 0x1F8))(item)) {
                (*(FnAct*)((u8*)item->vtbl + 0x960))(item);
                self->m_nActiveItem = itemID;
            }
        }
    }
}

// @decomp va=0x14050da70 symbol=AgW4b_Menu_UpdateMenuItem status=cleaned name=vgui::Menu::UpdateMenuItem subsys=vgui_and_input
void AgW4b_Menu_UpdateMenuItem(MenuObj* self, s32 itemID, const void* itemText, void* userData, const char* command) {
    if (self->m_Items.IsValidIndex(itemID)) {
        MenuItem* item = self->m_Items.Element(itemID);
        if (item) {
            MenuItem_Update4ab7f0(item, itemText, 0);
            (*(void(**)(MenuItem*, void*))((u8*)item->vtbl + 0x9D8))(item, userData);
            if (command)
                MenuItem_SetCmd4bd910(item, command);
        }
    }
    self->m_nFlags |= 4;
}

// @decomp va=0x14050a240 symbol=AgW4b_VGuiTree_RemoveChildren status=cleaned name=CVGuiTree::RemoveChildren subsys=vgui_and_input
void AgW4b_VGuiTree_RemoveChildren(VGuiTreeFull* self, s32 itemID) {
    if (self->m_Items.IsValidIndex(itemID)) {
        TreeViewNode* node = self->m_Items.Element(itemID);
        for (s32 i = node->m_nChildCount - 1; i >= 0; --i) {
            TreeViewNode* child = node->m_Children[i];
            VGuiTreeFull* tree = node->m_pTree;
            (*(void(**)(VGuiTreeFull*, s32, bool, bool))((u8*)tree->vtbl + 0x7A8))(tree, child->m_nItemID, false, true);
        }
        node->m_nChildCount = 0;
    }
}

// @decomp va=0x14049c8c0 symbol=AgW4b_BuildModeNavCombo_ActivateItem status=cleaned name=CBuildModeNavCombo::ActivateItem subsys=vgui_and_input
void AgW4b_BuildModeNavCombo_ActivateItem(BuildNavCombo* self, s32 idx) {
    if (idx < 0)
        return;
    typedef s32 (*FnCount)(MenuObj*);
    typedef s32 (*FnGetId)(MenuObj*, s32);
    if (idx >= (*(FnCount*)((u8*)self->m_pMenu->vtbl + 0x8D0))(self->m_pMenu))
        return;
    s32 itemID = (*(FnGetId*)((u8*)self->m_pMenu->vtbl + 0x8D8))(self->m_pMenu, idx);
    MenuObj* m = self->m_pMenu;
    MenuItem* item = m->m_Items.IsValidIndex(itemID) ? m->m_Items.Element(itemID) : nullptr;
    wchar_t buf[256];
    (*(void(**)(MenuItem*, wchar_t*, s32))((u8*)item->vtbl + 0x778))(item, buf, 0xFE);
    (*(void(**)(BuildNavCombo*, wchar_t*))((u8*)self->vtbl + 0xA08))(self, buf);
    Combo_Base4fc680(self, 0);
}

// @decomp va=0x140497c50 symbol=AgW4b_Button_ForceDepressed status=cleaned name=vgui::Button::ForceDepressed subsys=vgui_and_input
void AgW4b_Button_ForceDepressed(BtnObj* self, bool val) {
    if ((bool)self->m_Flags.b2 == val)
        return;
    u16* pf = reinterpret_cast<u16*>(&self->m_Flags);
    *pf = val ? (*pf | 4) : (*pf & ~4);
    (*(void(**)(BtnObj*))((u8*)self->vtbl + 0x8E8))(self);
    (*(void(**)(BtnObj*, s32, s32))((u8*)self->vtbl + 0x240))(self, 0, 0);
}

// @decomp va=0x140497be0 symbol=AgW4b_Button_SetBlink status=cleaned name=vgui::Button::SetBlink subsys=vgui_and_input
void AgW4b_Button_SetBlink(BtnObj* self, bool val) {
    if ((bool)self->m_Flags.b9 == val)
        return;
    u16* pf = reinterpret_cast<u16*>(&self->m_Flags);
    *pf = val ? (*pf | 0x200) : (*pf & ~0x200);
    (*(void(**)(BtnObj*))((u8*)self->vtbl + 0x8E8))(self);
    (*(void(**)(BtnObj*, s32, s32))((u8*)self->vtbl + 0x240))(self, 0, 0);
}

// @decomp va=0x140498450 symbol=AgW4b_Button_UpdateEnabledState status=cleaned name=vgui::Button::UpdateEnabledState subsys=vgui_and_input
void AgW4b_Button_UpdateEnabledState(BtnObj* self) {
    (*(void(**)(BtnObj*, s32, s32))((u8*)self->vtbl + 0x240))(self, 0, 0);
    (*(void(**)(BtnObj*))((u8*)self->vtbl + 0x28))(self);
    if (!(*(bool(**)(BtnObj*))((u8*)self->vtbl + 0x920))(self))
        (*(void(**)(BtnObj*))((u8*)self->vtbl + 0x908))(self);
    if ((*(bool(**)(BtnObj*))((u8*)self->vtbl + 0x1F8))(self)) {
        (*(void(**)(BtnObj*, s32, bool))((u8*)self->vtbl + 0x9A8))(self, 1, false);
        (*(void(**)(BtnObj*, s32, bool))((u8*)self->vtbl + 0x9A8))(self, 3, true);
        (*(void(**)(BtnObj*, s32, bool))((u8*)self->vtbl + 0x9A8))(self, 2, false);
    } else {
        (*(void(**)(BtnObj*, s32, bool))((u8*)self->vtbl + 0x9A8))(self, 1, false);
        (*(void(**)(BtnObj*, s32, bool))((u8*)self->vtbl + 0x9A8))(self, 3, false);
        (*(void(**)(BtnObj*, s32, bool))((u8*)self->vtbl + 0x9A8))(self, 2, true);
    }
}

// @decomp va=0x140497b30 symbol=AgW4b_Button_SetDepressed status=cleaned name=vgui::Button::SetDepressed subsys=vgui_and_input
void AgW4b_Button_SetDepressed(BtnObj* self, bool val) {
    if ((bool)self->m_Flags.b7 != val) {
        u16* pf = reinterpret_cast<u16*>(&self->m_Flags);
        *pf = val ? (*pf | 0x80) : (*pf & ~0x80);
        (*(void(**)(BtnObj*))((u8*)self->vtbl + 0x8E8))(self);
        (*(void(**)(BtnObj*, s32, s32))((u8*)self->vtbl + 0x240))(self, 0, 0);
        (*(void(**)(BtnObj*, s32, bool))((u8*)self->vtbl + 0x9A8))(self, 4, val);
    }
    if (val && (*(bool(**)(BtnObj*))((u8*)self->vtbl + 0x920))(self))
        (*(void(**)(BtnObj*))((u8*)self->vtbl + 0x908))(self);
}

// @decomp va=0x14053a5c0 symbol=AgW4b_UtlLinkedList50_Unlink status=cleaned name=CUtlLinkedList_Unlink_50 subsys=vgui_and_input
void AgW4b_UtlLinkedList50_Unlink(UtlLL50* self, u16 elem) {
    if (elem >= self->m_nAlloc || elem > self->m_LastAlloc)
        return;
    LLNode50* mem = self->m_pMemory;
    if (mem[elem].prev == elem)
        return;
    LLNode50* n = &mem[elem];
    if (n->prev != 0xFFFF)
        mem[n->prev].next = n->next;
    else
        self->m_Head = n->next;
    if (n->next != 0xFFFF)
        self->m_pMemory[n->next].prev = n->prev;
    else
        self->m_Tail = n->prev;
    n->next = elem;
    n->prev = elem;
    --self->m_NumElements;
}

} // extern "C"

} // namespace AgW4bVguiControls
