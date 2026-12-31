#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/memalloc.h"

namespace
{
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

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 1 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Panel
{
    void** methods;
    byte pad[0xfc];
    int scheme;
    byte gap[0x2d5 - 0x108];
    bool active;
    int action;
    unsigned short key;
    void* child;
    void* parent;
    int flags;
    int size[2];
    short state;
    bool enabled;
    int schemeId;
    int index;
    s64 panels[5];
    int entries[7];
    int current, last;
    bool dirty;
    float delay, timer;
    bool delayed;
    int range[3];
    int mode, focus;
    short status;
    bool moving, busy;
    s64 text[4];
    int offset;
    s64 history[2];
    s64 list[4];
    int count;
    bool pending;
};
struct Service { void** methods; };
extern "C" Service* g_Scheme_14D40B3A8;
extern "C" Service* g_VGui_14D40B3C0;
extern "C" Panel* PanelInit_14049E5B0(void*, Panel*, const char*);
extern "C" Panel* CreateFooter_14093DF50(void*, Panel*);
extern "C" void SetText_14047FA30(void*, const char*, int);
struct Surface
{
    struct Methods
    {
        void* reserved[64];
        void (*Popup)(Surface*, void*, bool, bool, bool, bool, bool);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Panel* g_Panel_14D4DCFE8;
extern "C" void Navigate_1403CC3D8();
extern "C" void Moved_140229224();
static bool g_Navigate_1696E9B0E;
static bool g_Moved_1696E98CA;
extern "C" void* g_Methods_1414878B8[];
extern "C" const char* ClassName_140926A80();
static bool g_MessagesRegistered_1696E9B58;
static bool g_AnimationsRegistered_1696E98AD;
static bool g_VariablesRegistered_1696E9B09;
}

// @decomp va=0x14092a3a0 symbol=CBaseModPanel_Init_14092A3A0 status=cleaned name=CBaseModPanel_Init subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* CBaseModPanel_Init_14092A3A0(Panel* self)
{
    PanelInit_14049E5B0(self, nullptr, "CBaseModPanel");
    self->methods = g_Methods_1414878B8;
    union
    {
        Surface* surface;
        Messages* messages;
    } dispatch;
    if (!g_MessagesRegistered_1696E9B58)
    {
        g_MessagesRegistered_1696E9B58 = true;
        dispatch.messages = FindMessages_1404D4190(GetMessages_1404D4770(), "CBaseModPanel");
        dispatch.messages->className = ClassName_140926A80;
        dispatch.messages->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
    }

    if (!g_AnimationsRegistered_1696E98AD)
    {
        g_AnimationsRegistered_1696E98AD = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseModPanel");
        entry->className = ClassName_140926A80;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
    }

    if (!g_VariablesRegistered_1696E9B09)
    {
        g_VariablesRegistered_1696E9B09 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CBaseModPanel");
        entry->className = ClassName_140926A80;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
    }

    Install(g_Navigate_1696E9B0E, "CBaseModPanel", "OnNavigateTo", Navigate_1403CC3D8, "panelName");
    Install(g_Moved_1696E98CA, "CBaseModPanel", "OnMovedPopupToFront", Moved_140229224);
    dispatch.surface = g_Surface_14D40B3B0;
    self->active = false;
    self->enabled = true;
    unsigned __int64 selfValue;
    _addcarry_u64(0, reinterpret_cast<unsigned __int64>(self), 0, &selfValue);
    self = reinterpret_cast<Panel*>(selfValue);
    self->panels[0] = -1;
    self->panels[1] = -1;
    self->panels[2] = -1;
    self->panels[3] = -1;
    self->panels[4] = -1;
    self->current = 0;
    self->last = 0;
    self->dirty = false;
    self->busy = false;
    self->text[0] = 0;
    self->text[1] = 0;
    self->text[2] = 0;
    self->text[3] = 0;
    self->list[0] = 0;
    self->list[1] = 0;
    self->list[2] = 0;
    self->list[3] = 0;
    dispatch.surface->methods->Popup(dispatch.surface, reinterpret_cast<void*(*)(Panel*)>(self->methods[0])(self), false, false, false, true, true);
    auto* scheme = g_Scheme_14D40B3A8;
    self->status = 0;
    self->entries[0] = 0;
    self->entries[1] = 0;
    self->entries[2] = 0;
    self->entries[3] = 0;
    self->entries[4] = 0;
    self->entries[5] = 0;
    self->entries[6] = 0;
    self->mode = 3;
    self->count = 0;
    self->action = 0;
    auto schemeMethods = scheme->methods;
    g_Panel_14D4DCFE8 = self;
    self->schemeId = reinterpret_cast<int(*)(Service*, int, const char*, const char*)>(schemeMethods[14])(scheme, 0, "resource/basemodui_scheme.res", "basemodui_scheme");
    if (self->schemeId != self->scheme)
        self->scheme = self->schemeId;
    auto* allocator = g_pMemAlloc_14D40B538;
    self->current = 0;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    void* storage = allocator->AllocImpl(0xa10);
    auto* footer = storage ? CreateFooter_14093DF50(storage, self) : nullptr;
    if (footer)
    {
        auto* gui = g_VGui_14D40B3C0;
        auto toHandle = gui->methods;
        self->panels[4] = reinterpret_cast<s64(*)(Service*, void*)>(toHandle[18])(gui, reinterpret_cast<void*(*)(Panel*)>(footer->methods[0])(footer));
    }
    else
        self->panels[4] = -1;
    self->key = 0xffff;
    self->moving = false;
    self->focus = 0;
    self->pending = false;
    self->parent = nullptr;
    self->child = nullptr;
    self->state = 0;
    self->size[0] = 0;
    self->size[1] = 0;
    self->range[0] = -1;
    self->range[1] = -1;
    self->delay = -1.0f;
    self->range[2] = -1;
    SetText_14047FA30(self->text, "", 1);
    self->offset = 0;
    self->timer = 0;
    self->delayed = false;
    self->history[0] = 0;
    PointerOps::ThroughCarry(self)->history[1] = 0;
    self->index = 0;
    return self;
}
