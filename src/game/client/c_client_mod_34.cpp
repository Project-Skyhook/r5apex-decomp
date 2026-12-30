// @decomp-flags /d2Qvec-
#include "tier0/platform.h"

namespace
{
struct Color32
{
    u8 _color[4];
    Color32() {}
    Color32(u8 r, u8 g, u8 b, u8 a)
    {
        _color[0] = r; _color[1] = g; _color[2] = b; _color[3] = a;
    }
    Color32& operator=(const Color32& o)
    {
        *reinterpret_cast<u32*>(_color) = *reinterpret_cast<const u32*>(o._color);
        return *this;
    }
};

struct Messages;
struct Handler
{
    void (*invoke)();
    int offset, index, delta;
};
struct Message
{
    const char* name;
    int symbol;
    Handler handler;
    int count;
    int type;
    const char* argument;
    int argumentSymbol;
    int padding;
    const char* argument2;
    size_t argumentSymbol2;
    int type2;
};
struct CBaseModFrame;
struct AnimatedProperty
{
    const char* key;
    const char* field;
    const char* type;
    const char* initial;
    bool proportional;
    int* (*accessor)(CBaseModFrame*);
};
struct Animations;
extern "C" void RegisterMessage_1402227B0(Messages*, const Message&);
extern "C" void AddProperty_1404A8040(Animations*, AnimatedProperty*);
extern "C" void Navigate_1403CC3D8();
static bool NavigateRegistered_1696E9BC1;
static bool HeaderYRegistered_1696E9888;
static bool HeaderTallRegistered_1696E9B7A;
static bool TitleXOffsetRegistered_1696E9B76;
struct CBaseModFrame
{
    struct Methods { void* slot; }* methods;
    byte base[0x104 - 8];
    int scheme;
    byte flags;
    byte fill[0x378 - 0x109];
    void* icon;
    byte padding[0x3b8 - 0x380];
    void* client;
    void* title;
    bool enabled, modal, popup;
    byte state[3];
    char path[64];
    void* owner;
    int index;
    int mode;
    bool closed;
    s64 last;
    bool pending;
    void* list[3];
    int count;
    void* resource;
    u16 state2;
    byte gap[0x660 - 0x462];
    void* data[2];
    Color32 colors[2];
    void* links[5];
    s64 handles[5];
    bool visible;
    int size;
    bool active;
    byte pad6d1[3];
    int headerY;
    byte pad6d8[4];
    int headerTall;
    byte pad6e0[4];
    int titleXOffset;
    void* controls[4];
    u16 counts[2];
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
struct Engine
{
    struct Methods
    {
        void* slots[26];
        int (*Scheme)(Engine*);
    }* methods;
};
static_assert(offsetof(CBaseModFrame, owner)==0x410 && offsetof(CBaseModFrame, colors)==0x670 && offsetof(CBaseModFrame, controls)==0x6e8, "frame layout");
extern "C" Engine* Engine_14D4DCFE8;
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Frame_Init_1404A3B70(CBaseModFrame*, void*, const char*, bool, bool);
extern "C" void Frame_SetTitle_1404A5E40(CBaseModFrame*, const char*, bool);
extern "C" void* Label_Init_1404AAA00(void*, CBaseModFrame*, const char*, const char*);
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" CBaseModFrame::Methods Methods_141485C48;

using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" const char* FrameName_140926B90();
static bool g_MessagesRegistered_1696E9B00;
static bool g_AnimationsRegistered_1696E9BA0;
static bool g_VariablesRegistered_1696E97E8;
}

// @decomp va=0x140926ba0 symbol=Owner_140926BA0 status=cleaned name=CBaseModFrame::GetOwner subsys=client_entities
extern "C" DECOMP_NOINLINE void* Owner_140926BA0(CBaseModFrame* self)
{
    return self->owner;
}

// @decomp va=0x140926bb0 symbol=HeaderY_140926BB0 status=cleaned name=CBaseModFrame::GetHeaderY subsys=client_entities
extern "C" DECOMP_NOINLINE int* HeaderY_140926BB0(CBaseModFrame* self)
{
    return &self->headerY;
}

// @decomp va=0x140926bc0 symbol=HeaderTall_140926BC0 status=cleaned name=CBaseModFrame::GetHeaderTall subsys=client_entities
extern "C" DECOMP_NOINLINE int* HeaderTall_140926BC0(CBaseModFrame* self)
{
    return &self->headerTall;
}

// @decomp va=0x140926bd0 symbol=TitleXOffset_140926BD0 status=cleaned name=CBaseModFrame::GetTitleXOffset subsys=client_entities
extern "C" DECOMP_NOINLINE int* TitleXOffset_140926BD0(CBaseModFrame* self)
{
    return &self->titleXOffset;
}

// Only the first five arguments carry data. The two unused trailing slots are
// inferred from the frame layout and preserve the stack offsets for local colors.
// @decomp va=0x140927140 symbol=ConstructCBaseModFrame_140927140 status=cleaned name=CBaseModFrame_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE CBaseModFrame* ConstructCBaseModFrame_140927140(CBaseModFrame* self, void* parent, const char* name, bool modal, bool popup, bool = false, bool = false)
{
    Frame_Init_1404A3B70(self, parent, name, true, false);
    self->methods = &Methods_141485C48;

    if (!g_MessagesRegistered_1696E9B00)
    {
        g_MessagesRegistered_1696E9B00 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CBaseModFrame");
        entry->className = FrameName_140926B90;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Frame");
    }

    if (!g_AnimationsRegistered_1696E9BA0)
    {
        g_AnimationsRegistered_1696E9BA0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseModFrame");
        entry->className = FrameName_140926B90;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Frame");
    }

    if (!g_VariablesRegistered_1696E97E8)
    {
        g_VariablesRegistered_1696E97E8 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CBaseModFrame");
        entry->className = FrameName_140926B90;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Frame");
    }

    if (!NavigateRegistered_1696E9BC1)
    {
        NavigateRegistered_1696E9BC1 = true;
        Handler handler = { Navigate_1403CC3D8, 0, 0, 0 };
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "CBaseModFrame");
        alignas(16) Message msg;
        msg.name = "OnNavigateTo";
        msg.handler = handler;
        msg.count = 1;
        msg.type = 1;
        msg.argument = "panelName";
        msg.argumentSymbol = 0;
        msg.argument2 = nullptr;
        msg.argumentSymbol2 = 0;
        msg.type2 = 0;
        RegisterMessage_1402227B0(map, msg);
    }

    self->modal = modal;
    self->popup = popup;
    self->client = nullptr;
    self->enabled = false;
    self->index = 0;
    self->mode = 2;
    self->closed = false;
    self->last = -1;
    self->list[0] = nullptr;
    self->list[1] = nullptr;
    self->list[2] = nullptr;
    self->count = 0;
    *reinterpret_cast<u32*>(&self->colors[0]) = 0;
    *reinterpret_cast<u32*>(&self->colors[1]) = 0;

    if (!HeaderYRegistered_1696E9888)
    {
        HeaderYRegistered_1696E9888 = true;
        auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseModFrame");
        AnimatedProperty property;
        property.key = "header_y";
        property.field = "m_iHeaderY";
        property.type = "proportional_int";
        property.initial = "19";
        property.proportional = false;
        property.accessor = HeaderY_140926BB0;
        AddProperty_1404A8040(map, &property);
    }

    if (!HeaderTallRegistered_1696E9B7A)
    {
        HeaderTallRegistered_1696E9B7A = true;
        auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseModFrame");
        AnimatedProperty property;
        property.key = "header_tall";
        property.field = "m_iHeaderTall";
        property.type = "proportional_int";
        property.initial = "41";
        property.proportional = false;
        property.accessor = HeaderTall_140926BC0;
        AddProperty_1404A8040(map, &property);
    }

    if (!TitleXOffsetRegistered_1696E9B76)
    {
        TitleXOffsetRegistered_1696E9B76 = true;
        auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseModFrame");
        AnimatedProperty property;
        property.key = "header_title_x";
        property.field = "m_iTitleXOffset";
        property.type = "proportional_int";
        property.initial = "180";
        property.proportional = false;
        property.accessor = TitleXOffset_140926BD0;
        AddProperty_1404A8040(map, &property);
    }

    self->controls[0] = nullptr;
    self->controls[1] = nullptr;
    self->controls[2] = nullptr;
    self->controls[3] = nullptr;
    self->counts[0] = 0;
    self->counts[1] = 0;
    self->flags |= 8;
    self->state[0] = 0;
    self->state[1] = 0;
    self->state[2] = 0;
    Frame_SetTitle_1404A5E40(self, "", false);

    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    void* memory = Memory_14D40B538->Alloc(0x318);
    self->title = memory ? Label_Init_1404AAA00(memory, self, "LblTitle", "") : nullptr;
    Format_14047CBE0(self->path, sizeof(self->path), "Resource/UI/BaseModUI/%s.res", name);
    Engine* engine = Engine_14D4DCFE8;
    self->owner = nullptr;
    self->last = -1;
    self->pending = false;
    int scheme = engine->methods->Scheme(engine);
    if (scheme != self->scheme)
        self->scheme = scheme;
    self->icon = nullptr;
    self->resource = nullptr;
    self->size = 0;
    self->links[1] = nullptr;
    self->links[2] = nullptr;
    self->data[1] = nullptr;
    self->data[0] = nullptr;
    self->links[3] = nullptr;
    self->colors[0] = Color32(0, 0, 0, 255);
    self->colors[1] = Color32(0, 0, 0, 255);
    self->state2 = 0;
    self->links[0] = nullptr;
    self->links[4] = nullptr;
    for (int i = 0; i < 5; ++i)
        self->handles[i] = -1;
    self->visible = false;
    self->active = false;
    return self;
}
