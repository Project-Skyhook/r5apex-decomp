#include <intrin.h>
#include "tier0/pointer_bits.h"
// Source Engine: CRenderTextureEditor::CRenderTextureEditor

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t bytes) = 0;
};

struct MessageMap
{
    u8          pad0[0x28];
    MessageMap* base;       // +0x28
    void*       factory;    // +0x30
};

struct AnimationMap
{
    u8            pad0[0x20];
    AnimationMap* base;     // +0x20
    void*         factory;  // +0x28
};

struct VariableMap
{
    u8           pad0[0x28];
    VariableMap* base;      // +0x28
    u8           pad30[0x40];
    void*        factory;   // +0x70
};

struct PanelMethod
{
    void* callback;
    int   adjustment;
    int   vbptrOffset;
    int   vbaseOffset;
};

struct MessageMapItem_t
{
    const char* name;
    int         id;
    PanelMethod method;
    int         count;
    int         type1;
    const char* key1;
    int         type2;
    const char* key2;
    int         index1, index2, flags;
};

struct ISurface
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0;
    virtual void Slot92() = 0; virtual void Slot93() = 0; virtual void Slot94() = 0; virtual void Slot95() = 0;
    virtual void Slot96() = 0; virtual void Slot97() = 0; virtual void Slot98() = 0; virtual void Slot99() = 0;
    virtual void Slot100() = 0; virtual void Slot101() = 0; virtual void Slot102() = 0; virtual void Slot103() = 0;
    virtual void Slot104() = 0; virtual void Slot105() = 0; virtual void Slot106() = 0; virtual void Slot107() = 0;
    virtual void Slot108() = 0; virtual void Slot109() = 0; virtual void Slot110() = 0; virtual void Slot111() = 0;
    virtual void SetPanelVisible(u64 vpanel, bool state) = 0; // +0x380 (slot 112)
};

struct CRenderTextureEditor
{
    void* vtable;               // +0x00
    u8    pad08[0x3ac];
    u32   m_Field3B4;           // +0x3b4
    void* m_pMaterials;         // +0x3b8
    void* m_pExploreBtn;        // +0x3c0
    void* m_pReloadBtn;         // +0x3c8
    void* m_pCopyTxtBtn;        // +0x3d0
    void* m_pCopyImgBtn;        // +0x3d8
    void* m_pSizeMinusBtn;      // +0x3e0
    void* m_pSizePlusBtn;       // +0x3e8
    void* m_pExcludeCheck;      // +0x3f0
    void* m_pFlashBtn;          // +0x3f8
    u64   m_Field400;           // +0x400
    u64   m_Field408;           // +0x408
    u64   m_Field410;           // +0x410
    u64   m_Field418;           // +0x418
    u64   m_Field420;           // +0x420
    u64   m_Field428;           // +0x428
    u8    m_Field430;           // +0x430
    u8    m_Field431;           // +0x431
    u8    pad432[2];
    u32   m_Field434;           // +0x434
    u64   m_Field438;           // +0x438
    u64   m_Field440;           // +0x440
    void* m_pCallback0;         // +0x448
    void* m_pCallback1;         // +0x450
    u32   m_Flags458;           // +0x458
    u32   pad45c;
    u64   m_Field460;           // +0x460
    u64   m_Field468;           // +0x468
    u64   m_Field470;           // +0x470
    u32   m_Field478;           // +0x478
    u32   pad47c;
    u32   m_Field480;           // +0x480
};

extern "C" void         sub_1402227B0(MessageMap* map, MessageMapItem_t* item);
extern "C" IMemAlloc*   sub_140462930();
extern "C" AnimationMap* sub_140489AF0(void* mgr, const char* name);
extern "C" void*        sub_140489E10();
extern "C" void*        sub_140496FF0(void* self, void* parent, const char* name, const char* text, void* target, const char* cmd);
extern "C" void*        sub_14049A740(void* self, void* parent, const char* name, const char* text);
extern "C" void*        sub_1404A3B70(void* self, void* parent, const char* name, bool showTaskbar, bool popup);
extern "C" void         sub_1404C9710(void* panel);
extern "C" MessageMap*  sub_1404D4190(void* mgr, const char* name);
extern "C" VariableMap* sub_1404D4540(void* mgr, const char* name);
extern "C" void*        sub_1404D4770();
extern "C" void*        sub_1404D4800();
extern "C" void*        sub_1404EF2C0(void* self, void* parent, const char* name);

extern "C" u8 g_Global_1401F9930[];
extern "C" u8 g_Global_1402C5410[];
extern "C" u8 g_Global_1402C58B0[];
extern "C" u8 g_Global_1402CF9E8[];
extern "C" u8 g_Global_14047F000[];
extern "C" u8 g_Global_141340B80[];
extern "C" u8 g_Global_141341CF8[];
extern "C" ISurface*  g_Global_14D40B3B0;
extern "C" IMemAlloc* g_Global_14D40B538;
static bool g_Global_1696A9E08;
static bool g_Global_1696A9E09;
static bool g_Global_1696A9E1A;
static bool g_Global_1696A9E29;
static bool g_Global_1696A9E2C;
static bool g_Global_1696A9E2D;
static bool g_Global_1696A9E31;

static FORCEINLINE void* TxEdAlloc(size_t size)
{
    if (!g_Global_14D40B538)
        g_Global_14D40B538 = sub_140462930();
    return g_Global_14D40B538->Alloc(size);
}

template <typename R>
static FORCEINLINE R CallV0(void* p, size_t off)
{
    typedef R (*Fn)(void*);
    return (*(Fn*)((u8*)(*(void**)p) + off))(p);
}
template <typename A1>
static FORCEINLINE void CallV1(void* p, size_t off, A1 a1)
{
    typedef void (*Fn)(void*, A1);
    (*(Fn*)((u8*)(*(void**)p) + off))(p, a1);
}

static FORCEINLINE void RegisterChildPanel(void* panel)
{
    sub_1404C9710(panel);
    ISurface* surf = g_Global_14D40B3B0; void* svt = *reinterpret_cast<void**>(surf); reinterpret_cast<void (*)(ISurface*, u64, bool)>(reinterpret_cast<void**>(svt)[0x380/8])(surf, CallV0<u64>(panel, 0), true);
}

// @decomp va=0x1402c5910 symbol=Func_1402C5910 status=cleaned name=CRenderTextureEditor::CRenderTextureEditor subsys=network
extern "C" DECOMP_NOINLINE CRenderTextureEditor* Func_1402C5910(CRenderTextureEditor* self, void* parent)
{
    sub_1404A3B70(self, parent, "TxEdt", true, true);
    self->vtable = g_Global_141340B80;

    if (!g_Global_1696A9E08)
    {
        g_Global_1696A9E08 = 1;
        MessageMap* map = sub_1404D4190(sub_1404D4770(), "CRenderTextureEditor");
        map->factory = g_Global_1402C58B0;
        map->base = sub_1404D4190(sub_1404D4770(), "vgui::Frame");
    }
    if (!g_Global_1696A9E1A)
    {
        g_Global_1696A9E1A = 1;
        AnimationMap* map = sub_140489AF0(sub_140489E10(), "CRenderTextureEditor");
        map->factory = g_Global_1402C58B0;
        map->base = sub_140489AF0(sub_140489E10(), "vgui::Frame");
    }
    if (!g_Global_1696A9E2D)
    {
        g_Global_1696A9E2D = 1;
        VariableMap* map = sub_1404D4540(sub_1404D4800(), "CRenderTextureEditor");
        map->factory = g_Global_1402C58B0;
        map->base = sub_1404D4540(sub_1404D4800(), "vgui::Frame");
    }

    void* cb0 = PointerOps::ThroughCarry(g_Global_1401F9930);
    self->m_Field3B4 = 0;
    self->m_Field400 = 0;
    self->m_Field408 = 0;
    self->m_Field410 = 0;
    self->m_Field418 = 0;
    _ReadBarrier();
    self->m_Field430 = 0;
    self->m_Field431 = 1;
    _ReadBarrier();
    self->m_Flags458 &= ~3;
    self->m_pCallback0 = cb0;
    self->m_pCallback1 = g_Global_14047F000;
    IMemAlloc* alloc = g_Global_14D40B538;
    self->m_Field420 = 0;
    self->m_Field428 = 0;
    self->m_Field434 = 0;
    self->m_Field440 = 0;
    self->m_Field438 = 0;
    self->m_Field460 = 0;
    self->m_Field468 = 0;
    self->m_Field470 = 0;
    self->m_Field478 = 0;
    self->m_Field480 = 0;
    if (!alloc) { alloc = sub_140462930(); g_Global_14D40B538 = alloc; }
    void* matEntry = alloc->Alloc(0x770);
    if (matEntry)
    {
        sub_1404EF2C0(matEntry, self, "Materials");
        *(void**)matEntry = g_Global_141341CF8;
        if (!g_Global_1696A9E09)
        {
            g_Global_1696A9E09 = 1;
            MessageMap* map = sub_1404D4190(sub_1404D4770(), "CVmtTextEntry");
            map->factory = g_Global_1402C5410;
            map->base = sub_1404D4190(sub_1404D4770(), "vgui::TextEntry");
        }
        if (!g_Global_1696A9E29)
        {
            g_Global_1696A9E29 = 1;
            AnimationMap* map = sub_140489AF0(sub_140489E10(), "CVmtTextEntry");
            map->factory = g_Global_1402C5410;
            map->base = sub_140489AF0(sub_140489E10(), "vgui::TextEntry");
        }
        if (!g_Global_1696A9E31)
        {
            g_Global_1696A9E31 = 1;
            VariableMap* map = sub_1404D4540(sub_1404D4800(), "CVmtTextEntry");
            map->factory = g_Global_1402C5410;
            map->base = sub_1404D4540(sub_1404D4800(), "vgui::TextEntry");
        }
        if (!g_Global_1696A9E2C)
        {
            g_Global_1696A9E2C = 1;
            PanelMethod raw = { g_Global_1402CF9E8, 0, 0, 0 };
            MessageMap* map = sub_1404D4190(sub_1404D4770(), "CVmtTextEntry");
            alignas(16) MessageMapItem_t item;
            item.name = "DoOpenVmtSelected";
            item.method = raw;
            item.count = 0;
            item.type1 = 0;
            item.key1 = nullptr;
            item.type2 = 0;
            item.key2 = nullptr;
            item.index1 = 0;
            item.index2 = 0;
            item.flags = 0;
            sub_1402227B0(map, &item);
        }
    }
    else
        matEntry = nullptr;
    RegisterChildPanel(matEntry);
    self->m_pMaterials = matEntry;
    CallV1<bool>(matEntry, 0x910, true);
    CallV1<bool>(self->m_pMaterials, 0x8e8, false);
    CallV1<bool>(self->m_pMaterials, 0x1f0, false);
    CallV1<bool>(self->m_pMaterials, 0x920, true);
    CallV1<bool>(self->m_pMaterials, 0x130, true);

    void* exploreBtn = TxEdAlloc(0x468);
    exploreBtn = exploreBtn ? sub_140496FF0(exploreBtn, self, "Explore", "Open", self, "Explore") : nullptr;
    RegisterChildPanel(exploreBtn);
    self->m_pExploreBtn = exploreBtn;
    CallV1<bool>(exploreBtn, 0x130, true);

    void* reloadBtn = TxEdAlloc(0x468);
    reloadBtn = reloadBtn ? sub_140496FF0(reloadBtn, self, "Reload", "Reload", self, "Reload") : nullptr;
    RegisterChildPanel(reloadBtn);
    self->m_pReloadBtn = reloadBtn;
    CallV1<bool>(reloadBtn, 0x130, true);

    void* copyTxtBtn = TxEdAlloc(0x468);
    copyTxtBtn = copyTxtBtn ? sub_140496FF0(copyTxtBtn, self, "CopyTxt", "Copy Text", self, "CopyTxt") : nullptr;
    RegisterChildPanel(copyTxtBtn);
    self->m_pCopyTxtBtn = copyTxtBtn;
    CallV1<bool>(copyTxtBtn, 0x130, true);

    void* copyImgBtn = TxEdAlloc(0x468);
    copyImgBtn = copyImgBtn ? sub_140496FF0(copyImgBtn, self, "CopyImg", "Copy Image", self, "CopyImg") : nullptr;
    RegisterChildPanel(copyImgBtn);
    self->m_pCopyImgBtn = copyImgBtn;
    CallV1<bool>(copyImgBtn, 0x130, true);

    void* flashBtn = TxEdAlloc(0x468);
    flashBtn = flashBtn ? sub_140496FF0(flashBtn, self, "FlashBtn", "Flash in Game", self, "FlashBtn") : nullptr;
    RegisterChildPanel(flashBtn);
    self->m_pFlashBtn = flashBtn;
    CallV1<bool>(flashBtn, 0x130, true);

    void* sizeMinusBtn = TxEdAlloc(0x468);
    sizeMinusBtn = sizeMinusBtn ? sub_140496FF0(sizeMinusBtn, self, "--", "--", self, "size-") : nullptr;
    RegisterChildPanel(sizeMinusBtn);
    IMemAlloc* alloc2 = g_Global_14D40B538;
    _ReadBarrier();
    self->m_pSizeMinusBtn = sizeMinusBtn;
    if (!alloc2) { alloc2 = sub_140462930(); g_Global_14D40B538 = alloc2; }
    void* sizePlusBtn = alloc2->Alloc(0x468);
    sizePlusBtn = sizePlusBtn ? sub_140496FF0(sizePlusBtn, self, "+", "+", self, "size+") : nullptr;
    RegisterChildPanel(sizePlusBtn);
    IMemAlloc* alloc3 = g_Global_14D40B538;
    _ReadBarrier();
    self->m_pSizePlusBtn = sizePlusBtn;
    if (!alloc3) { alloc3 = sub_140462930(); g_Global_14D40B538 = alloc3; }
    void* excludeCheck = alloc3->Alloc(0x490);
    excludeCheck = excludeCheck ? sub_14049A740(excludeCheck, self, "Exclude", "Exclude") : nullptr;
    RegisterChildPanel(excludeCheck);
    self->m_pExcludeCheck = excludeCheck;
    CallV1<void*>(excludeCheck, 0x1b0, self);
    CallV1<const char*>(self->m_pExcludeCheck, 0x9e0, "Exclude");

    return self;
}
