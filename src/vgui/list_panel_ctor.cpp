// @decomp-flags /GA
// @decomp va=0x1404aed40 symbol=ListPanel_Ctor_1404AED40 size=2190 subsys=vgui_and_input status=cleaned
// Constructs a vgui::ListPanel, registers its message handlers, and allocates child controls.

#include "tier0/platform.h"
#include <cstddef>
#include <intrin.h>
#include <new>
#include "tier0/pointer_bits.h"

namespace ListPanelCtor_1404AED40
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
struct IVGui { void** vtable; };
struct ChildPanel { void** vtable; };

struct Vec20
{
    u64 f00;
    u64 f08;
    u64 f10;
    u32 f18;
    u32 pad1c;
};

struct Sym
{
    u16 id;
    FORCEINLINE Sym() : id(0xffffu) {}
};

struct Flags384
{
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
};

#pragma pack(push, 2)
struct ListPanel
{
    void** vtable;              // +0x000
    u8 pad008[0x280];
    u64 m_q288;                 // +0x288
    u64 m_q290;                 // +0x290
    u64 m_q298;                 // +0x298
    Sym m_w2a0;                 // +0x2a0
    u32 m_d2a2;                 // +0x2a2
    u16 pad2a6;                 // +0x2a6
    u64 m_q2a8;                 // +0x2a8
    Vec20 m_vec2b0;             // +0x2b0
    Vec20 m_vec2d0;             // +0x2d0
    s32 m_i2f0;                 // +0x2f0
    s32 m_i2f4;                 // +0x2f4
    u64 m_q2f8;                 // +0x2f8
    u64 m_q300;                 // +0x300
    u64 m_q308;                 // +0x308
    s64 m_q310;                 // +0x310
    s32 m_i318;                 // +0x318
    u64 m_q31c;                 // +0x31c
    s32 m_i324;                 // +0x324
    u64 m_q328;                 // +0x328
    Vec20 m_vec330;             // +0x330
    s64 m_q350;                 // +0x350
    ChildPanel* m_pTextEntry;   // +0x358
    ChildPanel* m_pListImage;   // +0x360
    ChildPanel* m_pEmptyLabel;  // +0x368
    ChildPanel* m_pHScroll;     // +0x370
    ChildPanel* m_pVScroll;     // +0x378
    s32 m_i380;                 // +0x380
    Flags384 m_b384;            // +0x384
    u8 m_b385;                  // +0x385
    u16 pad386;                 // +0x386
    s32 m_i388;                 // +0x388
    s32 m_i38c;                 // +0x38c
    Vec20 m_vec390;             // +0x390
    s32 m_i3b0;                 // +0x3b0
    s32 m_i3b4;                 // +0x3b4
    u64 m_q3b8;                 // +0x3b8
    u8 m_b3c0;                  // +0x3c0
    u8 pad3c1[0x03];            // +0x3c1
    u64 m_q3c4;                 // +0x3c4
    u64 m_q3cc;                 // +0x3cc
    u8 pad3d4[0x08];            // +0x3d4
    u64 m_q3dc;                 // +0x3dc
    u64 m_q3e4;                 // +0x3e4
    u64 m_q3ec;                 // +0x3ec
    u32 pad3f4;                 // +0x3f4
    u64 m_q3f8;                 // +0x3f8
    ChildPanel* m_pEditEntry;   // +0x400
    s64 m_q408;                 // +0x408
    u64 m_q410;                 // +0x410
    u64 m_q418;                 // +0x418
};
#pragma pack(pop)
static_assert(offsetof(ListPanel, m_q2f8) == 0x2f8, "m_q2f8");
static_assert(offsetof(ListPanel, m_pHScroll) == 0x370, "m_pHScroll");
static_assert(offsetof(ListPanel, m_b384) == 0x384, "m_b384");
static_assert(offsetof(ListPanel, m_q3dc) == 0x3dc, "m_q3dc");
static_assert(offsetof(ListPanel, m_pEditEntry) == 0x400, "m_pEditEntry");
static_assert(offsetof(ListPanel, m_q418) == 0x418, "m_q418");

extern "C" MemAlloc* g_pMemAlloc_14D40B538;
extern "C" MemAlloc* CreateMemAlloc_140462930();
extern "C" IVGui* g_pVGui_14D40B3B0;

extern "C" void Panel_Ctor_1404C1920(ListPanel* self, void* parent, const char* name);
extern "C" ChildPanel* ScrollBar_Ctor_1404E39A0(ChildPanel* sb, ListPanel* parent, const char* name, bool vertical);
extern "C" ChildPanel* Label_Ctor_1404AAA00(ChildPanel* lbl, ListPanel* parent, const char* name, const char* text);
extern "C" ChildPanel* TextEntry_Ctor_1404FE4C0(ChildPanel* te, const char* text);
extern "C" ChildPanel* ImagePanel_Ctor_1404A9110(ChildPanel* img, void* parent, const char* name);
extern "C" void SetAutoDelete_1404C9710(ChildPanel* p);

extern "C" void* g_vtbl_ListPanel_14137D0D0[];
extern "C" const char* ListPanel_ClassName_1404AE4F0();

extern "C" void* GetPanelMapMgr_1404D4770();
extern "C" PanelMap* PanelMap_FindOrCreate_1404D4190(void*, const char*);
extern "C" void* GetKBMapMgr_140489E10();
extern "C" KBMap* KBMap_FindOrCreate_140489AF0(void*, const char*);
extern "C" void* GetP3MapMgr_1404D4800();
extern "C" P3Map* P3Map_FindOrCreate_1404D4540(void*, const char*);
extern "C" void PanelMap_AddMsg_1402227B0(PanelMap* map, const MsgMapItem* item);

extern "C" void LP_Msg_ResizeColumnToContents_1404A81C8();
extern "C" void LP_Msg_ScrollBarSliderMoved_14049A32C();
extern "C" void LP_Msg_ColumnResized_1404A81A4();
extern "C" void LP_Msg_SetSortColumn_1404A81D4();
extern "C" void LP_Msg_OpenColumnChoiceMenu_1404A81B0();
extern "C" void LP_Msg_ToggleColumnVisible_1402A1790();

extern "C" u8 g_init_map_1696CC818;
extern "C" u8 g_init_kbmap_1696CC852;
extern "C" u8 g_init_p3map_1696CC849;
extern "C" u8 g_msg_ResizeColumnToContents_1696CC850;
extern "C" u8 g_msg_ScrollBarSliderMoved_1696CC858;
extern "C" u8 g_msg_ColumnResized_1696CC840;
extern "C" u8 g_msg_SetSortColumn_1696CC848;
extern "C" u8 g_msg_OpenColumnChoiceMenu_1696CC853;
extern "C" u8 g_msg_ToggleColumnVisible_1696CC851;

static FORCEINLINE void RegisterMsg0(u8& guard, const char* name, void (*fn)())
{
    if (!guard)
    {
        guard = 1;
        Handler h = { fn, 0, 0, 0 };
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "ListPanel");
        alignas(16) MsgMapItem item;
        item.name = name;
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
}

static FORCEINLINE void RegisterMsg1(u8& guard, const char* name, void (*fn)(), s32 p1Type, const char* p1Name)
{
    if (!guard)
    {
        guard = 1;
        Handler h = { fn, 0, 0, 0 };
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "ListPanel");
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

static FORCEINLINE void RegisterMsg2(u8& guard, const char* name, void (*fn)(), s32 p1Type, const char* p1Name, s32 p2Type, const char* p2Name)
{
    if (!guard)
    {
        guard = 1;
        Handler h = { fn, 0, 0, 0 };
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "ListPanel");
        alignas(16) MsgMapItem item;
        item.name = name;
        item.handler = h;
        item.numParams = 2;
        item.param1Type = p1Type;
        item.param1Name = p1Name;
        item.param2Type = p2Type;
        item.param2Name = p2Name;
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

} // namespace ListPanelCtor_1404AED40

extern "C" DECOMP_NOINLINE ListPanelCtor_1404AED40::ListPanel* ListPanel_Ctor_1404AED40(
    ListPanelCtor_1404AED40::ListPanel* self,
    void* parent,
    const char* name)
{
    using namespace ListPanelCtor_1404AED40;
    using FnAlloc = void* (*)(MemAlloc*, size_t);
    using FnGetVPanel = void* (*)(ChildPanel*);
    using FnMarkDel = void (*)(IVGui*, void*, bool);
    using FnSetTarget = void (*)(ChildPanel*, ListPanel*);
    using FnSetBool = void (*)(ChildPanel*, bool);
    using FnSetInt = void (*)(ChildPanel*, s32);

    Panel_Ctor_1404C1920(self, parent, name);
    void* vt = g_vtbl_ListPanel_14137D0D0;
    if (!g_init_map_1696CC818)
    {
        self->vtable = static_cast<void**>(vt);
        g_init_map_1696CC818 = 1;
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "ListPanel");
        m->className = ListPanel_ClassName_1404AE4F0;
        m->base = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "Panel");
    }
    else
    {
        self->vtable = static_cast<void**>(vt);
    }
    if (!g_init_kbmap_1696CC852)
    {
        g_init_kbmap_1696CC852 = 1;
        KBMap* m = KBMap_FindOrCreate_140489AF0(GetKBMapMgr_140489E10(), "ListPanel");
        m->className = ListPanel_ClassName_1404AE4F0;
        m->base = KBMap_FindOrCreate_140489AF0(GetKBMapMgr_140489E10(), "Panel");
    }
    if (!g_init_p3map_1696CC849)
    {
        g_init_p3map_1696CC849 = 1;
        P3Map* m = P3Map_FindOrCreate_1404D4540(GetP3MapMgr_1404D4800(), "ListPanel");
        m->className = ListPanel_ClassName_1404AE4F0;
        m->base = P3Map_FindOrCreate_1404D4540(GetP3MapMgr_1404D4800(), "Panel");
    }

    RegisterMsg1(g_msg_ResizeColumnToContents_1696CC850, "ResizeColumnToContents", LP_Msg_ResizeColumnToContents_1404A81C8, 2, "column");
    RegisterMsg0(g_msg_ScrollBarSliderMoved_1696CC858, "ScrollBarSliderMoved", LP_Msg_ScrollBarSliderMoved_14049A32C);
    RegisterMsg2(g_msg_ColumnResized_1696CC840, "ColumnResized", LP_Msg_ColumnResized_1404A81A4, 2, "column", 2, "delta");
    RegisterMsg1(g_msg_SetSortColumn_1696CC848, "SetSortColumn", LP_Msg_SetSortColumn_1404A81D4, 2, "column");
    RegisterMsg0(g_msg_OpenColumnChoiceMenu_1696CC853, "OpenColumnChoiceMenu", LP_Msg_OpenColumnChoiceMenu_1404A81B0);
    RegisterMsg1(g_msg_ToggleColumnVisible_1696CC851, "ToggleColumnVisible", LP_Msg_ToggleColumnVisible_1402A1790, 2, "col");

    self->m_q288 = 0;
    self->m_q290 = 0;
    self->m_q298 = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x2a2) = 0xff0000ffu;
    _ReadBarrier();
    reinterpret_cast<u8*>(self)[0x2a0] = 0xff;
    reinterpret_cast<u8*>(self)[0x2a1] = 0xff;
    self->m_q2a8 = 0;
    self->m_vec2b0.f00 = 0; self->m_vec2b0.f08 = 0; self->m_vec2b0.f10 = 0; self->m_vec2b0.f18 = 0;
    self->m_vec2d0.f00 = 0; self->m_vec2d0.f08 = 0; self->m_vec2d0.f10 = 0; self->m_vec2d0.f18 = 0;
    self->m_q2f8 = 0;
    self->m_q300 = 0;
    self->m_q308 = 0;
    self->m_i324 = -1;
    _ReadBarrier();
    self->m_q328 = self->m_q2f8;
    self->m_q310 = -1;
    self->m_i318 = -1;
    self->m_q31c = 0;
    self->m_vec330.f00 = 0; self->m_vec330.f08 = 0; self->m_vec330.f10 = 0; self->m_vec330.f18 = 0;
    self->m_vec390.f00 = 0; self->m_vec390.f08 = 0; self->m_vec390.f10 = 0; self->m_vec390.f18 = 0;
    self->m_q3dc = 0;
    self->m_q3e4 = 0;
    self->m_q3ec = 0;
    self->m_q408 = -1;
    _ReadBarrier();
    self->m_b384.b7 = 0;
    self->m_q410 = 0;
    self->m_b384.b4 = 1;
    self->m_i388 = 20;
    self->m_b384.b3 = 0;
    self->m_i38c = 20;
    self->m_b384.b5 = 0;
    self->m_i380 = -1;

    {
        MemAlloc* a = GetAlloc();
        ChildPanel* p = static_cast<ChildPanel*>(reinterpret_cast<FnAlloc>(a->vtable[1])(a, 0x2c8));
        p = p ? ScrollBar_Ctor_1404E39A0(p, self, "HorizScrollBar", false) : nullptr;
        SetAutoDelete_1404C9710(p);
        IVGui* vg = g_pVGui_14D40B3B0;
        reinterpret_cast<FnMarkDel>(vg->vtable[0x380 / 8])(vg, reinterpret_cast<FnGetVPanel>(p->vtable[0])(p), true);
        self->m_pHScroll = p;
        reinterpret_cast<FnSetTarget>(p->vtable[0x1b0 / 8])(p, self);
        reinterpret_cast<FnSetBool>(self->m_pHScroll->vtable[0x130 / 8])(self->m_pHScroll, false);
    }

    {
        MemAlloc* a = GetAlloc();
        ChildPanel* p = static_cast<ChildPanel*>(reinterpret_cast<FnAlloc>(a->vtable[1])(a, 0x2c8));
        p = p ? ScrollBar_Ctor_1404E39A0(p, self, "VertScrollBar", true) : nullptr;
        SetAutoDelete_1404C9710(p);
        IVGui* vg = g_pVGui_14D40B3B0;
        reinterpret_cast<FnMarkDel>(vg->vtable[0x380 / 8])(vg, reinterpret_cast<FnGetVPanel>(p->vtable[0])(p), true);
        self->m_pVScroll = p;
        reinterpret_cast<FnSetBool>(p->vtable[0x130 / 8])(p, false);
        reinterpret_cast<FnSetTarget>(self->m_pVScroll->vtable[0x1b0 / 8])(self->m_pVScroll, self);
    }

    {
        MemAlloc* a = GetAlloc();
        ChildPanel* p = static_cast<ChildPanel*>(reinterpret_cast<FnAlloc>(a->vtable[1])(a, 0x318));
        p = p ? Label_Ctor_1404AAA00(p, self, nullptr, "") : nullptr;
        self->m_pEmptyLabel = p;
        reinterpret_cast<FnSetBool>(p->vtable[0x130 / 8])(p, false);
        reinterpret_cast<FnSetInt>(self->m_pEmptyLabel->vtable[0x268 / 8])(self->m_pEmptyLabel, 0);
        reinterpret_cast<FnSetInt>(self->m_pEmptyLabel->vtable[0x790 / 8])(self->m_pEmptyLabel, 3);
    }

    {
        MemAlloc* a = GetAlloc();
        ChildPanel* p = static_cast<ChildPanel*>(reinterpret_cast<FnAlloc>(a->vtable[1])(a, 0x3c0));
        p = p ? TextEntry_Ctor_1404FE4C0(p, "") : nullptr;
        self->m_pTextEntry = p;
    }

    {
        MemAlloc* a = GetAlloc();
        ChildPanel* p = static_cast<ChildPanel*>(reinterpret_cast<FnAlloc>(a->vtable[1])(a, 0x2d8));
        p = p ? ImagePanel_Ctor_1404A9110(p, nullptr, "ListImage") : nullptr;
        self->m_pListImage = p;
        reinterpret_cast<FnSetBool>(p->vtable[0x1a0 / 8])(p, false);
    }

    self->m_b385 &= 0xfeu;
    self->m_b384.b1 = 1;
    self->m_b384.b2 = 1;
    self->m_b384.b0 = 0;
    self->m_q350 = -1;
    self->m_b384.b6 = 0;
    self->m_i2f4 = 0;
    MemAlloc* editAlloc = g_pMemAlloc_14D40B538;
    self->m_i2f0 = -1;
    self->m_i3b0 = -1;
    self->m_q3f8 = 0;

    {
        if (!editAlloc)
        {
            editAlloc = CreateMemAlloc_140462930();
            g_pMemAlloc_14D40B538 = editAlloc;
        }
        ChildPanel* p = static_cast<ChildPanel*>(reinterpret_cast<FnAlloc>(editAlloc->vtable[1])(editAlloc, 0x3c0));
        p = p ? TextEntry_Ctor_1404FE4C0(p, "") : nullptr;
        self->m_pEditEntry = p;
    }

    PointerOps::ThroughCarry(self)->m_i3b4 = -1;
    self->m_q3b8 = 0;
    self->m_b3c0 = 0;
    self->m_q3c4 = 0;
    self->m_q3cc = 0;
    self->m_q418 = 0;
    return self;
}
