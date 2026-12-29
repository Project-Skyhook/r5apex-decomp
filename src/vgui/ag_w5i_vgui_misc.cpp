// VGUI interface queries, formatting, panel/list helpers, and window visibility.
#include "tier0/platform.h"
#include <stdarg.h>

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};

struct KeyValues
{
    u32        keyName;
    u32        reserved;
    void*      narrowValue;
    void*      wideValue;
    void*      data;
    u64        reserved2;
    u32        type;
    u32        reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64        reserved4;
};

struct Panel;
struct PanelManager
{
    struct Methods
    {
        void*  slots0[0x108 / 8];
        s32    (*GetChildCount)(PanelManager*, void*);
        void*  (*GetChild)(PanelManager*, void*, s32);
        void*  slots1[(0x270 - 0x118) / 8];
        Panel* (*Resolve)(PanelManager*, void*, void*);
    }* methods;
};

struct Panel
{
    struct Methods
    {
        void*       (*Handle)(Panel*);
        void*       slots0[(0xC0 - 0x08) / 8];
        const char* (*GetName)(Panel*);
        void*       slots1[(0x168 - 0xC8) / 8];
        void        (*DeletePanel)(Panel*);
        void*       slot_170;
        void*       (*GetParent)(Panel*);
    }* methods;
};

struct VGuiPost
{
    struct Methods
    {
        void* slots[0xB8 / 8];
        void  (*PostMessage)(VGuiPost*, void*, KeyValues*, void*, float);
    }* methods;
};

struct ColumnEntry
{
    Panel* panel;
    u8     pad_08[0x70];
};
static_assert(sizeof(ColumnEntry) == 0x78, "ColumnEntry size");

struct ListPanelCol
{
    u8           pad_00[0x288];
    ColumnEntry* cols;      // +0x288
    u8           pad_290[0x40];
    u8*          order;     // +0x2d0
    u8           pad_2d8[0x10];
    s32          colCount;  // +0x2e8
};

struct Tree16Node
{
    u8  pad_00[0x08];
    s32 item;
    u32 pad_0c;
};
static_assert(sizeof(Tree16Node) == 0x10, "Tree16Node size");

struct Tree16Links { u16 left; u16 right; };

struct Tree16
{
    bool        (*less)(const s32&, const s32&);
    Tree16Node* nodes;
    u8          pad_10[0x10];
    u16         root;
};

struct Win32Panel
{
    void** vtbl;
    void** GetWnd() { return reinterpret_cast<void** (*)(Win32Panel*)>(vtbl[0x10 / 8])(this); }
};

struct FlagObj
{
    void** vtbl;
    u8     pad[0x90];
    u32    d98;
    u8     pad2[0x4b];
    u8     bE7;
    bool   Check() { return reinterpret_cast<bool (*)(FlagObj*)>(vtbl[0x138 / 8])(this); }
};

extern "C"
{
    extern KeySystem     g_KeySystem_141F105C0;
    extern VGuiPost*     g_VGui_14D40B3C0;
    extern PanelManager* g_PanelManager_14D40B358;
    extern u8            g_Module_167F4FAF0;
    extern int (__stdcall* ShowWindow_141296C38)(void* hwnd, int cmd);

    u64*         COM_GetPrintMessageBuffer();
    s32          stdio_vsprintf_B(u64 opts, char* buf, size_t size, const char* fmt, void* locale, va_list ap);
    void         shared_vfunc_498650(Panel* self);
    void         SetUint64_140475240(KeyValues* kv, const char* key, void* val);
    Tree16Links* RBTree_Links_140481d30(Tree16*, u16);
}

static FORCEINLINE bool StrEqN(const char* a, const char* b, s64 n)
{
    do
    {
        u8 ca = static_cast<u8>(*a);
        --n;
        if (ca != static_cast<u8>(*b))
            return false;
        if (ca == 0)
            break;
        ++b;
        ++a;
    } while (n > 0);
    return true;
}

static FORCEINLINE s32 StricmpUnrolled(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const u8*>(left);
    auto* b = reinterpret_cast<const u8*>(right);
    for (;;)
    {
        s32 x = *a++;
        s32 y = *b++;
        if (x == y) { if (!x) return 0; }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
        x = *a++;
        y = *b++;
        if (x == y) { if (!x) return 0; }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

static FORCEINLINE bool IsFlagBit3(const FlagObj* o)
{
    return (o->d98 & 8u) != 0;
}
} // namespace

// @decomp va=0x140514cf0 size=121 symbol=CWin32Surface_QueryInterface_140514CF0 status=cleaned name=CWin32Surface::vfunc_3 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CWin32Surface_QueryInterface_140514CF0(u8* self, const char* name)
{
    if (StrEqN(name, "VGUI_Surface031", 16))
        return self;
    if (StrEqN(name, "SchemeSurface001", 17))
        return self ? (self + 8) : nullptr;
    return nullptr;
}

// @decomp va=0x140511ac0 size=91 symbol=Vgui_Snprintf_140511AC0 status=cleaned name=sub_140511ac0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 Vgui_Snprintf_140511AC0(char* buf, size_t size, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    const char* f = fmt;
    u64 opts = *COM_GetPrintMessageBuffer();
    s32 ret = stdio_vsprintf_B(opts | 1ULL, buf, size, f, nullptr, ap);
    va_end(ap);
    return ret < 0 ? -1 : ret;
}

// @decomp va=0x1404bbe90 size=268 symbol=FrameSystemButton_OnCursorEntered_1404BBE90 status=cleaned name=vgui::FrameSystemButton::vfunc_108 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FrameSystemButton_OnCursorEntered_1404BBE90(Panel* item)
{
    shared_vfunc_498650(item);
    KeyValues* kv = static_cast<KeyValues*>(g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, sizeof(KeyValues)));
    if (kv)
    {
        kv->keyName &= 0xff000000u;
        reinterpret_cast<u8*>(&kv->keyName)[3] = 0;
        kv->type = 0;
        kv->sibling = nullptr;
        kv->child = nullptr;
        kv->chain = nullptr;
        kv->narrowValue = nullptr;
        kv->wideValue = nullptr;
        kv->data = nullptr;
        s32 folded = -1;
        s32 sym = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &folded, "CursorEnteredMenuButton", true);
        kv->keyName = (kv->keyName & 0xff000000u) | (folded & 0xffffff);
        reinterpret_cast<u8*>(&kv->keyName)[3] = static_cast<u8>(sym);
        reinterpret_cast<u16*>(&kv->type)[1] = static_cast<u16>(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    SetUint64_140475240(kv, "VPanel", item->methods->Handle(item));
    VGuiPost* vgui = g_VGui_14D40B3C0;
    auto* methods = vgui->methods;
    methods->PostMessage(vgui, item->methods->GetParent(item), kv, nullptr, 0.0f);
}

// @decomp va=0x1404cc590 size=166 symbol=Panel_ClearChildren_1404CC590 status=cleaned name=shared_vfunc_4cc590 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_ClearChildren_1404CC590(Panel* panel)
{
    panel->methods->DeletePanel(panel);
    for (s32 i = 0; ; ++i)
    {
        PanelManager* mgr = g_PanelManager_14D40B358;
        s32 count = mgr ? mgr->methods->GetChildCount(mgr, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            break;
        mgr = g_PanelManager_14D40B358;
        auto* methods = mgr->methods;
        void* handle = methods->GetChild(mgr, panel->methods->Handle(panel), i);
        Panel* child = methods->Resolve(mgr, handle, &g_Module_167F4FAF0);
        child->methods->DeletePanel(child);
    }
}

// @decomp va=0x1404b0a30 size=283 symbol=ListPanel_FindColumnByName_1404B0A30 status=cleaned name=vgui::ListPanel::vfunc_242 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 ListPanel_FindColumnByName_1404B0A30(const ListPanelCol* self, const char* name)
{
    for (s32 i = 0; i < self->colCount; ++i)
    {
        Panel* col = self->cols[self->order[i]].panel;
        if (!StricmpUnrolled(name, col->methods->GetName(col)))
            return i;
    }
    return -1;
}

// @decomp va=0x140480ff0 size=167 symbol=RBTree_FindItem_140480FF0 status=cleaned name=sub_140480ff0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 RBTree_FindItem_140480FF0(Tree16* self, const s32& key)
{
    u16 i = self->root;
    while (i != 0xffffu)
    {
        if (self->less(key, self->nodes[i].item))
            i = RBTree_Links_140481d30(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = RBTree_Links_140481d30(self, i)->right;
        else
            break;
    }
    return i;
}

// @decomp va=0x1405171c0 size=78 symbol=CWin32Surface_ShowPanel_1405171C0 status=cleaned name=CWin32Surface::vfunc_59 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_ShowPanel_1405171C0(void* /*self*/, Win32Panel* panel, bool minimized)
{
    if (panel->GetWnd())
    {
        if (minimized)
            ShowWindow_141296C38(*panel->GetWnd(), 6);
        else
            ShowWindow_141296C38(*panel->GetWnd(), 1);
    }
}

// @decomp va=0x1404c4920 size=60 symbol=Vgui_CheckBit3AndFF_1404C4920 status=cleaned name=shared_vfunc_4c4920 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Vgui_CheckBit3AndFF_1404C4920(FlagObj* self)
{
    return self->Check() && IsFlagBit3(self) && self->bE7 == 0xffu;
}
