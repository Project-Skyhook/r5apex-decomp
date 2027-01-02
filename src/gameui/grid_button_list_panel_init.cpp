// @decomp-flags /GA
// Constructs a GridButtonListPanel with scrollbar and scroll container panel.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <cstddef>
#include <cassert>

namespace GridButtonListCtor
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
    alignas(16) Handler handler; // +0x10
    s32 numParams;          // +0x28
    s32 param1Type;         // +0x2c
    const char* param1Name; // +0x30
    s32 param2Type;         // +0x38
    const char* param2Name; // +0x40
    s32 nameSymbol;             // +0x48
    s32 firstParamSymbol;             // +0x4c
    s32 secondParamSymbol;  // +0x50
};

static_assert(sizeof(MsgMapItem) == 0x60, "Message map entry stride");
static_assert(offsetof(MsgMapItem, handler) == 0x10, "Message handler alignment");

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
struct ISchemeMgr { void** vtable; };
struct IVGui { void** vtable; };
struct ChildPanel
{
    void** vtable;
    u8 pad08[0x90];
    u32 m_nFlags; // +0x98 (152)
};

#pragma pack(push, 4)
struct GridButtonListPanel
{
    void** vtable;              // +0x000
    u8 pad008[0x60];
    void* m_pVPanel;            // +0x068 (104)
    u8 pad070[0x268];
    u64 m_q2d8;                 // +0x2d8 (728)
    u64 m_q2e0;                 // +0x2e0 (736)
    u64 m_q2e8;                 // +0x2e8 (744)
    u32 m_u2f0;                 // +0x2f0 (752)
    u32 m_pad2f4;               // +0x2f4
    ChildPanel* m_pScrollPanel; // +0x2f8 (760)
    ChildPanel* m_pScrollBar;   // +0x300 (768)
    u64 m_q308;                 // +0x308 (776)
    u8 pad310[0x10];
    s32 m_i320;                 // +0x320 (800)
    s32 m_i324;                 // +0x324 (804)
    s32 m_i328;                 // +0x328 (808)
    s32 m_i32c;                 // +0x32c (812)
    s32 m_i330;                 // +0x330 (816)
    u64 m_q334;                 // +0x334 (820)
    u64 m_q33c;                 // +0x33c (828)
    u32 m_pad344;               // +0x344 (836)
    u64 m_q348;                 // +0x348 (840)
    u8 m_b350;                  // +0x350 (848)
    u8 m_pad351[3];
};
#pragma pack(pop)
static_assert(offsetof(GridButtonListPanel, m_pVPanel) == 104, "m_pVPanel");
static_assert(offsetof(GridButtonListPanel, m_q2d8) == 728, "m_q2d8");
static_assert(offsetof(GridButtonListPanel, m_pScrollPanel) == 760, "m_pScrollPanel");
static_assert(offsetof(GridButtonListPanel, m_pScrollBar) == 768, "m_pScrollBar");
static_assert(offsetof(GridButtonListPanel, m_i320) == 800, "m_i320");
static_assert(offsetof(GridButtonListPanel, m_b350) == 848, "m_b350");

extern "C"
{
extern MemAlloc* g_pMemAlloc_14D40B538;
extern MemAlloc* CreateMemAlloc_140462930();
extern ISchemeMgr* g_pScheme_14D40B3A8;
extern IVGui* g_pVGui_14D40B3C0;

extern ChildPanel* EditablePanel_Ctor_14049E5B0(void* self, void* parent, const char* name);
extern ChildPanel* ScrollBar_Ctor_140939290(ChildPanel* sb, GridButtonListPanel* parent, const char* name);
extern void Panel_SetPaintBackgroundEnabled_1404CE0C0(GridButtonListPanel* self, bool enabled);

extern void* g_vtbl_GridButtonListPanel_141482FD8[];
extern const char* GridButtonListPanel_ClassName_14092E560();

extern void* GetPanelMapMgr_1404D4770();
extern PanelMap* PanelMap_FindOrCreate_1404D4190(void*, const char*);
extern void* GetKBMapMgr_140489E10();
extern KBMap* KBMap_FindOrCreate_140489AF0(void*, const char*);
extern void* GetP3MapMgr_1404D4800();
extern P3Map* P3Map_FindOrCreate_1404D4540(void*, const char*);
extern s32 PanelMap_AddMsg_1402227B0(PanelMap* map, const MsgMapItem* item);

extern void Msg_ItemClicked_14022926C();
extern void Msg_ScrollToItem_140229224();
extern void Msg_ScrollBarSliderMoved_140229278();

extern u8 g_init_map_1696E98BE;
extern u8 g_init_kbmap_1696E9B71;
extern u8 g_init_p3map_1696E9B70;
extern u8 g_msg_ItemClicked_1696E9B40;
extern u8 g_msg_ScrollToItem_1696E97FE;
extern u8 g_msg_ScrollBarSliderMoved_1696E9B5A;
}

static FORCEINLINE void RegisterMsg1(u8& guard, const char* name, void (*fn)(), s32 p1Type, const char* p1Name)
{
    if (!guard)
    {
        guard = 1;
        Handler h = { fn, 0, 0, 0 };
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "GridButtonListPanel");
        alignas(16) MsgMapItem item;
        item.name = name;
        item.handler = h;
        item.numParams = 1;
        item.param1Type = p1Type;
        item.param1Name = p1Name;
        item.param2Type = 0;
        item.param2Name = nullptr;
        item.nameSymbol = 0;
        item.firstParamSymbol = 0;
        item.secondParamSymbol = 0;
        PanelMap_AddMsg_1402227B0(m, &item);
    }
}

static FORCEINLINE void RegisterMsg0(u8& guard, const char* name, void (*fn)())
{
    if (!guard)
    {
        guard = 1;
        Handler h = { fn, 0, 0, 0 };
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "GridButtonListPanel");
        alignas(16) MsgMapItem item;
        item.name = name;
        item.handler = h;
        item.numParams = 0;
        item.param1Type = 0;
        item.param1Name = nullptr;
        item.param2Type = 0;
        item.param2Name = nullptr;
        item.nameSymbol = 0;
        item.firstParamSymbol = 0;
        item.secondParamSymbol = 0;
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

} // namespace GridButtonListCtor

using namespace GridButtonListCtor;

// @decomp va=0x14092f2d0 symbol=GridButtonListPanel_Init_14092F2D0 status=cleaned name=GridButtonListPanel_Init_14092F2D0 subsys=client_entities
extern "C" DECOMP_NOINLINE GridButtonListPanel* GridButtonListPanel_Init_14092F2D0(GridButtonListPanel* self)
{
    using FnAlloc = void* (*)(MemAlloc*, size_t);
    using FnGetScaled = s32 (*)(ISchemeMgr*, s32);
    using FnSetTarget = void (*)(ChildPanel*, GridButtonListPanel*);
    using FnSetBool = void (*)(ChildPanel*, s32);
    using FnAddTick = void (*)(IVGui*, void*, s32);

    EditablePanel_Ctor_14049E5B0(self, nullptr, nullptr);

    if (!g_init_map_1696E98BE)
    {
        self->vtable = g_vtbl_GridButtonListPanel_141482FD8;
        g_init_map_1696E98BE = 1;
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "GridButtonListPanel");
        m->className = GridButtonListPanel_ClassName_14092E560;
        m->base = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "vgui::EditablePanel");
    }
    else
    {
        self->vtable = g_vtbl_GridButtonListPanel_141482FD8;
    }
    if (!g_init_kbmap_1696E9B71)
    {
        g_init_kbmap_1696E9B71 = 1;
        KBMap* m = KBMap_FindOrCreate_140489AF0(GetKBMapMgr_140489E10(), "GridButtonListPanel");
        m->className = GridButtonListPanel_ClassName_14092E560;
        m->base = KBMap_FindOrCreate_140489AF0(GetKBMapMgr_140489E10(), "vgui::EditablePanel");
    }
    if (!g_init_p3map_1696E9B70)
    {
        g_init_p3map_1696E9B70 = 1;
        P3Map* m = P3Map_FindOrCreate_1404D4540(GetP3MapMgr_1404D4800(), "GridButtonListPanel");
        m->className = GridButtonListPanel_ClassName_14092E560;
        m->base = P3Map_FindOrCreate_1404D4540(GetP3MapMgr_1404D4800(), "vgui::EditablePanel");
    }

    RegisterMsg1(g_msg_ItemClicked_1696E9B40, "ItemClicked", Msg_ItemClicked_14022926C, 2, "itemID");
    RegisterMsg1(g_msg_ScrollToItem_1696E97FE, "ScrollToItem", Msg_ScrollToItem_140229224, 2, "nIndex");
    RegisterMsg0(g_msg_ScrollBarSliderMoved_1696E9B5A, "ScrollBarSliderMoved", Msg_ScrollBarSliderMoved_140229278);

    ISchemeMgr* scheme = g_pScheme_14D40B3A8;
    self->m_q2d8 = 0;
    self->m_q2e0 = 0;
    self->m_q2e8 = 0;
    self->m_u2f0 = 0;
    self->m_i320 = reinterpret_cast<FnGetScaled>(scheme->vtable[0x58 / 8])(scheme, 16);

    {
        MemAlloc* a = GetAlloc();
        ChildPanel* p = static_cast<ChildPanel*>(reinterpret_cast<FnAlloc>(a->vtable[1])(a, 648));
        p = p ? ScrollBar_Ctor_140939290(p, self, "ScrollBar") : nullptr;
        assert(p);
        self->m_pScrollBar = p;
        reinterpret_cast<FnSetTarget>(p->vtable[0x1b0 / 8])(p, self);
    }

    {
        MemAlloc* a = GetAlloc();
        ChildPanel* p = static_cast<ChildPanel*>(reinterpret_cast<FnAlloc>(a->vtable[1])(a, 720));
        p = p ? EditablePanel_Ctor_14049E5B0(p, self, "ScrollPanel") : nullptr;
        assert(p);
        self->m_pScrollPanel = p;
        reinterpret_cast<FnSetBool>(p->vtable[0x248 / 8])(p, 1);
    }

    IVGui* vgui = g_pVGui_14D40B3C0;
    PointerOps::ThroughCarry(self)->m_pScrollPanel->m_nFlags |= 0x8000u;
    void* vpanel = self->m_pVPanel;
    self->m_q308 = 0;
    self->m_i324 = 200;
    self->m_i328 = 200;
    self->m_i32c = 1;
    self->m_i330 = -1;
    self->m_q334 = 0;
    self->m_q33c = 0;
    self->m_q348 = 0;
    self->m_b350 = 0;

    reinterpret_cast<FnAddTick>(vgui->vtable[0xa8 / 8])(vgui, vpanel, 0);
    Panel_SetPaintBackgroundEnabled_1404CE0C0(self, true);
    return self;
}
