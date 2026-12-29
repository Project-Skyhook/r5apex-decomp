// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include <string.h>
#include <new>

// --- Merged from sc2_hud_event_ctor.cpp ---
namespace src_m0 {
// HUD/RUI: constructs a named message/event object with optional entity handle and flag.

namespace HudEventObj
{
struct UtlBuffer
{
    u64 f0, f8, f10, f18;
    FORCEINLINE void Init() { f0 = 0; f8 = 0; f10 = 0; f18 = 0; }
};
struct Entity { u8 pad[8]; u32 handle; };
struct EventObj
{
    void* vtable;
    u8 active;
    u8 pad09[7];
    u64 f10;
    u64 f18;
    void* owner;
    UtlBuffer name;
    u32 handle;
    u8 flag;
};
extern "C" void* g_Vtable_141490B30[];
extern "C" void SetString_14047FA30(UtlBuffer*, const char*, size_t);
}
using namespace HudEventObj;

// @decomp va=0x140973290 symbol=HudEvent_Ctor_140973290 status=cleaned name=sub_140973290 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE EventObj* HudEvent_Ctor_140973290(EventObj* self, void* owner, const char* name, Entity* ent, bool flag)
{
    self->active = 1;
    self->f10 = 0;
    self->f18 = 0;
    self->vtable = g_Vtable_141490B30;
    self->owner = owner;
    self->name.Init();
    SetString_14047FA30(&self->name, name, name ? (static_cast<s64>(strlen(name)) + 1) : 0);
    self->handle = 0xffffffffu;
    self->handle = ent ? ent->handle : 0xffffffffu;
    self->flag = flag;
    return self;
}
} // namespace src_m0

// --- Merged from zq2e_list_navigation.cpp ---
namespace src_m1 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(reinterpret_cast<void**>(self->methods)[Offset / 8])(self, args...);
}
extern "C" Object* Surface_14D40B3B0;
extern "C" int Normalize_1402298B0(int);
extern "C" int Navigation_14D410874;
struct List
{
    void** methods;
    byte pad[0x2e8 - 8];
    void** items;
    byte gap[16];
    int count;
    byte data[0x8c];
    void* selected;
    byte reserved[0x24];
    unsigned flags;
    byte spare[3];
    bool wrap;

    FORCEINLINE bool Select(u16 index, int direction)
    {
        return Call<0x868, bool>(this, index, direction, true, true, false);
    }
    FORCEINLINE u16 CurrentIndex()
    {
        u16 index = 0;
        for (int i = 0; i < count; ++i)
        {
            if (selected == items[i])
            {
                index = u16(i);
                break;
            }
        }
        return index;
    }
};
extern "C" List* Next_1404D3A90(List*);
extern "C" List* Previous_1404D3930(List*);
extern "C" void BaseKey_1404C72B0(List*, int);
extern "C" int FirstVisible_140943590(List*, bool);
extern "C" int LastVisible_140943710(List*, bool);
}

// @decomp va=0x140941360 symbol=ListNavigation_140941360 status=cleaned name=PanelList::OnKeyCodePressed subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ListNavigation_140941360(List* self, int key)
{
    bool handled = false;
    switch (Normalize_1402298B0(_mm_cvtsi128_si32(_mm_cvtsi32_si128(key))))
    {
    case 90: case 245: case 261: case 267:
        if (Navigation_14D410874)
            return;
        if (self->flags & 1)
        {
            if (!self->selected)
            {
                if (self->count > 0)
                {
                    handled = self->Select(0, 1);
                    Navigation_14D410874 = 1;
                }
            }
            else
            {
                if (self->selected == self->items[self->count - 1])
                {
                    if (Next_1404D3A90(self))
                        BaseKey_1404C72B0(self, key);
                    else if (self->wrap)
                    {
                        self->Select(0, 1);
                        Navigation_14D410874 = 1;
                    }
                }
                else
                {
                    handled = self->Select(self->CurrentIndex() + 1, 1);
                    Navigation_14D410874 = 1;
                }
                Call<0x8d8, void>(self);
            }
        }
        else
        {
            if (self->flags & 2)
            {
                int index = LastVisible_140943710(self, true);
                if (u16(self->count) - 1 > index)
                {
                    Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Focus");
                    Call<0x878, void>(self, index + 1);
                    Call<0x8d0, void>(self);
                    Call<0x8d8, void>(self);
                }
                else
                    Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Deny");
            }
            return;
        }
        if (!handled)
            BaseKey_1404C72B0(self, key);
        return;
    case 88: case 243: case 262: case 268:
        if (Navigation_14D410874)
            return;
        if (self->flags & 1)
        {
            if (!self->selected)
            {
                if (self->count > 0)
                {
                    handled = self->Select(self->count - 1, 0);
                    Navigation_14D410874 = 1;
                }
            }
            else
            {
                if (self->selected == self->items[0])
                {
                    if (Previous_1404D3930(self))
                        BaseKey_1404C72B0(self, key);
                    else if (self->wrap)
                    {
                        self->Select(self->count - 1, 0);
                        Navigation_14D410874 = 1;
                    }
                }
                else
                {
                    handled = self->Select(self->CurrentIndex() - 1, 0);
                    Navigation_14D410874 = 1;
                }
                Call<0x8d8, void>(self);
            }
        }
        else
        {
            if (self->flags & 2)
            {
                int index = FirstVisible_140943590(self, true);
                if (index != 0)
                {
                    Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Focus");
                    Call<0x878, void>(self, index - 1);
                    Call<0x8d0, void>(self);
                    Call<0x8d8, void>(self);
                }
                else
                    Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Deny");
            }
            return;
        }
        if (!handled)
            BaseKey_1404C72B0(self, key);
        return;
    }
    if (!handled)
        BaseKey_1404C72B0(self, key);
}
} // namespace src_m1

// --- Merged from zqsp_cockpit.cpp ---
namespace src_m2 {
namespace CockpitInit
{
struct Node
{
    u16 left, right, parent, color;
    const char* item;
};
struct Tree
{
    bool (*less)(const char* const&, const char* const&);
    Node* nodes;
    u16 capacity;
    byte gap[20];
    u16 last;
};
struct Vector2 { float x, y; };
struct Controller
{
    struct Methods
    {
        void (*init)(Controller*, void*, void*);
    }* methods;
    void* parent;
    void* data;
    void* next;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
struct Cockpit
{
    void* methods;
    byte pad[8];
    void* secondary[4];
    byte base[0x518 - 0x30];
    const char* name;
    byte pad2[0x750 - 0x520];
    int flags;
    byte pad3[0xff0 - 0x754];
    bool enabled;
    byte pad4[0x1340 - 0xff1];
    float transform[12];
    bool active;
    float angles[3];
    bool visible;
    float fov;
    float orientation[12];
    u64 values[4];
    int count;
    float state[15];
    u64 other[6];
    int index;
    byte gap[0x1480 - 0x144c];
    Controller* controller;
    void* attachment;
    float offsets[5], scales[5];
    bool dirty[5];
    int sections[5];
    bool ready[5];
    Vector2 positions[5];
};
static_assert(offsetof(Cockpit, positions) == 0x14dc && offsetof(Cockpit, orientation) == 0x1388, "Cockpit layout");
extern "C" Node* At_140481D30(Tree*, u16);
extern "C" u16 Find_140480FF0(Tree*, const char* const&);
extern "C" const char* Intern_14047BDA0(Tree*, const char*);
extern "C" Tree Pool_1647CCF48;
extern "C" void Construct_1406928A0(Cockpit*);
extern "C" void Activate_1405FB900(Cockpit*);
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" byte Methods_141493030[], Methods_141492698[], Methods_141491C68[], Methods_141492658[], Methods_141491BA8[];
extern "C" Controller::Methods Methods_141492FC8;
extern "C" Vector2 Default_1693C2A40;

static FORCEINLINE const char* Lookup(const char* name)
{
    Tree& pool = Pool_1647CCF48;
    const char* key = name;
    u16 index = Find_140480FF0(&pool, key);
    if (index < pool.capacity && index <= pool.last && At_140481D30(&pool, index)->left != index)
    {
        if (const char* text = pool.nodes[index].item)
            return text;
    }
    return Intern_14047BDA0(&pool, name);
}
static FORCEINLINE void Identity(float* m)
{
    memset(m, 0, sizeof(float)*12);
    m[0] = 1.f;
    m[5] = 1.f;
    m[10] = 1.f;
}
}
using namespace CockpitInit;

// @decomp va=0x14096b250 symbol=ConstructCockpit_14096B250 status=cleaned name=ConstructTitanCockpit subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Cockpit* ConstructCockpit_14096B250(Cockpit* e)
{
    Construct_1406928A0(e);
    e->active = false;
    e->methods = Methods_141493030;
    e->secondary[0] = Methods_141492698;
    e->secondary[1] = Methods_141491C68;
    e->secondary[2] = Methods_141492658;
    e->secondary[3] = Methods_141491BA8;
    *reinterpret_cast<volatile __unaligned u64*>(e->angles) = 0;
    e->angles[2] = 0;
    e->visible = false;
    e->fov = 70.f;
    for (int i = 0; i < 4; ++i)
        e->values[i] = 0;
    e->count = 0;
    for (int i = 0; i < 6; ++i)
        e->other[i] = 0;
    e->index = 0;
    memset(e->state, 0, sizeof(e->state));
    e->attachment = nullptr;
    Identity(e->orientation);
    e->name = Lookup("titan_cockpit");
    _ReadWriteBarrier();
    e->enabled = true;
    Activate_1405FB900(e);

    e->offsets[0] = 0.f;
    e->scales[0] = 1.f;
    e->sections[0] = 0;
    e->positions[0].x = Default_1693C2A40.x;
    e->positions[0].y = Default_1693C2A40.y;
    e->dirty[0] = false;
    e->ready[0] = false;
    e->offsets[1] = 0.f;
    e->scales[1] = 1.f;
    e->sections[1] = 0;
    Allocator* alloc = Memory_14D40B538;
    e->positions[1].x = Default_1693C2A40.x;
    e->positions[1].y = Default_1693C2A40.y;
    e->dirty[1] = false;
    e->ready[1] = false;
    for (int i = 2; i < 5; ++i)
    {
        e->offsets[i] = 0.f;
        e->scales[i] = 1.f;
        e->sections[i] = 0;
        e->positions[i].x = Default_1693C2A40.x;
        e->positions[i].y = Default_1693C2A40.y;
        e->dirty[i] = false;
        e->ready[i] = false;
    }
    if (!alloc)
    {
        alloc = CreateAllocator_140462930();
        Memory_14D40B538 = alloc;
    }
    auto* ctrl = static_cast<Controller*>(alloc->Alloc(sizeof(Controller)));
    if (ctrl)
    {
        ctrl->methods = &Methods_141492FC8;
        ctrl->parent = nullptr;
        ctrl->data = nullptr;
        ctrl->next = nullptr;
    }
    else
        ctrl = nullptr;
    e->controller = ctrl;
    ctrl->methods->init(ctrl, nullptr, nullptr);
    e->flags |= 1;
    Identity(e->transform);
    return e;
}
} // namespace src_m2

// --- Merged from zqsp_detent.cpp ---
namespace src_m3 {
namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        byte pad[0x130 - 0xc8];
        void (*SetVisible)(Panel*, bool);
        byte gap[0x470 - 0x138];
        void (*Enable)(Panel*, bool);
    }* methods;
    byte pad[0x76e - 8];
    bool pending;
    byte reserved[0x7c0 - 0x76f];
    double released;
    double pressed;
    byte gap[0x18];
    bool deferred;
    bool waiting;
    byte spare[2];
    float delay;
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}
struct Engine
{
    struct Methods
    {
        void* pad[23];
        void (*Command)(Engine*, const char*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* pad[74];
        void (*Enable)(Surface*, bool);
    }* methods;
};
struct Settings
{
    byte pad[0x404];
    bool timed;
    bool pause;
};
struct Delay
{
    byte pad[0x68];
    float value;
};
extern "C" Settings* Settings_14D4DCFC0;
extern "C" Panel* Root_14D4DCFE8;
extern "C" Engine* Engine_14D415040;
extern "C" Surface* Surface_14D40B3B0;
extern "C" bool Active_14D4D975E;
extern "C" bool Paused_14D4D975F;
extern "C" void* OtherContext_14D4D9700;
extern "C" void* OnResume_141722408;
extern "C" byte PanelType_1428825B0[];
extern "C" byte RuiPanelType_14288DCF8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, byte*, byte*, int);
extern "C" void Notify_141055BF0(void*, void*, void*, int, void*, void*);
extern "C" double Time_140466C00();
extern "C" void Reset_14094D170();
extern "C" void BaseKey_140927BE0(Panel*, int);

static FORCEINLINE void SetDetent(Panel* self, bool visible)
{
    auto* panel = Find(self, "DetentText");
    auto* rui = DynamicCast_14119FA5C(panel, 0, PanelType_1428825B0, RuiPanelType_14288DCF8, 0);
    rui->methods->SetVisible(rui, visible);
}

static FORCEINLINE void DisableUI(Panel* self)
{
    self->methods->Enable(self, false);
    Surface_14D40B3B0->methods->Enable(Surface_14D40B3B0, false);
    Root_14D4DCFE8->methods->Enable(Root_14D4DCFE8, false);
}
}

// @decomp va=0x14094ada0 symbol=DetentKey_14094ADA0 status=cleaned name=DetentKey subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void DetentKey_14094ADA0(Panel* __restrict self, int code)
{
    if (self->waiting && (code == 0x73 || code == 0x41))
    {
        self->waiting = false;
        self->released = Time_140466C00();
        SetDetent(self, false);
        Reset_14094D170();
        Engine_14D415040->methods->Command(Engine_14D415040, "unpause nomsg");
        Paused_14D4D975F = Settings_14D4DCFC0->pause;
        if (OnResume_141722408)
            Notify_141055BF0(OtherContext_14D4D9700, OnResume_141722408, nullptr, 0, nullptr, nullptr);
        Active_14D4D975E = true;
        DisableUI(self);
        return;
    }
    BaseKey_140927BE0(self, code);
}
} // namespace src_m3

// --- Merged from zqsp_displaytime.cpp ---
namespace src_m4 {
namespace
{
struct RuiState { unsigned handle; };
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        byte pad[0x130 - 0xc8];
        void (*SetVisible)(Panel*, bool);
        byte gap[0x470 - 0x138];
        void (*Enable)(Panel*, bool);
    }* methods;
    byte pad[0x280 - 8];
    RuiState rui;
    byte content[0x76e - 0x284];
    bool pending;
    byte reserved[0x7c0 - 0x76f];
    double released;
    double pressed;
    byte gap[0x18];
    bool deferred;
    bool waiting;
    byte spare[2];
    float delay;
    Panel* overlay;
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}
struct Settings
{
    const char text[256];
    const char alternate[256];
    byte pad[0x204];
    bool timed;
    bool pause;
};
extern "C" Settings* Settings_14D4DCFC0;
extern "C" byte PanelType_1428825B0[];
extern "C" byte RuiPanelType_14288DCF8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, byte*, byte*, int);
extern "C" double Time_140466C00();

struct Input
{
    struct Methods
    {
        void* pad[19];
        bool (*Alternate)(Input*);
    }* methods;
};
struct RuiSlot { void* instance; byte pad[32]; };
struct Lookup { void* instance; void* data; };
extern "C" Input Input_1422D0710;
extern "C" RuiSlot Slots_1646E4688[];
extern "C" void SetText_1409386A0(RuiState*, Panel*, const char*, const char*);
extern "C" bool EnsureRui_140937EF0(RuiState*, Panel*);
extern "C" void* (*FindField_14D4109F0)(Lookup*, const char*, void*, u8);
}

// @decomp va=0x14094d220 symbol=DisplayTime_14094D220 status=cleaned name=DisplayTime subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void DisplayTime_14094D220(Panel* self)
{
    if (!self->overlay)
    {
        auto* child = Find(self, "DetentText");
        self->overlay = DynamicCast_14119FA5C(child, 0, PanelType_1428825B0, RuiPanelType_14288DCF8, 0);
        if (!self->overlay)
            return;
    }
    self->overlay->methods->SetVisible(self->overlay, true);
    bool alternate = Input_1422D0710.methods->Alternate(&Input_1422D0710);
    auto* panel = self->overlay;
    const char* field = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>("detentText"))));
    auto* settings = Settings_14D4DCFC0;
    auto* state = &panel->rui;
    SetText_1409386A0(state, panel, field, alternate ? settings->alternate : settings->text);

    float elapsed = float(Time_140466C00() - self->pressed);
    auto* rui = &self->overlay->rui;
    if (!EnsureRui_140937EF0(rui, self->overlay) || rui->handle == ~0u)
        return;
    auto* instance = Slots_1646E4688[rui->handle & 0xfff].instance;
    if (!instance)
        return;
    Lookup lookup;
    lookup.instance = instance;
    lookup.data = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    auto* value = static_cast<float*>(FindField_14D4109F0(&lookup, "displayTime", nullptr, 5));
    if (value)
        *value = elapsed;
}
} // namespace src_m4

// --- Merged from zqsp_follow.cpp ---
namespace src_m5 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Vector
{
    float x, y, z;
};
struct Entity
{
    void** methods;
    int handle;
};
struct Panel
{
    byte pad[0x120];
    s64 parent;
};
struct Element;
struct Owner
{
    byte pad[0xfa30];
    Element** items;
    byte gap[16];
    int count;

    FORCEINLINE void Remove(Element* item)
    {
        for (int i = 0; i < count; ++i)
        {
            if (items[i] == item)
            {
                if (i != -1 && count > 0)
                {
                    if (i != count - 1)
                        items[i] = items[count - 1];
                    --count;
                }
                return;
            }
        }
    }
};
struct Element
{
    byte pad[0x28];
    Panel* panel;
    byte reserved[8];
    Owner* owner;
    byte gap[0xa8 - 0x40];
    int flags, mode;
    byte extra[0x110 - 0xb0];
    Vector position;
    bool valid;
    byte unknown[0x138 - 0x11d];
    int handle;
    Vector offset;
    float x, y;
};
extern "C" Object* Interface_14D40B3C0;
extern "C" Object* Manager_14D40B358;
extern "C" char Module_167F4FAF0[];
extern "C" void Track_14097B5C0(Owner*, Element*);
}

// @decomp va=0x140983ab0 symbol=FollowPanel_140983AB0 status=cleaned name=FollowPanel subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void FollowPanel_140983AB0(Element* self, Entity* entity, const Vector& offset,
                                                      float x, float y, int mode)
{
    if (!entity)
    {
        self->owner->Remove(self);
        self->flags &= ~1;
        return;
    }

    self->handle = entity->handle;
    self->offset.x = offset.x;
    self->offset.y = offset.y;
    self->offset.z = offset.z;
    static_cast<volatile Element*>(self)->x = x;
    self->y = y;
    const Vector& origin = Call<0x40, const Vector&>(entity);
    self->position.x = origin.x;
    self->position.y = origin.y;
    self->position.z = origin.z;
    _WriteBarrier();
    self->position.x += self->offset.x;
    _ReadWriteBarrier();
    self->position.y += static_cast<volatile Element*>(self)->offset.y;
    _ReadWriteBarrier();
    self->position.z += self->offset.z;
    _WriteBarrier();
    self->valid = true;
    s64 parent = self->panel->parent;
    void* panel = parent != -1 ? Call<0x98, void*>(Interface_14D40B3C0, parent) : nullptr;
    if (!panel || !Call<0x270, void*>(Manager_14D40B358, panel, Module_167F4FAF0))
    {
        Track_14097B5C0(self->owner, self);
        self->flags |= 1;
        self->mode = mode;
    }
}
} // namespace src_m5

// --- Merged from zqsp_hud.cpp ---
namespace src_m6 {
// HUD and RUI: resets global GameUI HUD state to defaults.


namespace HudState
{
struct Item
{
    u64 data[3];
    FORCEINLINE Item()
    {
        data[0] = 0;
        data[1] = 0;
        data[2] = 0;
    }
};
struct Vector { float x, y, z; };
struct __declspec(align(16)) Group
{
    int a, b, c, d;
    FORCEINLINE Group() : a(0), b(0), c(0), d(0) {}
};

struct State
{
    bool active;
    int count, selected, mode, index;
    float x, y;
    bool dirty;
    Item items[1152];
    Group groups[43];
    u64 handle;
    unsigned values[16];
    int unused;
    unsigned extra[16];
    int range[2];
    int pad;
    int second[2];
    Vector positions[3];
    int limits[2];
    int status;
    Group columns[23];
    byte gap[32];
    void* owner;
    byte gap2[32];
    void* next;
};
extern "C" State State_16A2EC8E0;
extern "C" Vector Origin_167215060;
static_assert(offsetof(State, owner) == 0x7130, "HUD state layout");
}
using namespace HudState;

// @decomp va=0x140965b30 symbol=ResetHudState status=cleaned name=ResetHudState subsys=hud_and_rui
extern "C" DECOMP_NOINLINE State* ResetHudState()
{
    auto& state = State_16A2EC8E0;
    state.active = false;
    state.count = 0;
    state.selected = -1;
    state.mode = 7;
    state.index = -1;
    state.x = -1.f;
    state.y = -1.f;
    state.dirty = false;
    new (state.items) Item[1152];
    new (state.groups) Group[43];
    state.handle = 0;
    state.unused = 0;
    state.range[0] = state.range[1] = -1;
    state.second[0] = state.second[1] = -1;
    state.positions[0] = Origin_167215060;
    state.positions[1] = Origin_167215060;
    state.positions[2] = Origin_167215060;
    state.limits[0] = state.limits[1] = -1;
    state.status = 0;
    new (state.columns) Group[23];
    memset(state.values, 0, sizeof(state.values));
    memset(state.extra, 0, sizeof(state.extra));
    state.owner = nullptr;
    state.next = nullptr;
    return &state;
}
} // namespace src_m6

// --- Merged from zqsp_hudelem.cpp ---
namespace src_m7 {
namespace ScriptHud
{
struct Color { byte r, g, b, a; };
struct Panel
{
    struct Methods
    {
        void* head[24];
        const char* (*Name)(Panel*);
        void* reserved[14];
        bool (*IsVisible)(Panel*);
        void* pad[157];
        bool (*HasColor)(Panel*);
        void* gap[44];
        void (*GetColor)(Panel*, byte*);
    }* methods;
    byte pad[0xd8];
    Color color;
};
struct Element
{
    void* methods;
    void* links[3];
    void* reserved;
    Panel* panel;
    s64 script;
    void* hud;
    void* data[4];
    char name[64];
    bool visible;
    int z;
    u32 flags;
    byte pad[4];
    float angle, scaleX, scaleY;
    bool clamp, enabled;
    float size[4];
    byte gap[48];
    float position[4];
    byte gap2[12];
    bool hasEntity, pending, hidden, active;
    byte gap3[20];
    union
    {
        u32 color;
        byte rgba[4];
    };
    int handle;
    float offset[3], center[2];
    void* other;
    void* autoText;
    float alpha;
    struct Channel { void* fields[4]; } channels[7];
    void* extra[5];
};
static_assert(offsetof(Element, channels)==0x168 && offsetof(Element, extra)==0x248, "HUD element layout");
static_assert(offsetof(Panel::Methods, HasColor)==0x628 && offsetof(Panel::Methods, GetColor)==0x790, "Panel color methods");
extern "C" byte Methods_1414912D0[];
extern "C" void CClientScriptHudElement_SetPanel(Element*, Panel*);
}
using namespace ScriptHud;

// @decomp va=0x14097d590 symbol=ConstructHudElement_14097D590 status=cleaned name=ConstructHudElement subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Element* ConstructHudElement_14097D590(Element* e, Panel* panel, void* hud)
{
    e->methods = Methods_1414912D0;
    e->links[0] = nullptr;
    e->links[1] = nullptr;
    e->links[2] = nullptr;
    e->color = 0;
    e->handle = -1;
    e->autoText = nullptr;
    e->hud = hud;
    e->panel = nullptr;
    CClientScriptHudElement_SetPanel(e, panel);
    Panel* p = e->panel;
    e->data[0] = nullptr;
    e->data[1] = nullptr;
    e->data[2] = nullptr;
    e->data[3] = nullptr;
    strcpy(e->name, p->methods->Name(p));
    e->script = -1;
    e->angle = 0.f;
    e->scaleX = .85f;
    e->scaleY = .85f;
    e->clamp = false;
    e->enabled = true;
    e->alpha = 1.f;
    e->size[0] = 1.f;
    e->size[1] = 1.f;
    e->size[2] = 0.f;
    e->size[3] = 0.f;
    e->position[0] = 1.f;
    e->position[1] = 1.f;
    e->position[2] = 0.f;
    e->position[3] = 0.f;
    e->flags = 0;
    e->offset[0] = 0.f;
    e->offset[1] = 0.f;
    e->offset[2] = 0.f;
    p = e->panel;
    e->center[0] = .5f;
    e->center[1] = .5f;
    byte alpha;
    if (p->methods->HasColor(p))
    {
        byte color[4];
        e->panel->methods->GetColor(e->panel, color);
        e->rgba[0] = color[0];
        e->rgba[1] = color[1];
        e->rgba[2] = color[2];
        _ReadWriteBarrier();
        alpha = color[3];
    }
    else
    {
        Color c = e->panel->color;
        e->rgba[0] = c.r;
        e->rgba[1] = c.g;
        e->rgba[2] = c.b;
        alpha = c.a;
    }
    e->rgba[3] = alpha;
    e->visible = e->panel->methods->IsVisible(e->panel);
    e->z = -1;
    for (int i = 0; i < 7; ++i)
    {
        auto& channel = e->channels[i];
        channel.fields[0] = nullptr;
        channel.fields[1] = nullptr;
        channel.fields[2] = nullptr;
        channel.fields[3] = nullptr;
    }
    e->extra[0] = nullptr;
    e->extra[1] = nullptr;
    e->extra[2] = nullptr;
    e->extra[3] = nullptr;
    e->pending = false;
    e->hidden = false;
    e->hasEntity = false;
    e->active = false;
    e->extra[4] = nullptr;
    return e;
}
} // namespace src_m7

// --- Merged from zqsp_listpos.cpp ---
namespace src_m8 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x778 - 0x8];
        void (*SetValue)(Panel*, int);
        int (*GetValue)(Panel*);
        byte pad788[0x8d0 - 0x788];
        void (*UpdateFirst)(Panel*);
        void (*UpdateLast)(Panel*);
    }* methods;
    byte pad[0x2e8 - 8];
    Panel** items;
    byte gap[0x10];
    int count;
    byte reserved[0x388 - 0x304];
    Panel* viewport;
    void* unused;
    Panel* scroll;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void GetBounds(int& x, int& y, int& w, int& h)
    {
        GetPos(x, y);
        GetSize(w, h);
    }
};
extern "C" int FirstVisible_140943590(Panel*, bool);
extern "C" int LastVisible_140943710(Panel*, bool);
}

// @decomp va=0x140942170 symbol=ScrollTo_140942170 status=cleaned name=ScrollTo subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ScrollTo_140942170(Panel* self, u16 index)
{
    if (index >= self->count)
        return;

    int x, y, w, h, vx, vy, vw, vh;
    self->items[index]->GetBounds(x, y, w, h);
    self->viewport->GetBounds(vx, vy, vw, vh);
    int first = FirstVisible_140943590(self, false);
    int last = LastVisible_140943710(self, false);
    int delta;
    if (index > first)
    {
        if (index < last)
            return;
        delta = y - vh + h;
        int px, py;
        self->items[0]->GetPos(px, py);
        delta = py - delta > 0 ? py : delta;
    }
    else
        delta = y;

    self->scroll->methods->SetValue(self->scroll,
        self->scroll->methods->GetValue(self->scroll) + delta);
    for (int i = 0; i < self->count; ++i)
    {
        int px, py;
        self->items[i]->GetPos(px, py);
        self->items[i]->SetPos(px, py - delta);
    }
    self->methods->UpdateFirst(self);
    self->methods->UpdateLast(self);
}
} // namespace src_m8

// --- Merged from zqsp_scrollprogress.cpp ---
namespace src_m9 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Label
{
    void** methods;
    byte pad[0x204 - 8];
    float alpha;
    byte gap[0x288 - 0x208];
    void* image;
    byte data[0x2f9 - 0x290];
    bool wrap, currentWrap, center, currentCenter;
};
struct List
{
    void** methods;
    byte pad[0x300 - 8];
    int count;
    byte gap[0x3a0 - 0x304];
    Label* down;
    Label* up;
    Label* progress;
};
extern "C" Object* Localize_14D40B388;
extern "C" void SetText_1404FEE10(void*, const char*, bool, bool);
extern "C" void SetWide_1404AB7F0(Label*, const wchar_t*, bool);
extern "C" int First_140943590(List*, int);
extern "C" int Last_140943710(List*, int);
extern "C" int Format_14047CAC0(wchar_t*, int, const wchar_t*, ...);

static FORCEINLINE const wchar_t* Find(const char* name)
{
    return Call<0x58, const wchar_t*>(Localize_14D40B388, name);
}
static FORCEINLINE void SetIcon(Label* label, const char* name)
{
    SetText_1404FEE10(label->image, name, false, false);
    auto** methods = label->methods;
    using FindKey = u16 (*)(Label*, const wchar_t*);
    using SetKey = void (*)(Label*, u16);
    u16 key = reinterpret_cast<FindKey>(methods[0x880 / 8])(label, Find(name));
    reinterpret_cast<SetKey>(methods[0x800 / 8])(label, key);
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    Call<0x240, void>(label, false, false);
    Call<0x28, void>(label);
}
}

// @decomp va=0x1409431c0 symbol=ScrollProgress_1409431C0 status=cleaned name=PanelList::UpdateScrollProgress subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ScrollProgress_1409431C0(List* self)
{
    if (!Call<0x890, bool>(self))
        return;
    SetIcon(self->up, "#GameUI_Icons_UP_ARROW");
    self->up->alpha = 100.f;
    SetIcon(self->down, "#GameUI_Icons_DOWN_ARROW");
    self->down->alpha = 100.f;
    int first = First_140943590(self, 0);
    int last = Last_140943710(self, 0);
    if (first > 0)
        self->up->alpha = 255.f;
    if (last < self->count - 1)
        self->down->alpha = 255.f;

    int total = self->count;
    first = First_140943590(self, 0);
    last = Last_140943710(self, 0);
    struct Text
    {
        wchar_t total[64], last[64], first[64], progress[128];
    } text;
    Format_14047CAC0(text.total, 128, L"%d", u16(total));
    Format_14047CAC0(text.first, 128, L"%d", first + 1);
    Format_14047CAC0(text.last, 128, L"%d", last + 1);
    auto** methods = Localize_14D40B388->methods;
    using Construct = void (*)(Object*, wchar_t*, int, const wchar_t*, int, ...);
    const wchar_t* format = Find("#L4D360UI_Scroll_Progress");
    auto formatPtr = _mm_cvtsi64_si128((s64)format);
    reinterpret_cast<Construct>(methods[0x98 / 8])(Localize_14D40B388, text.progress, 256,
        reinterpret_cast<const wchar_t*>(_mm_cvtsi128_si64(formatPtr)), 3,
        text.first, text.last, text.total);
    SetWide_1404AB7F0(self->progress, text.progress, false);
}
} // namespace src_m9

// --- Merged from zqsp_slidertrack.cpp ---
namespace src_m10 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;

extern "C" byte Invalid_1423323C0[];
extern "C" double ToDouble_1411B2F0C(const char*);
struct Value
{
    byte pad[0x50];
    const char* text;
};
struct ConVar
{
    byte pad[0x48];
    Value* parent;
};
struct Reference
{
    void* methods;
    ConVar* variable;
    FORCEINLINE float Read()
    {
        return float(ToDouble_1411B2F0C(variable->parent->text));
    }
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x130 - 0x8];
        void (*SetVisible)(Panel*, bool);
        byte pad138[0x1f8 - 0x138];
        bool (*IsVisible)(Panel*);
    }* methods;
    byte pad[0x2e8 - 8];
    Panel* track;
    Panel* thumb;
    byte gap[0x18];
    bool inverted;
    byte spare[7];
    float low;
    float high;
    float value;
    byte reserved[12];
    Reference* fallback;
    Reference* current;
    byte data[0x24];
    int inset;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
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
#pragma float_control(precise, on, push)
static FORCEINLINE float Clamp(float fraction)
{
    float result = 0.0f;
    if (!(fraction < 0.0f))
        result = 1.0f < fraction ? 1.0f : fraction;
    return result;
}
#pragma float_control(pop)
extern "C" void UpdateSlider_14094FF80(Panel*, float);
}

// @decomp va=0x14094e240 symbol=LayoutSlider_14094E240 status=cleaned name=LayoutSlider subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void LayoutSlider_14094E240(Panel* self)
{
    if (self->track)
    {
        int first, second, unusedFirst, unusedSecond;
        self->GetSize(unusedFirst, first);
        int y = first / 2;
        self->track->GetSize(unusedSecond, second);
        unsigned position;
        _subborrow_u32(0, y, second / 2, &position);
        y = position;
        self->GetSize(first, unusedFirst);
        int width = first;
        self->track->GetSize(second, unusedSecond);
        int x = self->inset - second + width;
        self->track->SetPos(x, y);

        if (self->thumb)
        {
            float value;
            if (self->current && self->current->methods != Invalid_1423323C0)
                value = self->current->Read();
            else if (self->fallback && self->fallback->methods != Invalid_1423323C0)
                value = self->fallback->Read();
            else
                value = self->high;
            float fraction = (value - self->low) / (self->high - self->low);
            fraction = Clamp(fraction);
            if (self->inverted)
                fraction = 1.0f - fraction;
            self->track->GetSize(first, unusedFirst);
            int trackWidth = first;
            self->thumb->GetSize(second, unusedSecond);
            int thumbX = int(x + trackWidth * fraction - second / 2);
            self->thumb->SetPos(thumbX, 0);
            self->thumb->methods->SetVisible(self->thumb, self->methods->IsVisible(self));
        }
        self->track->methods->SetVisible(self->track, self->methods->IsVisible(self));
    }
    else if (self->thumb)
        self->thumb->methods->SetVisible(self->thumb, false);
    UpdateSlider_14094FF80(self, self->value);
}
} // namespace src_m10

// --- Merged from zqsp_statepaint.cpp ---
namespace src_m11 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Surface_14D40B3B0;
extern "C" Object* Manager_14D40B358;
struct Setting
{
    byte pad[0x6c];
    int value;
};
struct Panel
{
    void** methods;
    byte pad[0x485 - 8];
    bool painted;
    byte gap[0x494 - 0x486];
    int type;
    byte extra[0x4bc - 0x498];
    int width;
    byte data[12];
    unsigned color;
    byte rest[0x4f8 - 0x4d0];
    int thickness, reserved;
    int normal, selected, size;
    byte other[4];
    byte pixels[1];
};
extern "C" Setting* Enabled_1423325A8;
extern "C" void Update_1409495A0(Panel*);
extern "C" int State_140944F10(Panel*);
}

// @decomp va=0x140946120 symbol=StatePaint_140946120 status=cleaned name=StatePaint subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void StatePaint_140946120(Panel* self)
{
    self->painted = false;
    if (self->type == 7)
    {
        if (!Enabled_1423325A8->value)
            return;
    }
    else if (self->type == 3)
        Update_1409495A0(self);

    struct Color { byte r, g, b, a; };
    int w, h;
    auto* manager = Manager_14D40B358;
    auto** getSize = manager->methods + 0x60 / 8;
    using GetSize = void (*)(Object*, void*, int*, int*);
    reinterpret_cast<GetSize>(*getSize)(manager, Call<0, void*>(self), &w, &h);
    int x = 0;
    if ((self->type == 5 || self->type == 6) && State_140944F10(self) == 4 && self->width)
        w = self->width;
    if (self->type == 10)
        x = h;
    bool draw = false;
    int state = State_140944F10(self);
    switch (state)
    {
    case 0: case 1: case 3:
        draw = false;
        break;
    case 2: case 4:
        draw = true;
        break;
    }
    if (self->type == 10)
    {
        Color white = {255, 255, 255, 255};
        Call<0x68, void>(Surface_14D40B3B0, white);
        if (state == 2)
        {
            Call<0x588, void>(Surface_14D40B3B0, self->selected, self->size, self->pixels);
            Call<0x158, void>(Surface_14D40B3B0, self->selected);
        }
        else
            Call<0x158, void>(Surface_14D40B3B0, self->normal);
        Call<0x168, void>(Surface_14D40B3B0, 0, 0, w, h);
    }
    else if (draw)
    {
        Call<0x68, void>(Surface_14D40B3B0, self->color);
        int top = (h - self->thickness) / 2;
        Call<0x80, void>(Surface_14D40B3B0, x, top, x + w, top + self->thickness);
    }
}
} // namespace src_m11

// --- Merged from zqsp_textpos.cpp ---
namespace src_m12 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Choice
{
    byte data[72];
};
struct Localize
{
    struct Methods
    {
        void* pad[11];
        const wchar_t* (*Find)(Localize*, const char*);
        void* slot;
        int (*ToUnicode)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        byte pad[0x2e0];
        int (*GetCharacterWidth)(Surface*, int, wchar_t);
        void (*GetTextSize)(Surface*, int, const wchar_t*, int&, int&);
    }* methods;
};
extern "C" Localize* Localize_14D40B388;
extern "C" Surface* Surface_14D40B3B0;
extern "C" const char* Text_14047FB40(Choice*);
extern "C" wchar_t* CopyText_1411BC214(wchar_t*, const wchar_t*, size_t);
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
    }* methods;
    byte pad[0x474 - 8];
    int inset;
    byte gap[0x20];
    int font;
    int arrowFont;
    byte reserve[8];
    int selected;
    byte extra[0x548 - 0x4ac];
    Choice* choices;
    byte padding[0x10];
    int count;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE int Width(int& w, int& h) { GetSize(w, h); return w; }
    FORCEINLINE int Height(int& w, int& h) { GetSize(w, h); return h; }
};
}

// @decomp va=0x1409454e0 symbol=GetSelectionPos_1409454E0 status=cleaned name=GetSelectionPos subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool GetSelectionPos_1409454E0(Panel* self, int& __restrict x, int& y)
{
    // Preserve the selected index and the stride calculation in separate
    // temporaries. The carry-free additions leave both values unchanged.
    unsigned index;
    _addcarry_u32(0, self->selected, 0, &index);
    if (int(index) < 0 || int(index) >= self->count)
        return false;

    wchar_t text[512];
    u64 offset;
    _addcarry_u64(0, static_cast<u64>(int(index)) * (sizeof(Choice) / sizeof(u64)), 0, &offset);
    auto* item = reinterpret_cast<Choice*>(reinterpret_cast<byte*>(self->choices) + offset * sizeof(u64));
    auto* table = Localize_14D40B388->methods;
    auto* localized = table->Find(Localize_14D40B388, Text_14047FB40(item));
    if (!localized)
    {
        item = &self->choices[self->selected];
        table = Localize_14D40B388->methods;
        table->ToUnicode(Localize_14D40B388, Text_14047FB40(item), text, sizeof(text));
    }
    else
    {
        CopyText_1411BC214(text, localized, 512);
        text[511] = 0;
    }

    struct Metrics { int aw, extra, th, ah; } m;
    int tw;
    Surface_14D40B3B0->methods->GetTextSize(Surface_14D40B3B0, self->font, text, tw, m.th);
    {
        int extent;
        x = self->Width(extent, m.extra) - self->inset - tw;
    }
    if (self->arrowFont)
    {
        Surface_14D40B3B0->methods->GetTextSize(Surface_14D40B3B0, self->arrowFont, L"3", m.aw, m.ah);
        x -= m.aw;
    }
    else
    {
        int width = Surface_14D40B3B0->methods->GetCharacterWidth(Surface_14D40B3B0, self->font, L'<');
        x += 2 * (-width);
    }
    x += tw / 2;
    {
        int extent;
        y = self->Height(m.extra, extent) / 2;
    }
    return true;
}
} // namespace src_m12
