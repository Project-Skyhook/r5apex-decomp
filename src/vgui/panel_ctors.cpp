// @decomp-ltcg
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <new>
#include <string.h>

namespace
{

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

struct KBFieldReg
{
    const char* key;    // +0x00
    const char* member; // +0x08
    const char* type;   // +0x10
    const char* defVal; // +0x18
    u8 flag;            // +0x20
    void* getFn;        // +0x28
};

struct PanelSlotVec
{
    u64 f00;
    u64 f08;
    u64 f10;
    u64 f18;
    s64 f20;
};
static_assert(sizeof(PanelSlotVec) == 0x28, "PanelSlotVec size");

struct PanelVtbl
{
    void* (__cdecl* GetVPanel)(void* self); // +0x00
    u8 pad08[0x178];
    void (__cdecl* SetParent)(void* self, void* vpanel); // +0x180
};

struct Panel
{
    PanelVtbl* vtbl;           // +0x00
    u8 pad08[0x30];
    struct ZeroPtr { u64 value; FORCEINLINE ZeroPtr() : value(0) {} } m_f38; // +0x38
    u8 pad40[0x10];
    s64 m_f50;                 // +0x50
    u8 pad58[0x18];
    struct UtlString { u64 ptr; FORCEINLINE UtlString() : ptr(0) {} } m_f70; // +0x70
    u64 m_f78;                 // +0x78
    u64 m_f80;                 // +0x80
    u64 m_f88;                 // +0x88
    u8 pad90[0x08];
    u32 m_f98;                 // +0x98
    u8 pad9C[0x04];
    u64 m_fA0;                 // +0xa0
    u64 m_fA8;                 // +0xa8
    u64 m_fB0;                 // +0xb0
    u32 m_fB8;                 // +0xb8
    u8 padBC[0x04];
    u64 m_fC0;                 // +0xc0
    u64 m_fC8;                 // +0xc8
    u64 m_fD0;                 // +0xd0
    u32 m_fD8;                 // +0xd8
    u8 padDC[0x04];
    u64 m_fE0;                 // +0xe0
    u32 m_fE8;                 // +0xe8
    u8 padEC[0x0c];
    u16 m_fF8;                 // +0xf8
    u8 padFA[0x26];
    s64 m_f120;                // +0x120
    u8 pad128[0x08];
    s64 m_f130;                // +0x130
    struct Sym { u16 id; FORCEINLINE Sym() : id(0xffff) {} } m_f138;
    u8 pad13A[0x26];
    PanelSlotVec m_vec160;     // +0x160
    PanelSlotVec m_vec188;     // +0x188
    PanelSlotVec m_vec1B0;     // +0x1b0
    PanelSlotVec m_vec1D8;     // +0x1d8
    u8 pad200[0x58];
    u64 m_f258;                // +0x258
    u64 m_f260;                // +0x260
    u64 m_f268;                // +0x268
    u64 m_f270;                // +0x270
};

extern "C"
{
    extern void* g_vtbl_Panel_141382708[];

    extern u8 g_init_map_1696CC95F;
    extern u8 g_init_kbmap_1696CC981;
    extern u8 g_init_p3map_1696CC984;

    extern u8 g_msg_Repaint_1696CC980;
    extern u8 g_msg_Command_1696CC942;
    extern u8 g_msg_MouseCaptureLost_1696CC96B;
    extern u8 g_msg_SetFocus_1696CC96C;
    extern u8 g_msg_KillFocus_1696CC960;
    extern u8 g_msg_Delete_1696CC999;
    extern u8 g_msg_OnCursorMoved_1696CC96D;
    extern u8 g_msg_OnMouseFocusTicked_1696CC93D;
    extern u8 g_msg_OnNavigateTo_1696CC958;
    extern u8 g_msg_OnNavigateFrom_1696CC99B;
    extern u8 g_msg_OnScreenSizeChanged_1696CC96E;
    extern u8 g_msg_CursorMoved_1696CC95E;
    extern u8 g_msg_CursorEntered_1696CC96F;
    extern u8 g_msg_CursorExited_1696CC941;
    extern u8 g_msg_MousePressed_1696CC983;
    extern u8 g_msg_MouseDoublePressed_1696CC95A;
    extern u8 g_msg_MouseTriplePressed_1696CC968;
    extern u8 g_msg_MouseReleased_1696CC940;
    extern u8 g_msg_MouseWheeled_1696CC93E;
    extern u8 g_msg_KeyCodePressed_1696CC95D;
    extern u8 g_msg_KeyCodeTyped_1696CC998;
    extern u8 g_msg_KeyTyped_1696CC982;
    extern u8 g_msg_KeyCodeReleased_1696CC99A;
    extern u8 g_msg_KeyFocusTicked_1696CC93F;
    extern u8 g_msg_MouseFocusTicked_1696CC967;
    extern u8 g_msg_Invalidate_1696CC966;
    extern u8 g_msg_Move_1696CC963;
    extern u8 g_msg_CommandEvent_1696CC943;
    extern u8 g_msg_JoystickMoved_1696CC961;
    extern u8 g_msg_ControllerConnectionChanged_1696CC969;

    extern u8 g_reg_alpha_1696CC965;
    extern u8 g_reg_PaintBackgroundType_1696CC99C;
    extern u8 g_reg_Texture1_1696CC95B;
    extern u8 g_reg_Texture2_1696CC99D;
    extern u8 g_reg_Texture3_1696CC95C;
    extern u8 g_reg_Texture4_1696CC962;

    void* Panel_Create_1402819F0();

    void* GetPanelMapMgr_1404D4770();
    PanelMap* PanelMap_FindOrCreate_1404D4190(void* mgr, const char* name);
    void* GetKBMapMgr_140489E10();
    KBMap* KBMap_FindOrCreate_140489AF0(void* mgr, const char* name);
    void* GetP3MapMgr_1404D4800();
    P3Map* P3Map_FindOrCreate_1404D4540(void* mgr, const char* name);
    void PanelMap_AddMsg_1402227B0(PanelMap* map, const MsgMapItem* item);
    void KBMap_AddField_1404A8040(KBMap* map, const KBFieldReg* reg);

    void Panel_Msg_Repaint_1403CC600();
    void Panel_Msg_Command_1404D6248();
    void Panel_Msg_MouseCaptureLost_1404D61C4();
    void Panel_Msg_SetFocus_1404D6260();
    void Panel_Msg_KillFocus_1404BDBB0();
    void Panel_Msg_Delete_1404D6278();
    void Panel_Msg_OnCursorMoved_1403CC4A0();
    void Panel_Msg_OnMouseFocusTicked_1404D61B8();
    void Panel_Msg_OnNavigateTo_1403CC3D8();
    void Panel_Msg_OnNavigateFrom_1404D62CC();
    void Panel_Msg_OnScreenSizeChanged_1404D61F4();
    void Panel_Msg_CursorMoved_1404D6290();
    void Panel_Msg_CursorEntered_1404D6200();
    void Panel_Msg_CursorExited_1404D629C();
    void Panel_Msg_MousePressed_1404D620C();
    void Panel_Msg_MouseDoublePressed_1404D62A8();
    void Panel_Msg_MouseTriplePressed_1404D6218();
    void Panel_Msg_MouseReleased_1404D62B4();
    void Panel_Msg_MouseWheeled_1404D6224();
    void Panel_Msg_KeyCodePressed_1404D62C0();
    void Panel_Msg_KeyCodeTyped_1404D6230();
    void Panel_Msg_KeyTyped_1404D62D8();
    void Panel_Msg_KeyCodeReleased_1404D623C();
    void Panel_Msg_KeyFocusTicked_1404D61AC();
    void Panel_Msg_MouseFocusTicked_1404D6254();
    void Panel_Msg_Invalidate_1404D61D0();
    void Panel_Msg_Move_1404D626C();
    void Panel_Msg_CommandEvent_1404D61DC();
    void Panel_Msg_JoystickMoved_1404D6284();
    void Panel_Msg_ControllerConnectionChanged_1404D61E8();

    void Panel_Get_Alpha_1404BEDB0();
    void Panel_Get_PaintBackgroundType_1404BEDC0();
    void Panel_Get_Texture1_1404BEDD0();
    void Panel_Get_Texture2_1404BEDE0();
    void Panel_Get_Texture3_1404BEDF0();
    void Panel_Get_Texture4_1404BEE00();
}

static FORCEINLINE void RegisterMsg0(u8& guard, const char* name, void (*fn)())
{
    if (!guard)
    {
        guard = 1;
        Handler h = { fn, 0, 0, 0 };
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "Panel");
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
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "Panel");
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
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "Panel");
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

static FORCEINLINE void RegisterField(const char* key, const char* member, const char* type, const char* defVal, void (*getFn)())
{
    KBMap* m = KBMap_FindOrCreate_140489AF0(GetKBMapMgr_140489E10(), "Panel");
    KBFieldReg reg;
    reg.key = key;
    reg.member = member;
    reg.type = type;
    reg.defVal = defVal;
    reg.flag = 0;
    reg.getFn = reinterpret_cast<void*>(getFn);
    KBMap_AddField_1404A8040(m, &reg);
}

static FORCEINLINE void InitPanelMembers(Panel* self)
{
    new (&self->m_f38) Panel::ZeroPtr();
    self->m_f50 = -1;
    new (&self->m_f70) Panel::UtlString();
    self->m_f78 = 0;
    self->m_f80 = 0;
    self->m_f88 = 0;
    self->m_f98 = 0;
    self->m_fA0 = 0;
    self->m_fA8 = 0;
    self->m_fB0 = 0;
    self->m_fB8 = 0;
    self->m_fC0 = 0;
    self->m_fC8 = 0;
    self->m_fD0 = 0;
    self->m_fD8 = 0;
    self->m_fE0 = 0;
    self->m_fE8 = 0xffffffffu;
    self->m_f120 = -1;
    self->m_f130 = -1;
    new (&self->m_f138) Panel::Sym();
    self->m_vec160.f00 = 0;
    self->m_vec160.f08 = 0;
    self->m_vec160.f10 = 0;
    self->m_vec160.f18 = 0;
    self->m_vec160.f20 = -1;
    self->m_vec188.f00 = 0;
    self->m_vec188.f08 = 0;
    self->m_vec188.f10 = 0;
    self->m_vec188.f18 = 0;
    self->m_vec188.f20 = -1;
    self->m_vec1B0.f00 = 0;
    self->m_vec1B0.f08 = 0;
    self->m_vec1B0.f10 = 0;
    self->m_vec1B0.f18 = 0;
    self->m_vec1B0.f20 = -1;
    self->m_vec1D8.f00 = 0;
    self->m_vec1D8.f08 = 0;
    self->m_vec1D8.f10 = 0;
    self->m_vec1D8.f18 = 0;
    self->m_vec1D8.f20 = -1;
}

static FORCEINLINE void InitPanelClassAndFields(Panel* self)
{
    void* vt = g_vtbl_Panel_141382708;
    self->vtbl = static_cast<PanelVtbl*>(vt);
    if (!g_init_map_1696CC95F)
    {
        g_init_map_1696CC95F = 1;
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(GetPanelMapMgr_1404D4770(), "Panel");
        m->createFn = &Panel_Create_1402819F0;
    }
    if (!g_init_kbmap_1696CC981)
    {
        g_init_kbmap_1696CC981 = 1;
        KBMap* m = KBMap_FindOrCreate_140489AF0(GetKBMapMgr_140489E10(), "Panel");
        m->createFn = &Panel_Create_1402819F0;
    }
    if (!g_init_p3map_1696CC984)
    {
        g_init_p3map_1696CC984 = 1;
        P3Map* m = P3Map_FindOrCreate_1404D4540(GetP3MapMgr_1404D4800(), "Panel");
        m->createFn = &Panel_Create_1402819F0;
    }

    RegisterMsg0(g_msg_Repaint_1696CC980, "Repaint", &Panel_Msg_Repaint_1403CC600);
    RegisterMsg1(g_msg_Command_1696CC942, "Command", &Panel_Msg_Command_1404D6248, 1, "command");
    RegisterMsg0(g_msg_MouseCaptureLost_1696CC96B, "MouseCaptureLost", &Panel_Msg_MouseCaptureLost_1404D61C4);
    RegisterMsg0(g_msg_SetFocus_1696CC96C, "SetFocus", &Panel_Msg_SetFocus_1404D6260);
    RegisterMsg0(g_msg_KillFocus_1696CC960, "KillFocus", &Panel_Msg_KillFocus_1404BDBB0);
    RegisterMsg0(g_msg_Delete_1696CC999, "Delete", &Panel_Msg_Delete_1404D6278);
    RegisterMsg2(g_msg_OnCursorMoved_1696CC96D, "OnCursorMoved", &Panel_Msg_OnCursorMoved_1403CC4A0, 2, "x", 2, "y");
    RegisterMsg0(g_msg_OnMouseFocusTicked_1696CC93D, "OnMouseFocusTicked", &Panel_Msg_OnMouseFocusTicked_1404D61B8);
    RegisterMsg1(g_msg_OnNavigateTo_1696CC958, "OnNavigateTo", &Panel_Msg_OnNavigateTo_1403CC3D8, 1, "panelName");
    RegisterMsg1(g_msg_OnNavigateFrom_1696CC99B, "OnNavigateFrom", &Panel_Msg_OnNavigateFrom_1404D62CC, 1, "panelName");
    RegisterMsg2(g_msg_OnScreenSizeChanged_1696CC96E, "OnScreenSizeChanged", &Panel_Msg_OnScreenSizeChanged_1404D61F4, 2, "oldwide", 2, "oldtall");
    RegisterMsg2(g_msg_CursorMoved_1696CC95E, "CursorMoved", &Panel_Msg_CursorMoved_1404D6290, 2, "xpos", 2, "ypos");
    RegisterMsg0(g_msg_CursorEntered_1696CC96F, "CursorEntered", &Panel_Msg_CursorEntered_1404D6200);
    RegisterMsg0(g_msg_CursorExited_1696CC941, "CursorExited", &Panel_Msg_CursorExited_1404D629C);
    RegisterMsg1(g_msg_MousePressed_1696CC983, "MousePressed", &Panel_Msg_MousePressed_1404D620C, 2, "code");
    RegisterMsg1(g_msg_MouseDoublePressed_1696CC95A, "MouseDoublePressed", &Panel_Msg_MouseDoublePressed_1404D62A8, 2, "code");
    RegisterMsg1(g_msg_MouseTriplePressed_1696CC968, "MouseTriplePressed", &Panel_Msg_MouseTriplePressed_1404D6218, 2, "code");
    RegisterMsg1(g_msg_MouseReleased_1696CC940, "MouseReleased", &Panel_Msg_MouseReleased_1404D62B4, 2, "code");
    RegisterMsg1(g_msg_MouseWheeled_1696CC93E, "MouseWheeled", &Panel_Msg_MouseWheeled_1404D6224, 2, "delta");
    RegisterMsg1(g_msg_KeyCodePressed_1696CC95D, "KeyCodePressed", &Panel_Msg_KeyCodePressed_1404D62C0, 2, "code");
    RegisterMsg1(g_msg_KeyCodeTyped_1696CC998, "KeyCodeTyped", &Panel_Msg_KeyCodeTyped_1404D6230, 2, "code");
    RegisterMsg1(g_msg_KeyTyped_1696CC982, "KeyTyped", &Panel_Msg_KeyTyped_1404D62D8, 2, "unichar");
    RegisterMsg1(g_msg_KeyCodeReleased_1696CC99A, "KeyCodeReleased", &Panel_Msg_KeyCodeReleased_1404D623C, 2, "code");
    RegisterMsg0(g_msg_KeyFocusTicked_1696CC93F, "KeyFocusTicked", &Panel_Msg_KeyFocusTicked_1404D61AC);
    RegisterMsg0(g_msg_MouseFocusTicked_1696CC967, "MouseFocusTicked", &Panel_Msg_MouseFocusTicked_1404D6254);
    RegisterMsg0(g_msg_Invalidate_1696CC966, "Invalidate", &Panel_Msg_Invalidate_1404D61D0);
    RegisterMsg0(g_msg_Move_1696CC963, "Move", &Panel_Msg_Move_1404D626C);
    RegisterMsg1(g_msg_CommandEvent_1696CC943, "CommandEvent", &Panel_Msg_CommandEvent_1404D61DC, 1, "command");
    RegisterMsg2(g_msg_JoystickMoved_1696CC961, "JoystickMoved", &Panel_Msg_JoystickMoved_1404D6284, 2, "axis", 2, "value");
    RegisterMsg2(g_msg_ControllerConnectionChanged_1696CC969, "ControllerConnectionChanged", &Panel_Msg_ControllerConnectionChanged_1404D61E8, 2, "connected", 2, "controllerId");

    InitPanelMembers(self);
    if (!g_reg_alpha_1696CC965)
    {
        g_reg_alpha_1696CC965 = 1;
        RegisterField("alpha", "m_flAlpha", "float", "255", &Panel_Get_Alpha_1404BEDB0);
    }
    if (!g_reg_PaintBackgroundType_1696CC99C)
    {
        g_reg_PaintBackgroundType_1696CC99C = 1;
        RegisterField("PaintBackgroundType", "m_nPaintBackgroundType", "int", "0", &Panel_Get_PaintBackgroundType_1404BEDC0);
    }
    if (!g_reg_Texture1_1696CC95B)
    {
        g_reg_Texture1_1696CC95B = 1;
        RegisterField("Texture1", "m_nBgTextureId1", "textureid", "vgui/hud/800corner1", &Panel_Get_Texture1_1404BEDD0);
    }
    if (!g_reg_Texture2_1696CC99D)
    {
        g_reg_Texture2_1696CC99D = 1;
        RegisterField("Texture2", "m_nBgTextureId2", "textureid", "vgui/hud/800corner2", &Panel_Get_Texture2_1404BEDE0);
    }
    if (!g_reg_Texture3_1696CC95C)
    {
        g_reg_Texture3_1696CC95C = 1;
        RegisterField("Texture3", "m_nBgTextureId3", "textureid", "vgui/hud/800corner3", &Panel_Get_Texture3_1404BEDF0);
    }
    if (!g_reg_Texture4_1696CC962)
    {
        g_reg_Texture4_1696CC962 = 1;
        RegisterField("Texture4", "m_nBgTextureId4", "textureid", "vgui/hud/800corner4", &Panel_Get_Texture4_1404BEE00);
    }

    self->m_f258 = 0;
    _ReadWriteBarrier();
    self->m_f260 = 0;
    self->m_f268 = 0;
    self->m_f270 = 0;
}

} // namespace

namespace PanelInitDetail
{
struct Panel;
struct Manager
{
    struct Methods
    {
        void* slot;
        void (*Init)(Manager*, void*, Panel*);
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Factory
{
    struct Methods
    {
        void* pad[13];
        void* (*Create)(Factory*);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};
struct State
{
    int capacity, step, flags;
    int inset[3];
    struct List { void* data; u64 size, grow; int count; } lists[2];
    bool active;
    s64 start;
    int index;
    bool waiting;
    s64 end;
    bool enabled;
};
struct Binding
{
    byte name[32];
    s64 id;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
    }* methods;
    byte pad[0x16 - 8];
    bool enabled;
    byte reserved;
    int mode;
    byte gap[0x30 - 0x1c];
    State* state;
    byte pad1[8];
    void* listener;
    bool listening;
    byte pad2[0x58 - 0x49];
    int index;
    int reserved2;
    int invalid;
    void* handle;
    byte name[32];
    void* data;
    u32 flags;
    byte pad3[0xe0 - 0x9c];
    u32 foreground, background;
    int cursor;
    int posX, posY;
    int align;
    u16 style;
    byte options;
    byte spare;
    int threshold;
    byte bits;
    byte offsets[2];
    byte spare2;
    int scheme;
    byte status;
    byte pad4[0x110 - 0x109];
    void* message;
    u16 token;
    byte pad5[0x128 - 0x11a];
    void* action;
    byte pad6[0x13c - 0x130];
    int margins[4];
    void* resources[2];
    Binding bindings[4];
    int reserved3;
    float alpha;
    int reserved4;
    int animation;
    struct Edge { int a, b; } edges[4];
    byte mask;
    void* parent;
    void* children;
    u64 reserved5;
    int count;
    FORCEINLINE void SetSize(int w, int h)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
};
static_assert(sizeof(State) == 0x80 && offsetof(Panel, count) == 0x250, "Panel layout");
extern "C" void SetString_14047FA30(void*, const char*, size_t);
extern "C" void RegisterColor_140496CA0(Panel*, u32*, const char*);
extern "C" Factory* Factory_14D40B3C0;
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

// @decomp va=0x1404c2d50 symbol=InitPanel_1404C2D50 linkage=internal status=cleaned name=Panel_Init subsys=vgui_and_input
static DECOMP_NOINLINE void InitPanel_1404C2D50(Panel* __restrict self, int x, int y, int w, int h)
{
    SetString_14047FA30(self->name, "", 1);
    self->action = nullptr;
    self->message = nullptr;
    self->token = 0;
    auto* handle = Factory_14D40B3C0->methods->Create(Factory_14D40B3C0);
    auto* manager = Manager_14D40B358;
    // Keep the handle store independent of the initialization arguments.
    reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))))->handle = handle;
    manager->methods->Init(manager, handle, self);
    self->SetPos(x, y);
    self->SetSize(w, h);

    // Apply the initial panel flags in two distinct updates.
    self->flags |= 0x103dc;
    _ReadWriteBarrier();
    self->flags |= 0x400;
    _ReadWriteBarrier();
    self->options &= 0xfa;
    self->options |= 0xa;
    self->bits &= 0xf0;
    self->posX = self->posY = 0;
    self->offsets[0] = self->offsets[1] = 0;
    self->threshold = 10;
    self->align = 2;
    self->data = nullptr;
    self->cursor = -1;

    auto* memory = Memory_14D40B538;
    _WriteBarrier();
    self->status &= 0xeb;
    self->scheme = 0;
    self->resources[0] = nullptr;
    self->resources[1] = nullptr;
    self->style = 0;
    self->listener = nullptr;
    self->listening = false;
    self->alpha = 255.0f;
    self->animation = 0;
    self->margins[0] = self->margins[1] = 0;
    self->margins[2] = self->margins[3] = 0;
    self->mask = 15;
    for (int i = 0; i < 4; ++i)
        self->edges[i].b = -1;

    if (!memory)
        Memory_14D40B538 = CreateAllocator_140462930();
    auto* state = static_cast<State*>(Memory_14D40B538->Allocate(sizeof(State)));
    if (state)
    {
        state->capacity = 256;
        state->step = 8;
        state->flags = 0;
        for (int i = 0; i < 2; ++i)
        {
            state->lists[i].data = nullptr;
            state->lists[i].size = 0;
            state->lists[i].grow = 0;
            state->lists[i].count = 0;
        }
        state->active = false;
        state->start = -1;
        state->index = 0;
        state->waiting = false;
        state->end = -1;
        state->enabled = false;
        state->inset[0] = 0;
        state->inset[1] = 0;
        state->inset[2] = 0;
    }
    else
        state = nullptr;
    self->state = state;
    self->status = (*static_cast<volatile byte*>(&self->status) & 0xfe) | 2;
    self->index = 0;
    self->invalid = -1;

    RegisterColor_140496CA0(self, &self->foreground, "fgcolor_override");
    RegisterColor_140496CA0(self, &self->background, "bgcolor_override");
    self->status &= 0xf7;
    for (int i = 0; i < 4; ++i)
        self->bindings[i].id = -1;
    SetString_14047FA30(self->bindings[0].name, nullptr, 0);
    SetString_14047FA30(self->bindings[1].name, nullptr, 0);
    SetString_14047FA30(self->bindings[2].name, nullptr, 0);
    SetString_14047FA30(self->bindings[3].name, nullptr, 0);
    self->children = nullptr;
    self->count = 0;
    self->parent = nullptr;
    self->enabled = true;
    self->mode = 5;
}
} // namespace PanelInitDetail

// @decomp va=0x1404bf1e0 symbol=Panel_Ctor_1404BF1E0 status=cleaned name=Panel_Ctor_1404BF1E0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Panel_Ctor_1404BF1E0(Panel* self)
{
    InitPanelClassAndFields(self);
    PanelInitDetail::InitPanel_1404C2D50(reinterpret_cast<PanelInitDetail::Panel*>(self), 0, 0, 64, 24);
    return self;
}

// @decomp va=0x1404c0570 symbol=Panel_CtorParent_1404C0570 status=cleaned name=Panel_CtorParent_1404C0570 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Panel_CtorParent_1404C0570(Panel* self, Panel* parent)
{
    InitPanelClassAndFields(self);
    PanelInitDetail::InitPanel_1404C2D50(reinterpret_cast<PanelInitDetail::Panel*>(self), 0, 0, 64, 24);
    if (parent)
        self->vtbl->SetParent(self, parent->vtbl->GetVPanel(parent));
    else
        self->vtbl->SetParent(self, nullptr);
    return self;
}

// @decomp va=0x1404c1920 symbol=Panel_CtorParentName_1404C1920 status=cleaned name=Panel_CtorParentName_1404C1920 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Panel_CtorParentName_1404C1920(Panel* self, Panel* parent, const char* panelName)
{
    InitPanelClassAndFields(self);
    PanelInitDetail::InitPanel_1404C2D50(reinterpret_cast<PanelInitDetail::Panel*>(self), 0, 0, 64, 24);
    size_t len = panelName ? (strlen(panelName) + 1) : 0;
    PanelInitDetail::SetString_14047FA30(&self->m_f70.ptr, panelName, len);
    if (parent)
        self->vtbl->SetParent(self, parent->vtbl->GetVPanel(parent));
    else
        self->vtbl->SetParent(self, nullptr);
    self->m_fF8 |= 1;
    return self;
}
