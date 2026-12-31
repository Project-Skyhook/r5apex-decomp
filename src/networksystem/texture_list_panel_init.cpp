#include <intrin.h>
#include "tier0/pointer_bits.h"

// Source Engine: Constructs the CTextureListPanel debug UI frame.

#include "tier0/platform.h"

struct Color
{
    u8 r, g, b, a;
};

struct Panel;
struct TextureListPanel;

struct ConVar
{
    u8 pad0[0x48];
    ConVar* parent;
    u8 pad50[0x1c];
    int value;
};

struct PanelVTable
{
    void* (*GetVPanel)(Panel*);                       // 0x000
    u8 pad08[0x20];
    void (*InvalidateLayout)(Panel*);                 // 0x028
    u8 pad30[0x100];
    void (*SetVisible)(Panel*, bool);                 // 0x130
    u8 pad138[0x78];
    void (*AddActionSignalTarget)(Panel*, Panel*);    // 0x1b0
    u8 pad1b8[0x58];
    void (*SetBgColor)(Panel*, Color);                // 0x210
    u8 pad218[0x28];
    void (*SetTiles)(Panel*, int, int);               // 0x240
    u8 pad248[0x270];
    void (*SetItemSize)(Panel*, int);                 // 0x4b8
    u8 pad4c0[0x38];
    void (*SetBorderWidth)(Panel*, int, float);       // 0x4f8
    u8 pad500[0x280];
    void (*AddColumnHeader)(Panel*, int, const char*, const char*, int, int, int, int); // 0x780
    u8 pad788[0x50];
    void (*SetSortFunc)(Panel*, int, void*);          // 0x7d8
    u8 pad7e0[0x48];
    void (*SetTitle)(TextureListPanel*, const char*, bool); // 0x828
    u8 pad830[0xc0];
    void (*SetSelected)(Panel*, bool);                // 0x8f0
    u8 pad8f8[0xb8];
    void (*SetSortColumnEx)(Panel*, int, int, bool);  // 0x9b0
    u8 pad9b8[0x28];
    void (*SetCommand)(Panel*, const char*);          // 0x9e0
};

struct Panel
{
    void* vtable;
};

struct CheckButton : Panel
{
    u8 pad08[0x488];
    ConVar* variable;
};

struct TileViewPanel : Panel
{
    u8 pad08[0x2b8];
    Panel* listPanel;
    u8 pad2c8[0x8];
    u8 flag2d0;
};

struct TextureListPanel
{
    void* vtable;                  // 0x000
    u8 pad08[0x90];
    u32 flags98;                   // 0x098
    u8 pad9c[0x44];
    Color bgColor;                 // 0x0e0
    Color fieldE4;                 // 0x0e4
    u8 padE8[0xc];
    u32 fieldF4;                   // 0x0f4
    u8 padF8[0x270];
    Panel* menu368;                // 0x368
    u8 pad370[0x44];
    u32 field3B4;                  // 0x3b4
    Panel* listPanel;              // 0x3b8
    TileViewPanel* tileView;       // 0x3c0
    Panel* serviceChk;             // 0x3c8
    Panel* resolvePathChk;         // 0x3d0
    CheckButton* showMemChk;       // 0x3d8
    CheckButton* viewTexChk;       // 0x3e0
    Panel* copyBtn;                // 0x3e8
    Panel* collapseBtn;            // 0x3f0
    Panel* showAlphaChk;           // 0x3f8
    Panel* thumbWarnChk;           // 0x400
    Panel* filterChk;              // 0x408
    Panel* filterTxt;              // 0x410
    u32 field418;                  // 0x418
    u32 pad41c;
    Panel* cvarListLabel;          // 0x420
    Panel* totalUsageLabel;        // 0x428
};

struct Allocator
{
    struct VTable
    {
        void* slot0;
        void* (*Alloc)(Allocator*, size_t);
    }* vtable;
};

struct Surface
{
    struct VTable
    {
        u8 pad0[0x1c8];
        void (*GetScreenSize)(Surface*, int&, int&);
        u8 pad1d0[0x1b0];
        void (*SetTopmostPopup)(Surface*, void*, bool);
    }* vtable;
};

struct PanelMgr
{
    struct VTable
    {
        u8 pad0[0x10];
        void (*SetPos)(PanelMgr*, void*, int, int);          // [2]
        u8 pad18[0x40];
        void (*SetSize)(PanelMgr*, void*, int, int);         // [0xb] = 0x58
        u8 pad60[0x90];
        void (*SetVisible)(PanelMgr*, void*, bool);          // [0x1e] = 0xf0
    }* vtable;
};

struct ClassMap { u8 pad[0x28]; ClassMap* base; const char* (*name)(); };
struct AnimationMap { u8 pad[0x20]; AnimationMap* base; const char* (*name)(); };
struct VariableMap { u8 pad[0x28]; VariableMap* base; u8 pad2[0x40]; const char* (*name)(); };
struct Handler { void (*callback)(); void* context; int flags; };
struct Message
{
    const char* name;
    u8 pad[8];
    Handler handler;
    void* arg1;
    void* arg2;
    int type1;
    void* arg3;
    void* arg4;
    int type2;
};

extern "C" void* g_TexListVTable_141342758[];
extern "C" void* g_CheckVTable_14133A4F0[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Surface* g_Surface_14D40B378;
extern "C" PanelMgr* g_PanelMgr_14D40B358;
extern "C" Surface* g_SurfaceTop_14D40B3B0;
extern "C" ConVar g_ShowMem_14183EC70;
extern "C" ConVar* g_ShowMemPtr_14183ECB8;
extern "C" ConVar g_ViewTex_14183EBD0;
extern "C" ConVar* g_ViewTexPtr_14183EC18;
extern "C" bool g_ThumbWarn_141718562;
extern "C" const char g_Empty_141324120[];
extern "C" const char g_CollapseText_141326368[];

static bool g_ClassReg_1696A9E2F;
static bool g_AnimReg_1696A9E2E;
static bool g_VarReg_1696A9E2A;
static bool g_MsgReg_1696A9E18;

extern "C" Allocator* GetAllocator_140462930();
extern "C" void InitFrame_1404A3B70(TextureListPanel*, void*, const char*, bool, bool);
extern "C" void InitPanel_1404C9710(Panel*);
extern "C" void* Label_Ctor_1404AAA00(void*, TextureListPanel*, const char*, const char*);
extern "C" void* CheckBtn_Ctor_14049A740(void*, TextureListPanel*, const char*, const char*);
extern "C" void* Button_Ctor_140496FF0(void*, TextureListPanel*, const char*, const char*, void*, const char*);
extern "C" void* ToggleBtn_Ctor_140501920(void*, TextureListPanel*, const char*, const char*);
extern "C" void* TextEntry_Ctor_1404EF2C0(void*, TextureListPanel*, const char*);
extern "C" void* ListPanel_Ctor_1404AED40(void*, TextureListPanel*, const char*);
extern "C" void* TileView_Ctor_1402C8F30(void*, TextureListPanel*);
extern "C" const char* GetClassName_1402CA500();
extern "C" void OnTextChanged_1402CF9DC();
extern "C" void SortSize_1402CA510();
extern "C" void AddMessage_1402227B0(ClassMap*, const Message*);
extern "C" void* Classes_1404D4770();
extern "C" ClassMap* FindClass_1404D4190(void*, const char*);
extern "C" void* Anims_140489E10();
extern "C" AnimationMap* FindAnim_140489AF0(void*, const char*);
extern "C" void* Vars_1404D4800();
extern "C" VariableMap* FindVar_1404D4540(void*, const char*);
extern "C" void SetTitle_1404A5E40(TextureListPanel*, const char*, bool);

static FORCEINLINE PanelVTable* VT(void* p) { return *reinterpret_cast<PanelVTable**>(p); }

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538->vtable->Alloc(g_Allocator_14D40B538, size);
}

static FORCEINLINE void RegisterChild(Panel* panel)
{
    InitPanel_1404C9710(panel);
    Surface* surf = g_SurfaceTop_14D40B3B0;
    void* vtbl = surf->vtable;
    reinterpret_cast<void (*)(Surface*, void*, bool)>(reinterpret_cast<void**>(vtbl)[0x380/8])(surf, VT(panel)->GetVPanel(panel), true);
}

static FORCEINLINE void SetFrameTitle(TextureListPanel* self, const char* title, bool b)
{
    typedef void (*Fn)(TextureListPanel*, const char*, bool);
    (*reinterpret_cast<Fn**>(self))[265](self, title, b);
}

// @decomp va=0x1402ca590 symbol=CTextureListPanel_Ctor_1402CA590 status=cleaned name=sub_1402ca590 subsys=network
extern "C" DECOMP_NOINLINE TextureListPanel* CTextureListPanel_Ctor_1402CA590(TextureListPanel* self, void* parent)
{
    InitFrame_1404A3B70(self, parent, "CTextureListPanel", true, true);
    self->vtable = g_TexListVTable_141342758;

    if (!g_ClassReg_1696A9E2F)
    {
        g_ClassReg_1696A9E2F = true;
        ClassMap* map = FindClass_1404D4190(Classes_1404D4770(), "CTextureListPanel");
        map->name = GetClassName_1402CA500;
        map->base = FindClass_1404D4190(Classes_1404D4770(), "vgui::Frame");
    }
    if (!g_AnimReg_1696A9E2E)
    {
        g_AnimReg_1696A9E2E = true;
        AnimationMap* map = FindAnim_140489AF0(Anims_140489E10(), "CTextureListPanel");
        map->name = GetClassName_1402CA500;
        map->base = FindAnim_140489AF0(Anims_140489E10(), "vgui::Frame");
    }
    if (!g_VarReg_1696A9E2A)
    {
        g_VarReg_1696A9E2A = true;
        VariableMap* map = FindVar_1404D4540(Vars_1404D4800(), "CTextureListPanel");
        map->name = GetClassName_1402CA500;
        map->base = FindVar_1404D4540(Vars_1404D4800(), "vgui::Frame");
    }
    if (!g_MsgReg_1696A9E18)
    {
        g_MsgReg_1696A9E18 = true;
        Handler h = { OnTextChanged_1402CF9DC, nullptr, 0 };
        ClassMap* map = FindClass_1404D4190(Classes_1404D4770(), "CTextureListPanel");
        alignas(16) Message msg;
        msg.name = "TextChanged";
        msg.handler = h;
        msg.arg1 = nullptr;
        msg.arg2 = nullptr;
        msg.type1 = 0;
        msg.arg3 = PointerOps::ThroughSimd<void>(nullptr);
        msg.arg4 = nullptr;
        msg.type2 = 0;
        AddMessage_1402227B0(map, &msg);
    }

    int w, h;
    Surface* scr = g_Surface_14D40B378;
    self->field418 = 0;
    scr->vtable->GetScreenSize(scr, w, h);
    PanelMgr* mgr = g_PanelMgr_14D40B358;
    int sh = h - 20; int sw = w - 20; PanelMgr* m2 = mgr; void* szvt = m2->vtable; reinterpret_cast<void (*)(PanelMgr*, void*, int, int)>(reinterpret_cast<void**>(szvt)[0x58/8])(m2, VT(self)->GetVPanel(reinterpret_cast<Panel*>(self)), sw, sh);
    mgr = g_PanelMgr_14D40B358;
    mgr->vtable->SetPos(PointerOps::ThroughSimd(mgr), VT(self)->GetVPanel(reinterpret_cast<Panel*>(self)), 10, 10);
    mgr = g_PanelMgr_14D40B358;
    void* mvtbl = mgr->vtable;
    reinterpret_cast<void (*)(PanelMgr*, void*, bool)>(reinterpret_cast<void**>(mvtbl)[0xf0/8])(mgr, VT(self)->GetVPanel(reinterpret_cast<Panel*>(self)), true);

    self->fieldF4 = 0;
    SetTitle_1404A5E40(self, "Texture list", false);
    VT(self->menu368)->SetVisible(self->menu368, false);
    self->field3B4 = 0;
    _ReadBarrier();
    self->bgColor = { 0, 0, 0, 255 };
    _ReadBarrier();
    self->flags98 |= 8;

    Panel* cvarLbl = static_cast<Panel*>(Allocate(0x318));
    cvarLbl = cvarLbl ? static_cast<Panel*>(Label_Ctor_1404AAA00(cvarLbl, self, "m_pCVarListLabel", "cvars: mat_texture_limit, mat_texture_list, mat_picmip, mat_texture_list_txlod, mat_texture_list_txlod_sync")) : nullptr;
    RegisterChild(cvarLbl);
    self->cvarListLabel = cvarLbl;
    VT(cvarLbl)->SetVisible(cvarLbl, false);

    Panel* usageLbl = static_cast<Panel*>(Allocate(0x318));
    usageLbl = usageLbl ? static_cast<Panel*>(Label_Ctor_1404AAA00(usageLbl, self, "m_pTotalUsageLabel", g_Empty_141324120)) : nullptr;
    RegisterChild(usageLbl);
    self->totalUsageLabel = usageLbl;
    VT(usageLbl)->SetVisible(usageLbl, true);

    Panel* svcChk = static_cast<Panel*>(Allocate(0x490));
    svcChk = svcChk ? static_cast<Panel*>(CheckBtn_Ctor_14049A740(svcChk, self, "service", "Render Targets and Special Textures")) : nullptr;
    RegisterChild(svcChk);
    self->serviceChk = svcChk;
    VT(svcChk)->SetVisible(svcChk, true);
    VT(self->serviceChk)->AddActionSignalTarget(self->serviceChk, reinterpret_cast<Panel*>(self));
    VT(self->serviceChk)->SetCommand(self->serviceChk, "service");

    Panel* resChk = static_cast<Panel*>(Allocate(0x490));
    resChk = resChk ? static_cast<Panel*>(CheckBtn_Ctor_14049A740(resChk, self, "resolvepath", "Resolve Full Texture Path")) : nullptr;
    RegisterChild(resChk);
    self->resolvePathChk = resChk;
    VT(resChk)->SetVisible(resChk, true);
    VT(self->resolvePathChk)->AddActionSignalTarget(self->resolvePathChk, reinterpret_cast<Panel*>(self));
    VT(self->resolvePathChk)->SetCommand(self->resolvePathChk, "resolvepath");

    CheckButton* memChk = static_cast<CheckButton*>(Allocate(sizeof(CheckButton)));
    if (memChk)
    {
        CheckBtn_Ctor_14049A740(memChk, self, "m_pShowTextureMemoryUsageOption", "Show Memory Usage on HUD");
        memChk->vtable = g_CheckVTable_14133A4F0;
        memChk->variable = nullptr;
    }
    else
        memChk = nullptr;
    RegisterChild(memChk);
    self->showMemChk = memChk;
    VT(memChk)->SetVisible(memChk, true);
    CheckButton* memTarget = self->showMemChk;
    memTarget->variable = &g_ShowMem_14183EC70;
    VT(memTarget)->SetSelected(memTarget, g_ShowMemPtr_14183ECB8->value != 0);

    CheckButton* viewChk = static_cast<CheckButton*>(Allocate(sizeof(CheckButton)));
    if (viewChk)
    {
        CheckBtn_Ctor_14049A740(viewChk, self, "m_pViewTextures", "View textures thumbnails");
        viewChk->vtable = g_CheckVTable_14133A4F0;
        viewChk->variable = nullptr;
    }
    else
        viewChk = nullptr;
    RegisterChild(viewChk);
    self->viewTexChk = viewChk;
    VT(viewChk)->SetVisible(viewChk, true);
    CheckButton* viewTarget = self->viewTexChk;
    viewTarget->variable = &g_ViewTex_14183EBD0;
    VT(viewTarget)->SetSelected(viewTarget, g_ViewTexPtr_14183EC18->value != 0);
    VT(self->viewTexChk)->AddActionSignalTarget(self->viewTexChk, reinterpret_cast<Panel*>(self));
    VT(self->viewTexChk)->SetCommand(self->viewTexChk, "ViewThumbnails");

    Panel* copyBtn = static_cast<Panel*>(Allocate(0x468));
    copyBtn = copyBtn ? static_cast<Panel*>(Button_Ctor_140496FF0(copyBtn, self, "CopyToClipboard", "Copy to Clipboard", nullptr, nullptr)) : nullptr;
    RegisterChild(copyBtn);
    self->copyBtn = copyBtn;
    VT(copyBtn)->AddActionSignalTarget(copyBtn, reinterpret_cast<Panel*>(self));
    VT(self->copyBtn)->SetCommand(self->copyBtn, "CopyToClipboard");

    Panel* colBtn = static_cast<Panel*>(Allocate(0x470));
    colBtn = colBtn ? static_cast<Panel*>(ToggleBtn_Ctor_140501920(colBtn, self, "Collapse", g_CollapseText_141326368)) : nullptr;
    RegisterChild(colBtn);
    self->collapseBtn = colBtn;
    VT(colBtn)->AddActionSignalTarget(colBtn, reinterpret_cast<Panel*>(self));
    VT(self->collapseBtn)->SetCommand(self->collapseBtn, "Collapse");
    VT(self->collapseBtn)->SetSelected(self->collapseBtn, true);

    Panel* alphaChk = static_cast<Panel*>(Allocate(0x490));
    alphaChk = alphaChk ? static_cast<Panel*>(CheckBtn_Ctor_14049A740(alphaChk, self, "ShowAlpha", "Alpha")) : nullptr;
    RegisterChild(alphaChk);
    self->showAlphaChk = alphaChk;
    VT(alphaChk)->AddActionSignalTarget(alphaChk, reinterpret_cast<Panel*>(self));
    VT(self->showAlphaChk)->SetCommand(self->showAlphaChk, "ShowAlpha");
    VT(self->showAlphaChk)->SetSelected(self->showAlphaChk, true);

    Panel* warnChk = static_cast<Panel*>(Allocate(0x490));
    warnChk = warnChk ? static_cast<Panel*>(CheckBtn_Ctor_14049A740(warnChk, self, "ThumbWarnings", "Warns")) : nullptr;
    RegisterChild(warnChk);
    self->thumbWarnChk = warnChk;
    VT(warnChk)->AddActionSignalTarget(warnChk, reinterpret_cast<Panel*>(self));
    VT(self->thumbWarnChk)->SetCommand(self->thumbWarnChk, "ThumbWarnings");
    VT(self->thumbWarnChk)->SetSelected(self->thumbWarnChk, g_ThumbWarn_141718562);

    Panel* fltChk = static_cast<Panel*>(Allocate(0x490));
    fltChk = fltChk ? static_cast<Panel*>(CheckBtn_Ctor_14049A740(fltChk, self, "FilteringChk", "Filter: ")) : nullptr;
    RegisterChild(fltChk);
    self->filterChk = fltChk;
    VT(fltChk)->AddActionSignalTarget(fltChk, reinterpret_cast<Panel*>(self));
    VT(self->filterChk)->SetCommand(self->filterChk, "FilteringChk");
    VT(self->filterChk)->SetSelected(self->filterChk, true);

    Panel* fltTxt = static_cast<Panel*>(Allocate(0x768));
    fltTxt = fltTxt ? static_cast<Panel*>(TextEntry_Ctor_1404EF2C0(fltTxt, self, "FilteringTxt")) : nullptr;
    RegisterChild(fltTxt);
    self->filterTxt = fltTxt;
    VT(fltTxt)->AddActionSignalTarget(fltTxt, reinterpret_cast<Panel*>(self));

    Panel* list = static_cast<Panel*>(Allocate(0x420));
    list = list ? static_cast<Panel*>(ListPanel_Ctor_1404AED40(list, self, "List Panel")) : nullptr;
    RegisterChild(list);
    self->listPanel = list;
    VT(list)->SetVisible(list, g_ViewTexPtr_14183EC18->value == 0);
    VT(self->listPanel)->AddColumnHeader(self->listPanel, 0, "Name", "Texture Name", 200, 100, 700, 2);
    VT(self->listPanel)->AddColumnHeader(self->listPanel, 1, "Path", "Path", 50, 50, 300, 0);
    VT(self->listPanel)->AddColumnHeader(self->listPanel, 2, "Size", "Kilobytes", 50, 50, 50, 0);
    VT(self->listPanel)->SetSortFunc(self->listPanel, 2, reinterpret_cast<void*>(SortSize_1402CA510));
    VT(self->listPanel)->SetSortColumnEx(self->listPanel, 2, 0, true);
    VT(self->listPanel)->AddColumnHeader(self->listPanel, 3, "TexGroup", "Group", 100, 100, 300, 0);
    VT(self->listPanel)->AddColumnHeader(self->listPanel, 4, "Format", "Format", 250, 50, 300, 0);
    VT(self->listPanel)->AddColumnHeader(self->listPanel, 5, "Width", "Width", 50, 50, 50, 0);
    VT(self->listPanel)->AddColumnHeader(self->listPanel, 6, "Height", "Height", 50, 50, 50, 0);
    VT(self->listPanel)->AddColumnHeader(self->listPanel, 7, "BindsFrame", "# Binds", 50, 50, 50, 0);
    VT(self->listPanel)->AddColumnHeader(self->listPanel, 8, "BindsMax", "BindsMax", 50, 50, 50, 0);
    self->fieldE4 = { 0, 0, 0, 100 };
    _ReadBarrier();
    Panel* lp = self->listPanel;
    VT(lp)->SetBgColor(lp, { 0, 0, 0, 100 });

    TileViewPanel* tiles = static_cast<TileViewPanel*>(Allocate(sizeof(TileViewPanel)));
    tiles = tiles ? static_cast<TileViewPanel*>(TileView_Ctor_1402C8F30(tiles, self)) : nullptr;
    RegisterChild(tiles);
    self->tileView = tiles;
    VT(tiles)->SetVisible(tiles, g_ViewTexPtr_14183EC18->value != 0);
    VT(self->tileView)->SetBgColor(self->tileView, { 0, 0, 0, 255 });
    VT(self->tileView)->SetItemSize(self->tileView, 0);
    VT(self->tileView)->SetBorderWidth(self->tileView, 0, 0.0f);
    TileViewPanel* tv1 = self->tileView;
    tv1->flag2d0 = 1;
    VT(tv1)->InvalidateLayout(tv1);
    TileViewPanel* tv2 = self->tileView;
    tv2->listPanel = self->listPanel;
    VT(tv2)->SetTiles(tv2, 0, 0);
    return self;
}
