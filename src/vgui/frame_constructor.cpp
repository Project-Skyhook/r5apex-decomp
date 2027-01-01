// Register Frame messages and animation properties before creating the title bar and resize grips.

#include <intrin.h>
#include <cassert>
#include <new>
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace {
struct Allocator
{
    void* vtable;
};

struct PanelMgr
{
    void* vtable;
};

struct Surface
{
    void* vtable;
};

struct ClassMap { u8 pad[0x28]; ClassMap* base; const char* (*name)(); };
struct AnimationMap { u8 pad[0x20]; AnimationMap* base; const char* (*name)(); };
struct VariableMap { u8 pad[0x28]; VariableMap* base; u8 pad2[0x40]; const char* (*name)(); };

struct Handler
{
    void (*callback)();
    void* context;
    int flags;
};

struct alignas(16) Message
{
    const char* name;
    alignas(16) Handler handler;
    u32 numArgs;
    u32 paramType;
    const char* arg2;
    int type1;
    void* arg3;
    void* arg4;
    int type2;
};

static_assert(sizeof(Message) == 96, "Message map stride");

struct PanelAnimDesc
{
    const char* scriptName;
    const char* varName;
    const char* typeName;
    const char* defaultValue;
    bool isArray;
    const char* (*getClassName)();
};

static_assert(sizeof(PanelAnimDesc) == 48, "Animation map stride");

struct KeyValues
{
    u32 m_iKeyName : 24;
    u32 m_nameHigh : 8;       // 0x00 (24-bit sym + 8-bit case-sensitive)
    u8 pad04[4];          // 0x04
    char* strValue;           // 0x08
    wchar_t* wstrValue;          // 0x10
    void* ptrValue;         // 0x18
    u8 pad20[8];          // 0x20
    u8 type;
    u8 escape;
    u16 caseNameHigh;     // 0x2a
    KeyValues* peer;            // 0x30
    KeyValues* sub;            // 0x38
    KeyValues* chain;            // 0x40
    u8 reserved48[8];            // 0x48
};

static_assert(sizeof(KeyValues) == 0x50, "KeyValues size");
static_assert(offsetof(KeyValues, caseNameHigh) == 0x2a, "KeyValues symbol");

struct KeyValuesSystem
{
    void* vtable;
};

struct GripPanel
{
    void* vtable;         // 0x000
    u8 pad008[0x28];
    u8* m_pFlagsObj;      // 0x030
    u8 pad038[0x60];
    struct {
        u32 m_b98_0 : 2;
        u32 m_n98_2 : 3;
        u32 m_n98_rest : 27;
    };                    // 0x098
    u8 pad09c[0x1dc];
    void* m_pOwner;       // 0x278
    u32 m_nDirX;          // 0x280
    u32 m_nDirY;          // 0x284
    u8 m_bFlag288;        // 0x288
    u8 pad289[0x1b];
    u32 m_nMinSize;       // 0x2a4
    u8 pad2a8[0x8];
};

struct FrameMenuButton
{
    void* vtable;         // 0x000
    u8 pad008[0x28];
    u8* m_pFlagsObj;      // 0x030
    u8 pad038[0x2ec];
    u32 buttonFlags;      // 0x324
    u8 pad328[0x178];
    u64 m_p4A0;           // 0x4a0
    u64 m_p4A8;           // 0x4a8
    u64 m_p4B0;           // 0x4b0
    u8 m_b4B8;            // 0x4b8
    u8 pad4b9[7];
    u64 m_p4C0;           // 0x4c0
    u64 m_p4C8;           // 0x4c8
    u64 m_p4D0;           // 0x4d0
    u64 m_p4D8;           // 0x4d8
    u64 m_p4E0;           // 0x4e0
    u64 m_p4E8;           // 0x4e8
    u64 m_p4F0;           // 0x4f0
    u64 m_p4F8;           // 0x4f8
};

static_assert(sizeof(GripPanel) == 0x2b0, "Grip panel allocation");
static_assert(sizeof(FrameMenuButton) == 0x500, "Menu button allocation");

struct SubPanel
{
    void* vtable;
};

#pragma pack(push, 2)
struct PackedColorPair
{
    u64 v;
};
#pragma pack(pop)

struct Frame
{
    void* vtable;              // 0x000
    u8 pad008[0x278];
    void* m_pBuildGroup;           // 0x280
    SubPanel m_Sub288;         // 0x288
    u8 pad290[0x4a];
    PackedColorPair m_Color2DA; // 0x2da
    PackedColorPair m_Color2E2; // 0x2e2
    PackedColorPair m_Color2EA; // 0x2ea
    u8 pad2f2[6];
    u64 m_p2F8;                // 0x2f8
    GripPanel* m_pTopGrip;     // 0x300
    GripPanel* m_pBottomGrip;  // 0x308
    GripPanel* m_pLeftGrip;    // 0x310
    GripPanel* m_pRightGrip;   // 0x318
    GripPanel* m_pTLGrip;      // 0x320
    GripPanel* m_pTRGrip;      // 0x328
    GripPanel* m_pBLGrip;      // 0x330
    GripPanel* m_pBRGrip;      // 0x338
    GripPanel* m_pCaption;     // 0x340
    void* m_pMinButton;        // 0x348
    void* m_pMaxButton;        // 0x350
    void* m_pSysTrayButton;    // 0x358
    void* m_pCloseButton;      // 0x360
    FrameMenuButton* m_pMenuButton; // 0x368
    u64 m_p370;                // 0x370
    u64 m_p378;                // 0x378
    u32 m_nGripSize;           // 0x380
    u32 m_nCornerSize;         // 0x384
    u32 m_nCaptionHeight;      // 0x388
    u8 pad38c[4];
    u64 m_p390;                // 0x390
    u32 m_n398;                // 0x398
    struct {
        u8 m_b39c_0 : 1;
        u8 m_b39c_1 : 1;
        u8 m_b39c_2 : 1;
        u8 m_b39c_3 : 1;
        u8 m_b39c_4 : 1;
        u8 m_b39c_5 : 1;
        u8 m_b39c_6 : 1;
        u8 m_b39c_7 : 1;
    };                         // 0x39c
    struct { u8 options : 7; u8 reserved : 1; } m_nFlags39D;            // 0x39d
    u8 pad39e[2];
    u32 m_n3A0;                // 0x3a0
    u8 pad3a4[4];
    u32 m_n3A8;                // 0x3a8
};
static_assert(__builtin_offsetof(Frame, m_Color2DA) == 0x2da, "2da");
static_assert(__builtin_offsetof(Frame, m_pTopGrip) == 0x300, "300");
static_assert(__builtin_offsetof(Frame, m_nGripSize) == 0x380, "380");
static_assert(__builtin_offsetof(Frame, m_nFlags39D) == 0x39d, "39d");
static_assert(__builtin_offsetof(Frame, m_n3A8) == 0x3a8, "3a8");

extern "C" void* g_FrameVTable_141377AE8[];
extern "C" void* g_GripVTable_141378488[];
extern "C" void* g_CaptionVTable_141376908[];
extern "C" void* g_SysBtnVTable_141377090[];
extern "C" Allocator* g_Global_14D40B538;
extern "C" PanelMgr* g_Global_14D40B358;
extern "C" Surface* g_Global_14D40B3B0;
extern "C" KeyValuesSystem g_Global_141F105C0;

static bool g_ClassReg_1696CC793;
static bool g_AnimReg_1696CC782;
static bool g_VarReg_1696CC774;
static bool g_MsgClose_1696CC76C;
static bool g_MsgCloseModal_1696CC76B;
static bool g_MsgMin_1696CC783;
static bool g_MsgCloseBtn_1696CC790;
static bool g_MsgSetTitle_1696CC792;
static bool g_MsgFlash_1696CC76A;
static bool g_MsgDlgVars_1696CC781;
static bool g_AnimInsetX_1696CC780;
static bool g_AnimInsetY_1696CC768;
static bool g_BtnClass_1696CC775;
static bool g_BtnAnim_1696CC791;
static bool g_BtnVar_1696CC769;

extern "C" Allocator* GetAllocator_140462930();
extern "C" Frame* EditablePanel_Ctor_14049E5B0(Frame* self, void* parent, const char* panelName);
extern "C" void* Classes_1404D4770();
extern "C" ClassMap* FindClass_1404D4190(void*, const char*);
extern "C" void* Anims_140489E10();
extern "C" AnimationMap* FindAnim_140489AF0(void*, const char*);
extern "C" void* Vars_1404D4800();
extern "C" VariableMap* FindVar_1404D4540(void*, const char*);
extern "C" int AddMessage_1402227B0(ClassMap*, const Message*);
extern "C" int AddAnimDesc_1404A8040(AnimationMap*, const PanelAnimDesc*);
extern "C" const char* Frame_GetClassName_1404A2330();
extern "C" const char* Frame_GetInsetX_1404A2340();
extern "C" const char* Frame_GetInsetY_1404A2350();
extern "C" const char* FrameSystemButton_GetClassName_1404A3640();
extern "C" void Frame_OnClose_140229290();
extern "C" void Frame_OnCloseModal_1404A8198();
extern "C" void Frame_OnMinimize_1404A81BC();
extern "C" void Frame_OnCloseBtn_1404A81C8();
extern "C" void Frame_OnSetTitle_1404A81A4();
extern "C" void Frame_OnFlash_1404A81D4();
extern "C" void Frame_OnDialogVars_1404A81B0();
extern "C" void SetFocusFlags_1404C82D0(Frame*, bool, bool);
extern "C" void SetTitle_1404A5E40(Frame*, const char*, bool);
extern "C" void SetBuildGroup_1404C8F60(Frame*, void*);
extern "C" void Panel_Ctor_1404C1920(void*, Frame*, const char*);
extern "C" void SetPaintBg_1404CE0C0(void*, bool);
extern "C" void* FrameButton_Ctor_1404A3130(void*, Frame*, const char*, const char*);
extern "C" void* MenuButton_Ctor_1404BB600(void*, Frame*, const char*, const char*);
extern "C" void FrameSysBtn_Init_1404A37A0(void*, bool);
extern "C" void* Frame_GetSysMenu_1404A7180(Frame*);
extern "C" void Frame_ApplyOverrides_1404A4D60(Frame*);
extern "C" void LoadColorOverride_140496CA0(Frame*, u8*, const char*);

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_Global_14D40B538)
        g_Global_14D40B538 = GetAllocator_140462930();
    void* vtbl = g_Global_14D40B538->vtable;
    return reinterpret_cast<void* (*)(Allocator*, size_t)>(reinterpret_cast<void**>(vtbl)[1])(g_Global_14D40B538, size);
}

static FORCEINLINE void* GetVPanel(void* obj)
{
    void* vtbl = *reinterpret_cast<void**>(obj);
    return reinterpret_cast<void* (*)(void*)>(reinterpret_cast<void**>(vtbl)[0])(obj);
}

static FORCEINLINE GripPanel* CreateGripWithAlloc(Frame* self, const char* name, int dirX, int dirY, Allocator* alloc)
{
    if (!alloc)
    {
        alloc = GetAllocator_140462930();
        g_Global_14D40B538 = alloc;
    }
    GripPanel* g = reinterpret_cast<GripPanel*>(reinterpret_cast<void* (*)(Allocator*, size_t)>(reinterpret_cast<void**>(alloc->vtable)[1])(alloc, 0x2b0));
    if (g)
    {
        Panel_Ctor_1404C1920(g, self, name);
        g->vtable = g_GripVTable_141378488;
        g->m_pOwner = self;
        g->m_bFlag288 = 0;
        g->m_nDirX = static_cast<u32>(dirX);
        g->m_nDirY = static_cast<u32>(dirY);
        PointerOps::ThroughCarry(g)->m_n98_2 = 0;
        g->m_nMinSize = 0xa;
        g->m_pFlagsObj[0x78] = 1;
        SetPaintBg_1404CE0C0(g, false);
    }
    else
    {
        g = nullptr;
    }
    return g;
}

static FORCEINLINE KeyValues* CreateCommandKV(const char* name)
{
    void* kvVtbl = g_Global_141F105C0.vtable;
    KeyValues* kv = reinterpret_cast<KeyValues* (*)(KeyValuesSystem*, size_t)>(reinterpret_cast<void**>(kvVtbl)[1])(&g_Global_141F105C0, 0x50);
    if (kv)
    {
        ::new (kv) KeyValues;
        kv->m_iKeyName = 0;
        kv->m_nameHigh = 0;
        kv->type = 0;
        kv->escape = 0;
        kv->caseNameHigh = 0;
        kv->sub = nullptr;
        kv->peer = nullptr;
        kv->chain = nullptr;
        kv->strValue = nullptr;
        kv->wstrValue = nullptr;
        kv->ptrValue = nullptr;
        int caseSym = -1;
        void* kvVtbl2 = g_Global_141F105C0.vtable;
        int sym = reinterpret_cast<int (*)(KeyValuesSystem*, int*, const char*, bool)>(reinterpret_cast<void**>(kvVtbl2)[0xa])(&g_Global_141F105C0, &caseSym, name, true);
        kv->m_iKeyName = (static_cast<u32>(caseSym) & 0xffffffu);
        kv->m_nameHigh = static_cast<u8>(sym);
        kv->caseNameHigh = static_cast<u16>(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    return kv;
}

static FORCEINLINE void RegMsg(bool& guard, const char* name, void (*fn)(), int numArgs = 0, int type1 = 0, const char* arg2 = nullptr)
{
    if (!guard)
    {
        guard = true;
        Handler h = { fn, nullptr, 0 };
        ClassMap* map = FindClass_1404D4190(Classes_1404D4770(), "Frame");
        alignas(16) Message msg;
        msg.name = name;
        msg.handler = h;
        msg.numArgs = static_cast<u32>(numArgs);
        msg.paramType = static_cast<u32>(type1);
        msg.arg2 = arg2;
        msg.type1 = 0;
        msg.arg3 = PointerOps::ThroughSimd<void>(nullptr);
        msg.arg4 = nullptr;
        msg.type2 = 0;
        AddMessage_1402227B0(map, &msg);
    }
}

} // namespace

// @decomp va=0x1404a3b70 symbol=Frame_Ctor_1404A3B70 status=cleaned name=vgui::Frame::Frame subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Frame* Frame_Ctor_1404A3B70(Frame* self, void* parent, const char* panelName, bool showTaskbarIcon, bool bPopup)
{
    char trayText[2];
    EditablePanel_Ctor_14049E5B0(self, parent, panelName);
    self->vtable = g_FrameVTable_141377AE8;

    if (!g_ClassReg_1696CC793)
    {
        g_ClassReg_1696CC793 = true;
        ClassMap* map = FindClass_1404D4190(Classes_1404D4770(), "Frame");
        map->name = Frame_GetClassName_1404A2330;
        map->base = FindClass_1404D4190(Classes_1404D4770(), "EditablePanel");
    }
    if (!g_AnimReg_1696CC782)
    {
        g_AnimReg_1696CC782 = true;
        AnimationMap* map = FindAnim_140489AF0(Anims_140489E10(), "Frame");
        map->name = Frame_GetClassName_1404A2330;
        map->base = FindAnim_140489AF0(Anims_140489E10(), "EditablePanel");
    }
    if (!g_VarReg_1696CC774)
    {
        g_VarReg_1696CC774 = true;
        VariableMap* map = FindVar_1404D4540(Vars_1404D4800(), "Frame");
        map->name = Frame_GetClassName_1404A2330;
        map->base = FindVar_1404D4540(Vars_1404D4800(), "EditablePanel");
    }

    RegMsg(g_MsgClose_1696CC76C, "Close", Frame_OnClose_140229290);
    RegMsg(g_MsgCloseModal_1696CC76B, "CloseModal", Frame_OnCloseModal_1404A8198);
    RegMsg(g_MsgMin_1696CC783, "Minimize", Frame_OnMinimize_1404A81BC);
    RegMsg(g_MsgCloseBtn_1696CC790, "CloseFrameButtonPressed", Frame_OnCloseBtn_1404A81C8);
    RegMsg(g_MsgSetTitle_1696CC792, "SetTitle", Frame_OnSetTitle_1404A81A4, 1, 1, "text");
    RegMsg(g_MsgFlash_1696CC76A, "FlashWindow", Frame_OnFlash_1404A81D4);
    RegMsg(g_MsgDlgVars_1696CC781, "DialogVariables", Frame_OnDialogVars_1404A81B0, 1, 7, nullptr);

    self->m_Color2DA.v = 0;
    self->m_Color2E2.v = 0;
    self->m_Color2EA.v = 0;

    if (!g_AnimInsetX_1696CC780)
    {
        g_AnimInsetX_1696CC780 = true;
        AnimationMap* map = FindAnim_140489AF0(Anims_140489E10(), "Frame");
        PanelAnimDesc desc;
        desc.scriptName = "titletextinsetX";
        desc.varName = "m_iTitleTextInsetXOverride";
        desc.typeName = "proportional_int";
        desc.defaultValue = "0";
        desc.isArray = false;
        desc.getClassName = Frame_GetInsetX_1404A2340;
        AddAnimDesc_1404A8040(map, &desc);
    }
    if (!g_AnimInsetY_1696CC768)
    {
        g_AnimInsetY_1696CC768 = true;
        AnimationMap* map = FindAnim_140489AF0(Anims_140489E10(), "Frame");
        PanelAnimDesc desc;
        desc.scriptName = "titletextinsetY";
        desc.varName = "m_iTitleTextInsetYOverride";
        desc.typeName = "proportional_int";
        desc.defaultValue = "0";
        desc.isArray = false;
        desc.getClassName = Frame_GetInsetY_1404A2350;
        AddAnimDesc_1404A8040(map, &desc);
    }

    {
        PanelMgr* mgr = g_Global_14D40B358;
        void* vtbl = mgr->vtable;
        reinterpret_cast<void (*)(PanelMgr*, void*, bool)>(reinterpret_cast<void**>(vtbl)[0x1e])(mgr, GetVPanel(self), false);
    }
    if (bPopup)
        SetFocusFlags_1404C82D0(self, showTaskbarIcon, false);

    self->m_nFlags39D.options = 0;
    self->m_p390 = 0;
    self->m_p2F8 = 0;
    self->m_b39c_0 = 1;
    self->m_b39c_1 = 1;
    self->m_b39c_2 = 0;
    self->m_b39c_3 = 0;
    self->m_b39c_5 = 1;
    self->m_b39c_6 = 0;
    self->m_b39c_7 = 0;
    self->m_p378 = 0;
    self->m_nGripSize = 5;
    self->m_nCornerSize = 5;
    self->m_nCaptionHeight = 0x1c;
    self->m_n398 = 0;
    self->m_n3A8 = 0;
    self->m_n3A0 = 0;

    SetTitle_1404A5E40(self, "#Frame_Untitled", parent == nullptr);
    SetBuildGroup_1404C8F60(self, self->m_pBuildGroup);

    {
        PanelMgr* mgr = g_Global_14D40B358;
        void* vtbl = mgr->vtable;
        reinterpret_cast<void (*)(PanelMgr*, void*, int, int)>(reinterpret_cast<void**>(vtbl)[0x0f])(mgr, GetVPanel(self), 0x80, 0x42);
    }

    {
        void* vtbl = self->m_Sub288.vtable;
        reinterpret_cast<void (*)(SubPanel*, bool)>(reinterpret_cast<void**>(vtbl)[0x0a])(&self->m_Sub288, true);
    }

    Allocator* alloc = g_Global_14D40B538;
    _ReadBarrier();
    self->m_p370 = 0;
    if (!alloc)
    {
        alloc = GetAllocator_140462930();
        g_Global_14D40B538 = alloc;
    }
    GripPanel* topGrip = reinterpret_cast<GripPanel*>(reinterpret_cast<void* (*)(Allocator*, size_t)>(reinterpret_cast<void**>(alloc->vtable)[1])(alloc, 0x2b0));
    if (topGrip)
    {
        Panel_Ctor_1404C1920(topGrip, self, "frame_topGrip");
        topGrip->vtable = g_GripVTable_141378488;
        topGrip->m_pOwner = self;
        topGrip->m_bFlag288 = 0;
        topGrip->m_nDirX = 0;
        topGrip->m_nDirY = static_cast<u32>(-1);
        PointerOps::ThroughCarry(topGrip)->m_n98_2 = 0;
        topGrip->m_nMinSize = 0xa;
        topGrip->m_pFlagsObj[0x78] = 1;
        SetPaintBg_1404CE0C0(topGrip, false);
    }
    else
    {
        topGrip = nullptr;
    }
    Allocator* a1 = g_Global_14D40B538;
    _ReadBarrier();
    self->m_pTopGrip = topGrip;
    GripPanel* bottomGrip = CreateGripWithAlloc(self, "frame_bottomGrip", 0, 1, a1);
    Allocator* a2 = g_Global_14D40B538;
    _ReadBarrier();
    self->m_pBottomGrip = bottomGrip;
    GripPanel* leftGrip = CreateGripWithAlloc(self, "frame_leftGrip", -1, 0, a2);
    Allocator* a3 = g_Global_14D40B538;
    _ReadBarrier();
    self->m_pLeftGrip = leftGrip;
    GripPanel* rightGrip = CreateGripWithAlloc(self, "frame_rightGrip", 1, 0, a3);
    Allocator* a4 = g_Global_14D40B538;
    _ReadBarrier();
    self->m_pRightGrip = rightGrip;
    GripPanel* tlGrip = CreateGripWithAlloc(self, "frame_tlGrip", -1, -1, a4);
    Allocator* a5 = g_Global_14D40B538;
    _ReadBarrier();
    self->m_pTLGrip = tlGrip;
    GripPanel* trGrip = CreateGripWithAlloc(self, "frame_trGrip", 1, -1, a5);
    Allocator* a6 = g_Global_14D40B538;
    _ReadBarrier();
    self->m_pTRGrip = trGrip;
    GripPanel* blGrip = CreateGripWithAlloc(self, "frame_blGrip", -1, 1, a6);
    Allocator* a7 = g_Global_14D40B538;
    _ReadBarrier();
    self->m_pBLGrip = blGrip;
    {
        if (!a7)
        {
            a7 = GetAllocator_140462930();
            g_Global_14D40B538 = a7;
        }
        GripPanel* br = reinterpret_cast<GripPanel*>(reinterpret_cast<void* (*)(Allocator*, size_t)>(reinterpret_cast<void**>(a7->vtable)[1])(a7, 0x2b0));
        if (br)
        {
            Panel_Ctor_1404C1920(br, self, "frame_brGrip");
            br->vtable = g_GripVTable_141378488;
            br->m_pOwner = self;
            br->m_bFlag288 = 0;
            br->m_nDirX = 1;
            br->m_nDirY = 1;
            PointerOps::ThroughCarry(br)->m_n98_2 = 0;
            br->m_nMinSize = 0xa;
            PointerOps::ThroughCarry(br)->m_n98_2 |= 6;
            br->m_pFlagsObj[0x78] = 1;
            SetPaintBg_1404CE0C0(br, false);
        }
        else
        {
            br = nullptr;
        }
        Allocator* a8 = g_Global_14D40B538;
        _ReadBarrier();
        self->m_pBRGrip = br;
        if (!a8)
        {
            a8 = GetAllocator_140462930();
            g_Global_14D40B538 = a8;
        }
        GripPanel* cap = reinterpret_cast<GripPanel*>(reinterpret_cast<void* (*)(Allocator*, size_t)>(reinterpret_cast<void**>(a8->vtable)[1])(a8, 0x2b0));
        if (cap)
        {
            Panel_Ctor_1404C1920(cap, self, "frame_caption");
            cap->vtable = g_GripVTable_141378488;
            cap->m_pOwner = self;
            cap->m_bFlag288 = 0;
            cap->m_nDirX = 0;
            cap->m_nDirY = 0;
            PointerOps::ThroughCarry(cap)->m_n98_2 = 0;
            cap->m_nMinSize = 0xa;
            cap->m_pFlagsObj[0x78] = 1;
            SetPaintBg_1404CE0C0(cap, false);
            cap->vtable = g_CaptionVTable_141376908;
        }
        else
        {
            cap = nullptr;
        }
        assert(cap);
        self->m_pCaption = cap;
        void* vtbl = cap->vtable;
        reinterpret_cast<void (*)(GripPanel*, int)>(reinterpret_cast<void**>(vtbl)[0x220 / 8])(cap, 2);
    }

    {
        void* mem = Allocate(0x498);
        void* btn = mem ? FrameButton_Ctor_1404A3130(mem, self, "frame_minimize", "0") : nullptr;
        self->m_pMinButton = btn;
        assert(btn);
        void* vtbl = *reinterpret_cast<void**>(btn);
        reinterpret_cast<void (*)(void*, Frame*)>(reinterpret_cast<void**>(vtbl)[0x1b0 / 8])(btn, self);
        KeyValues* kv = CreateCommandKV("Minimize");
        void* vtbl2 = *reinterpret_cast<void**>(self->m_pMinButton);
        reinterpret_cast<void (*)(void*, KeyValues*)>(reinterpret_cast<void**>(vtbl2)[0x9d8 / 8])(self->m_pMinButton, kv);
    }

    {
        void* mem = Allocate(0x498);
        void* btn = mem ? FrameButton_Ctor_1404A3130(mem, self, "frame_maximize", "1") : nullptr;
        self->m_pMaxButton = btn;
        assert(btn);
        void* vtbl = *reinterpret_cast<void**>(btn);
        reinterpret_cast<void (*)(void*, bool)>(reinterpret_cast<void**>(vtbl)[0x130 / 8])(btn, false);
    }

    {
        trayText[0] = 'o';
        trayText[1] = '\0';
        void* mem = Allocate(0x498);
        void* btn = mem ? FrameButton_Ctor_1404A3130(mem, self, "frame_mintosystray", trayText) : nullptr;
        self->m_pSysTrayButton = btn;
        assert(btn);
        void* vtbl = *reinterpret_cast<void**>(btn);
        reinterpret_cast<void (*)(void*, const char*)>(reinterpret_cast<void**>(vtbl)[0x9e0 / 8])(btn, "MinimizeToSysTray");
        void* vtbl2 = *reinterpret_cast<void**>(self->m_pSysTrayButton);
        reinterpret_cast<void (*)(void*, bool)>(reinterpret_cast<void**>(vtbl2)[0x130 / 8])(self->m_pSysTrayButton, false);
    }

    {
        void* mem = Allocate(0x498);
        void* btn = mem ? FrameButton_Ctor_1404A3130(mem, self, "frame_close", "r") : nullptr;
        self->m_pCloseButton = btn;
        assert(btn);
        void* vtbl = *reinterpret_cast<void**>(btn);
        reinterpret_cast<void (*)(void*, Frame*)>(reinterpret_cast<void**>(vtbl)[0x1b0 / 8])(btn, self);
        KeyValues* kv = CreateCommandKV("CloseFrameButtonPressed");
        void* vtbl2 = *reinterpret_cast<void**>(self->m_pCloseButton);
        reinterpret_cast<void (*)(void*, KeyValues*)>(reinterpret_cast<void**>(vtbl2)[0x9d8 / 8])(self->m_pCloseButton, kv);
    }

    {
        void* vtbl = g_Global_14D40B3B0->vtable;
        if (!reinterpret_cast<bool (*)(Surface*, int)>(reinterpret_cast<void**>(vtbl)[0x270 / 8])(g_Global_14D40B3B0, 5))
        {
            void* v1 = *reinterpret_cast<void**>(self->m_pMinButton);
            reinterpret_cast<void (*)(void*, bool)>(reinterpret_cast<void**>(v1)[0x130 / 8])(self->m_pMinButton, false);
            void* v2 = *reinterpret_cast<void**>(self->m_pMaxButton);
            reinterpret_cast<void (*)(void*, bool)>(reinterpret_cast<void**>(v2)[0x130 / 8])(self->m_pMaxButton, false);
        }
    }

    if (parent != nullptr)
    {
        void* v1 = *reinterpret_cast<void**>(self->m_pMinButton);
        reinterpret_cast<void (*)(void*, bool)>(reinterpret_cast<void**>(v1)[0x130 / 8])(self->m_pMinButton, false);
        void* v2 = *reinterpret_cast<void**>(self->m_pMaxButton);
        reinterpret_cast<void (*)(void*, bool)>(reinterpret_cast<void**>(v2)[0x130 / 8])(self->m_pMaxButton, false);
    }

    {
        FrameMenuButton* btn = reinterpret_cast<FrameMenuButton*>(Allocate(0x500));
        if (btn)
        {
            MenuButton_Ctor_1404BB600(btn, self, "frame_menu", "");
            btn->vtable = g_SysBtnVTable_141377090;
            if (!g_BtnClass_1696CC775)
            {
                g_BtnClass_1696CC775 = true;
                ClassMap* map = FindClass_1404D4190(Classes_1404D4770(), "FrameSystemButton");
                map->name = FrameSystemButton_GetClassName_1404A3640;
                map->base = FindClass_1404D4190(Classes_1404D4770(), "MenuButton");
            }
            if (!g_BtnAnim_1696CC791)
            {
                g_BtnAnim_1696CC791 = true;
                AnimationMap* map = FindAnim_140489AF0(Anims_140489E10(), "FrameSystemButton");
                map->name = FrameSystemButton_GetClassName_1404A3640;
                map->base = FindAnim_140489AF0(Anims_140489E10(), "MenuButton");
            }
            if (!g_BtnVar_1696CC769)
            {
                g_BtnVar_1696CC769 = true;
                VariableMap* map = FindVar_1404D4540(Vars_1404D4800(), "FrameSystemButton");
                map->name = FrameSystemButton_GetClassName_1404A3640;
                map->base = FindVar_1404D4540(Vars_1404D4800(), "MenuButton");
            }
            btn->m_p4B0 = 0;
            _WriteBarrier();
            btn->m_p4C0 = 0;
            btn->m_p4C8 = 0;
            btn->m_p4D0 = 0;
            btn->m_p4D8 = 0;
            btn->m_p4E0 = 0;
            btn->m_p4E8 = 0;
            btn->m_p4F0 = 0;
            btn->m_p4F8 = 0;
            btn->m_p4A0 = 0;
            btn->m_p4A8 = 0;
            btn->m_b4B8 = 1;
            FrameSysBtn_Init_1404A37A0(btn, false);
            int bit = 1;
            btn->buttonFlags |= (1u << bit);
            btn->m_pFlagsObj[0x78] = 1;
        }
        else
        {
            btn = nullptr;
        }
        assert(btn);
        self->m_pMenuButton = btn;
        void* vtbl = btn->vtable;
        void* menu = Frame_GetSysMenu_1404A7180(self);
        reinterpret_cast<void (*)(FrameMenuButton*, void*)>(reinterpret_cast<void**>(vtbl)[0xa20 / 8])(self->m_pMenuButton, menu);
    }

    Frame_ApplyOverrides_1404A4D60(self);
    LoadColorOverride_140496CA0(self, reinterpret_cast<u8*>(&self->m_Color2EA), "infocus_bgcolor_override");
    LoadColorOverride_140496CA0(self, reinterpret_cast<u8*>(&self->m_Color2EA) + 4, PointerOps::ThroughCarry("outoffocus_bgcolor_override"));
    LoadColorOverride_140496CA0(self, reinterpret_cast<u8*>(&self->m_Color2DA), "titlebarbgcolor_override");
    LoadColorOverride_140496CA0(self, reinterpret_cast<u8*>(&self->m_Color2DA) + 4, PointerOps::ThroughCarry("titlebardisabledbgcolor_override"));
    LoadColorOverride_140496CA0(self, reinterpret_cast<u8*>(&self->m_Color2E2), "titlebarfgcolor_override");
    LoadColorOverride_140496CA0(self, reinterpret_cast<u8*>(&self->m_Color2E2) + 4, PointerOps::ThroughCarry("titlebardisabledfgcolor_override"));

    return self;
}
