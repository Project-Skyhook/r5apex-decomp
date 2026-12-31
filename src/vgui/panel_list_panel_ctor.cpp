// @decomp-ltcg
// @decomp-flags /GA
// @decomp va=0x1404d6400 symbol=PanelListPanel_Ctor_1404D6400 size=1210 subsys=vgui_and_input status=cleaned
// Constructs a vgui::PanelListPanel with vertical scrollbar and embedded container panel.

#include "tier0/platform.h"
#include <cstddef>
#include <intrin.h>
#include "tier0/pointer_bits.h"

namespace PanelListCtor_1404D6400
{

using ClassNameFn = const char* (*)();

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
    PanelMap* base;
    ClassNameFn className;
};

struct KBMap
{
    u8 pad00[0x20];
    KBMap* base;
    ClassNameFn className;
};

struct P3Map
{
    u8 pad00[0x28];
    P3Map* base;
    u8 pad30[0x40];
    ClassNameFn className;
};

struct MemAlloc { void** vtable; };
struct IPanelSys { void** vtable; };
struct ISchemeMgr { void** vtable; };
struct ChildPanel { void** vtable; };

#pragma pack(push, 4)
struct PanelListPanel
{
    void** vtable;              // +0x000
    u8 pad008[0x90];
    u32 m_nFlags;               // +0x098
    u8 pad09c[0x68];
    s32 m_iScheme;              // +0x104
    u8 pad108[0x178];
    u64 m_q280;                 // +0x280
    u64 m_q288;                 // +0x288
    u64 m_q290;                 // +0x290
    s64 m_q298;                 // +0x298
    s32 m_i2a0;                 // +0x2a0
    u64 m_q2a4;                 // +0x2a4
    s32 m_i2ac;                 // +0x2ac
    u64 m_q2b0;                 // +0x2b0
    u64 m_q2b8;                 // +0x2b8
    u64 m_q2c0;                 // +0x2c0
    u64 m_q2c8;                 // +0x2c8
    s32 m_i2d0;                 // +0x2d0
    u32 pad2d4;                 // +0x2d4
    ChildPanel* m_pVScroll;     // +0x2d8
    ChildPanel* m_pEmbedded;    // +0x2e0
    s64 m_q2e8;                 // +0x2e8
    s32 m_i2f0;                 // +0x2f0
    s32 m_i2f4;                 // +0x2f4
    s32 m_i2f8;                 // +0x2f8
    s32 m_i2fc;                 // +0x2fc
    u8 m_b300;                  // +0x300
    u8 m_b301;                  // +0x301
    u8 m_b302;                  // +0x302
    u8 pad303;
};
#pragma pack(pop)
static_assert(offsetof(PanelListPanel, m_pVScroll) == 0x2d8, "m_pVScroll");
static_assert(offsetof(PanelListPanel, m_b302) == 0x302, "m_b302");

extern "C" MemAlloc* g_pMemAlloc_14D40B538;
extern "C" MemAlloc* CreateMemAlloc_140462930();
extern "C" IPanelSys* g_pPanels_14D40B358;
extern "C" ISchemeMgr* g_pScheme_14D40B3A8;

extern "C" void Panel_Ctor_1404C1920(PanelListPanel* self, void* parent, const char* name);
extern "C" ChildPanel* ScrollBar_Ctor_1404E39A0(ChildPanel* sb, PanelListPanel* parent, const char* name, bool vertical);
extern "C" ChildPanel* EditablePanel_Ctor_14049E5B0(ChildPanel* p, PanelListPanel* parent, const char* name);

extern "C" void* g_vtbl_PanelListPanel_141383758[];
extern "C" const char* PanelListPanel_ClassName_1404D63F0();

extern "C" void* GetPanelMapMgr_1404D4770();
extern "C" PanelMap* PanelMap_FindOrCreate_1404D4190(void*, const char*);
extern "C" void* GetKBMapMgr_140489E10();
extern "C" KBMap* KBMap_FindOrCreate_140489AF0(void*, const char*);
extern "C" void* GetP3MapMgr_1404D4800();
extern "C" P3Map* P3Map_FindOrCreate_1404D4540(void*, const char*);
extern "C" void PanelMap_AddMsg_1402227B0(PanelMap* map, const MsgMapItem* item);

extern "C" void PLP_Msg_ScrollBarSliderMoved_1404D7984();

extern "C" u8 g_init_map_1696CC9D8;
extern "C" u8 g_init_kbmap_1696CC9C9;
extern "C" u8 g_init_p3map_1696CC9B4;
extern "C" u8 g_msg_ScrollBarSliderMoved_1696CC9C8;

static FORCEINLINE void RegisterMsg1(u8& guard, const char* name, void (*fn)(), s32 p1Type, const char* p1Name)
{
    if (!guard)
    {
        guard = 1;
        Handler h = { fn, 0, 0, 0 };
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "PanelListPanel");
        alignas(16) MsgMapItem item;
        item.name = name;
        item.handler = h;
        item.numParams = 1;
        item.param1Type = p1Type;
        item.param1Name = p1Name;
        item.param2Type = 0;
        item.param2Name = nullptr;
        item.index1 = 0;
        item.index2 = 0;
        item.flags = 0;
        PanelMap_AddMsg_1402227B0(m, &item);
    }
}

static FORCEINLINE MemAlloc* GetAlloc()
{
    MemAlloc* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = CreateMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = a;
    }
    return a;
}

static FORCEINLINE s32 GetProportionalScaled(PanelListPanel* self, s32 val)
{
    using FnGetParent = void* (*)(PanelListPanel*);
    using FnSetPtr = void (*)(IPanelSys*, void*);
    using FnGetScheme = s32 (*)(ISchemeMgr*);
    using FnGetProportional = s32 (*)(ISchemeMgr*, s32, s32);

    s32 scheme = self->m_iScheme;
    ISchemeMgr* schemeMgr = g_pScheme_14D40B3A8;
    if (!scheme)
    {
        if (reinterpret_cast<FnGetParent>(self->vtable[0x178 / 8])(self))
        {
            IPanelSys* panels = g_pPanels_14D40B358;
            scheme = reinterpret_cast<s32 (*)(IPanelSys*, void*)>(panels->vtable[0x180 / 8])(
                panels, reinterpret_cast<FnGetParent>(self->vtable[0x178 / 8])(self));
        }
        else
        {
            scheme = reinterpret_cast<FnGetScheme>(g_pScheme_14D40B3A8->vtable[0x20 / 8])(g_pScheme_14D40B3A8);
        }
    }
    return reinterpret_cast<FnGetProportional>(schemeMgr->vtable[0x78 / 8])(schemeMgr, scheme, val);
}

} // namespace PanelListCtor_1404D6400

extern "C" DECOMP_NOINLINE PanelListCtor_1404D6400::PanelListPanel* PanelListPanel_Ctor_1404D6400(
    PanelListCtor_1404D6400::PanelListPanel* self,
    void* parent)
{
    using namespace PanelListCtor_1404D6400;
    using FnAlloc = void* (*)(MemAlloc*, size_t);
    using FnGetVPanel = void* (*)(void*);
    using FnSetPos = void (*)(IPanelSys*, void*, s32, s32);
    using FnSetBool = void (*)(ChildPanel*, bool);
    using FnSetTarget = void (*)(ChildPanel*, PanelListPanel*);
    using FnSetInt = void (*)(ChildPanel*, s32);

    Panel_Ctor_1404C1920(self, parent, "BuildModeControls");
    self->vtable = static_cast<void**>(g_vtbl_PanelListPanel_141383758);
    if (!g_init_map_1696CC9D8)
    {
        g_init_map_1696CC9D8 = 1;
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "PanelListPanel");
        m->className = PanelListPanel_ClassName_1404D63F0;
        m->base = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "Panel");
    }
    if (!g_init_kbmap_1696CC9C9)
    {
        g_init_kbmap_1696CC9C9 = 1;
        KBMap* m = KBMap_FindOrCreate_140489AF0(GetKBMapMgr_140489E10(), "PanelListPanel");
        m->className = PanelListPanel_ClassName_1404D63F0;
        m->base = KBMap_FindOrCreate_140489AF0(GetKBMapMgr_140489E10(), "Panel");
    }
    if (!g_init_p3map_1696CC9B4)
    {
        g_init_p3map_1696CC9B4 = 1;
        P3Map* m = P3Map_FindOrCreate_1404D4540(GetP3MapMgr_1404D4800(), "PanelListPanel");
        m->className = PanelListPanel_ClassName_1404D63F0;
        m->base = P3Map_FindOrCreate_1404D4540(GetP3MapMgr_1404D4800(), "Panel");
    }
    RegisterMsg1(g_msg_ScrollBarSliderMoved_1696CC9C8, "ScrollBarSliderMoved", PLP_Msg_ScrollBarSliderMoved_1404D7984, 2, "position");

    PointerOps::ThroughSimd(self)->m_q280 = 0;
    self->m_q288 = 0;
    self->m_q290 = 0;
    self->m_i2ac = -1;
    self->m_q2b0 = PointerOps::ThroughCarry(self)->m_q280;
    self->m_q298 = -1;
    self->m_i2a0 = -1;
    self->m_q2a4 = 0;
    self->m_q2b8 = 0;
    self->m_q2c0 = 0;
    self->m_q2c8 = 0;
    self->m_i2d0 = 0;
    PointerOps::ThroughCarry(self)->m_q2e8 = -1;

    IPanelSys* panels = g_pPanels_14D40B358;
    reinterpret_cast<FnSetPos>(panels->vtable[0x10 / 8])(
        panels, reinterpret_cast<FnGetVPanel>(PointerOps::ThroughSimd(self)->vtable[0])(self), 0, 0);

    panels = g_pPanels_14D40B358;
    reinterpret_cast<FnSetPos>(panels->vtable[0x58 / 8])(
        panels, reinterpret_cast<FnGetVPanel>(self->vtable[0])(self), 100, 100);

    {
        MemAlloc* a = GetAlloc();
        ChildPanel* p = static_cast<ChildPanel*>(reinterpret_cast<FnAlloc>(a->vtable[1])(a, 0x2c8));
        p = p ? ScrollBar_Ctor_1404E39A0(p, self, "PanelListPanelVScroll", true) : nullptr;
        self->m_pVScroll = p;
        reinterpret_cast<FnSetBool>(p->vtable[0x130 / 8])(p, false);
        reinterpret_cast<FnSetTarget>(self->m_pVScroll->vtable[0x1b0 / 8])(self->m_pVScroll, self);
    }

    {
        MemAlloc* a = GetAlloc();
        ChildPanel* p = static_cast<ChildPanel*>(reinterpret_cast<FnAlloc>(a->vtable[1])(a, 0x2d0));
        p = p ? EditablePanel_Ctor_14049E5B0(p, self, "PanelListEmbedded") : nullptr;
        self->m_pEmbedded = p;
        panels = g_pPanels_14D40B358;
        reinterpret_cast<FnSetPos>(panels->vtable[0x10 / 8])(
            panels, reinterpret_cast<FnGetVPanel>(p->vtable[0])(p), 0, 0);
        panels = g_pPanels_14D40B358;
        reinterpret_cast<FnSetPos>(panels->vtable[0x58 / 8])(
            panels, reinterpret_cast<FnGetVPanel>(p->vtable[0])(p), 20, 20);
        reinterpret_cast<FnSetInt>(self->m_pEmbedded->vtable[0x268 / 8])(self->m_pEmbedded, 0);
        reinterpret_cast<FnSetInt>(self->m_pEmbedded->vtable[0x260 / 8])(self->m_pEmbedded, 0);
    }

    u8 isProp = static_cast<u8>((self->m_nFlags >> 12) & 1u);
    self->m_i2f0 = 100;
    self->m_i2f4 = 1;
    self->m_b300 = 1;
    self->m_b301 = 1;
    self->m_b302 = 1;

    if (isProp)
    {
        self->m_i2f8 = GetProportionalScaled(self, 24);
        self->m_i2fc = GetProportionalScaled(self, 5);
    }
    else
    {
        self->m_i2f8 = 24;
        self->m_i2fc = 5;
    }

    return self;
}
