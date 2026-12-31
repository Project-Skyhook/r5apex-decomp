// @decomp-flags /GA
#include "tier0/platform.h"
#include <stddef.h>

namespace
{

struct AllocatorVtbl
{
    void* pad00;
    void* (__cdecl* Alloc)(void* self, size_t size);
};

struct Allocator
{
    AllocatorVtbl* vtbl;
};

struct IVGuiVtbl
{
    u8 pad00[0x380];
    void (__cdecl* MarkPanelForDeletion)(void* self, void* vpanel, bool state);
};

struct IVGui
{
    IVGuiVtbl* vtbl;
};

struct ConVar
{
    u8 pad00[0x48];
    void* m_pParent; // +0x48
    u8 pad50[0x1c];
    int m_nValue;    // +0x6c
};

struct Handler
{
    void (*fn)();
    s32 adj;
    s32 vbptr;
    s32 vbase;
};

struct MsgMapItem
{
    const char* name;       // +0x00
    s32 id;                 // +0x08
    Handler handler;        // +0x10 (0x18 bytes)
    s32 numParams;          // +0x28
    s32 param1Type;         // +0x2c
    const char* param1Name; // +0x30
    s32 param2Type;         // +0x38
    const char* param2Name; // +0x40
    s32 index1;             // +0x48
    s32 index2;             // +0x4c
    s32 flags;              // +0x50
    s32 pad54;              // +0x54
};

struct PanelMap
{
    u8 pad00[0x28];
    PanelMap* base; // +0x28
    void* createFn; // +0x30
};

struct KBMap
{
    u8 pad00[0x20];
    KBMap* base;    // +0x20
    void* createFn; // +0x28
};

struct P3Map
{
    u8 pad00[0x28];
    P3Map* base;    // +0x28
    u8 pad30[0x40];
    void* createFn; // +0x70
};

struct VPanelObj;
struct PanelVtbl
{
    void* (__cdecl* GetVPanel)(void* self); // +0x00
    u8 pad08[0x128];
    void (__cdecl* SetVisible)(void* self, bool state); // +0x130
    u8 pad138[0x7b8];
    void (__cdecl* SetSelected)(void* self, bool state); // +0x8f0
};

struct Panel
{
    PanelVtbl* vtbl;
};

struct CheckBtn : Panel
{
    u8 pad08[0x488];
    ConVar* m_pConVar; // +0x490
};

struct Color
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct DrawTreeFrame : Panel
{
    u8 pad08[0xdc];
    Color m_BgColor;         // +0xe4
    u8 padE8[0x280];
    Panel* m_pMenuButton;    // +0x368
    u8 pad370[0x48];
    Panel* m_pTree;          // +0x3b8
    CheckBtn* m_pShowVis;    // +0x3c0
    CheckBtn* m_pShowHid;    // +0x3c8
    CheckBtn* m_pPopups;     // +0x3d0
    CheckBtn* m_pFreeze;     // +0x3d8
    CheckBtn* m_pPtrs;       // +0x3e0
    CheckBtn* m_pAlpha;      // +0x3e8
    CheckBtn* m_pRenderOrd;  // +0x3f0
    CheckBtn* m_pFocus;      // +0x3f8
    CheckBtn* m_pBounds;     // +0x400
    CheckBtn* m_pSelected;   // +0x408
    CheckBtn* m_pScheme;     // +0x410
};

extern "C"
{
    extern Allocator* g_pMemAlloc_14D40B538;
    extern Allocator* CreateMemAlloc_140462930();
    extern IVGui* g_pVGui_14D40B3B0;

    extern void* g_vtbl_CDrawTreeFrame_1413388D8[];
    extern void* g_vtbl_TreeView_14133B068[];
    extern void* g_vtbl_ConVarCheckBtn_14133A4F0[];

    extern u8 g_init1_1696A9D48;
    extern u8 g_init2_1696A9CD8;
    extern u8 g_init3_1696A9CE8;
    extern u8 g_init4_1696A9CF0;

    extern ConVar g_cvar_1417431E0;
    extern ConVar g_cvar_141740E10;
    extern ConVar g_cvar_141741EA0;
    extern ConVar g_cvar_141741A60;
    extern ConVar g_cvar_1417436E0;
    extern ConVar g_cvar_1417421C0;
    extern ConVar g_cvar_141743D20;
    extern ConVar g_cvar_141740EB0;
    extern ConVar g_cvar_141744360;
    extern ConVar g_cvar_141745230;
    extern ConVar g_cvar_1417448E0;

    void Frame_Ctor_1404A3B70(void* self, void* parent, const char* panelName, bool showTaskbarIcon, bool popup);
    void Frame_SetTitle_1404A5E40(void* self, const char* title, bool surfaceTitle);
    void TreeView_Ctor_140507610(void* self, void* parent, const char* name);
    void CheckBtn_Ctor_14049A740(void* self, void* parent, const char* name, const char* text);
    void Panel_SetAutoDelete_1404C9710(void* self);
    void* CDrawTreeFrame_Create_140286CF0();
    void CDrawTreeFrame_OnTreeItemSelected_1402A1790();

    void* GetPanelMapMgr_1404D4770();
    PanelMap* PanelMap_FindOrCreate_1404D4190(void* mgr, const char* name);
    void* GetKBMapMgr_140489E10();
    KBMap* KBMap_FindOrCreate_140489AF0(void* mgr, const char* name);
    void* GetP3MapMgr_1404D4800();
    P3Map* P3Map_FindOrCreate_1404D4540(void* mgr, const char* name);
    void PanelMap_AddMsg_1402227B0(PanelMap* map, const MsgMapItem* item);
}

static FORCEINLINE Allocator* GetMemAlloc()
{
    Allocator* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = CreateMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = a;
    }
    return a;
}

static FORCEINLINE CheckBtn* CreateConVarCheck(DrawTreeFrame* self, const char* name, const char* text, ConVar* cvar)
{
    Allocator* alloc = GetMemAlloc();
    CheckBtn* btn = static_cast<CheckBtn*>(alloc->vtbl->Alloc(alloc, 0x498));
    if (btn)
    {
        CheckBtn_Ctor_14049A740(btn, self, name, text);
        *reinterpret_cast<void***>(btn) = g_vtbl_ConVarCheckBtn_14133A4F0;
        btn->m_pConVar = nullptr;
    }
    else
    {
        btn = nullptr;
    }
    Panel_SetAutoDelete_1404C9710(btn);
    IVGui* vgui = g_pVGui_14D40B3B0;
    vgui->vtbl->MarkPanelForDeletion(vgui, btn->vtbl->GetVPanel(btn), true);
    return btn;
}

static FORCEINLINE CheckBtn* AddConVarCheck(DrawTreeFrame* self, CheckBtn*& field, const char* name, const char* text, ConVar* cvar)
{
    CheckBtn* btn = CreateConVarCheck(self, name, text, cvar);
    field = btn;
    btn->vtbl->SetVisible(btn, true);
    CheckBtn* b = field;
    b->m_pConVar = cvar;
    ConVar* p = static_cast<ConVar*>(cvar->m_pParent);
    b->vtbl->SetSelected(b, p->m_nValue != 0);
    return btn;
}

} // namespace

// @decomp va=0x140286d00 symbol=CDrawTreeFrame_Ctor_140286D00 status=cleaned name=CDrawTreeFrame_Ctor_140286D00 subsys=engine_core
extern "C" DECOMP_NOINLINE DrawTreeFrame* CDrawTreeFrame_Ctor_140286D00(DrawTreeFrame* self, void* parent, u64 col)
{
    Frame_Ctor_1404A3B70(self, parent, "DrawTreeFrame", true, true);
    void* vt = g_vtbl_CDrawTreeFrame_1413388D8;
    if (!g_init1_1696A9D48)
    {
        self->vtbl = static_cast<PanelVtbl*>(vt);
        g_init1_1696A9D48 = 1;
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "CDrawTreeFrame");
        m->createFn = &CDrawTreeFrame_Create_140286CF0;
        m->base = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "Frame");
    }
    else
    {
        self->vtbl = static_cast<PanelVtbl*>(vt);
    }
    if (!g_init2_1696A9CD8)
    {
        g_init2_1696A9CD8 = 1;
        KBMap* m = KBMap_FindOrCreate_140489AF0(GetKBMapMgr_140489E10(), "CDrawTreeFrame");
        m->createFn = &CDrawTreeFrame_Create_140286CF0;
        m->base = KBMap_FindOrCreate_140489AF0(GetKBMapMgr_140489E10(), "Frame");
    }
    if (!g_init3_1696A9CE8)
    {
        g_init3_1696A9CE8 = 1;
        P3Map* m = P3Map_FindOrCreate_1404D4540(GetP3MapMgr_1404D4800(), "CDrawTreeFrame");
        m->createFn = &CDrawTreeFrame_Create_140286CF0;
        m->base = P3Map_FindOrCreate_1404D4540(GetP3MapMgr_1404D4800(), "Frame");
    }
    if (!g_init4_1696A9CF0)
    {
        g_init4_1696A9CF0 = 1;
        Handler h = { &CDrawTreeFrame_OnTreeItemSelected_1402A1790, 0, 0, 0 };
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "CDrawTreeFrame");
        alignas(16) MsgMapItem item;
        item.name = "TreeViewItemSelected";
        item.handler = h;
        item.numParams = 0;
        item.param1Type = 0;
        item.param1Name = nullptr;
        item.param2Type = 0;
        item.param2Name = nullptr;
        item.index1 = 0;
        item.index2 = 0;
        item.flags = 0;
        PanelMap_AddMsg_1402227B0(m, &item);
    }

    Frame_SetTitle_1404A5E40(self, "VGUI Hierarchy", false);
    self->m_pMenuButton->vtbl->SetVisible(self->m_pMenuButton, false);

    {
        Allocator* alloc = GetMemAlloc();
        Panel* tree = static_cast<Panel*>(alloc->vtbl->Alloc(alloc, 0x320));
        if (tree)
        {
            TreeView_Ctor_140507610(tree, self, "Tree view");
            *reinterpret_cast<void***>(tree) = g_vtbl_TreeView_14133B068;
        }
        else
        {
            tree = nullptr;
        }
        Panel_SetAutoDelete_1404C9710(tree);
        IVGui* vgui = g_pVGui_14D40B3B0;
        vgui->vtbl->MarkPanelForDeletion(vgui, tree->vtbl->GetVPanel(tree), true);
        self->m_pTree = tree;
        tree->vtbl->SetVisible(tree, true);
    }

    AddConVarCheck(self, self->m_pShowVis,   "show visible",        "Show Visible",        &g_cvar_1417431E0);
    AddConVarCheck(self, self->m_pShowHid,   "show hidden",         "Show Hidden",         &g_cvar_141740E10);
    AddConVarCheck(self, self->m_pPopups,    "popups only",         "Popups Only",         &g_cvar_141741EA0);
    AddConVarCheck(self, self->m_pFocus,     "draw focus",          "Highlight MouseOver", &g_cvar_141741A60);
    AddConVarCheck(self, self->m_pFreeze,    "freeze option",       "Freeze",              &g_cvar_1417436E0);
    AddConVarCheck(self, self->m_pPtrs,      "panel ptr option",    "Show Addresses",      &g_cvar_1417421C0);
    AddConVarCheck(self, self->m_pAlpha,     "panel alpha option",  "Show Alpha",          &g_cvar_141743D20);
    AddConVarCheck(self, self->m_pRenderOrd, "render order option", "In Render Order",     &g_cvar_141740EB0);
    AddConVarCheck(self, self->m_pBounds,    "show panel bounds",   "Show Panel Bounds",   &g_cvar_141744360);
    AddConVarCheck(self, self->m_pSelected,  "highlight selected",  "Highlight Selected",  &g_cvar_141745230);
    AddConVarCheck(self, self->m_pScheme,    "show scheme",         "Show Scheme",         &g_cvar_1417448E0);

    Color cur = self->m_BgColor;
    Color* bg = reinterpret_cast<Color*>(&col);
    bg->r = cur.r;
    bg->g = cur.g;
    bg->b = cur.b;
    bg->a = 0x80;
    self->m_BgColor = *bg;
    return self;
}
