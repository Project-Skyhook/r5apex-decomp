// @decomp-ltcg
// @decomp-flags /GA /fp:precise
// @decomp-remove-flags /GT /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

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
    alignas(16) PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 2 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
extern "C" const char* ClassName_14099F390();
static bool g_MessagesRegistered_1696E9BCB;
static bool g_AnimationsRegistered_1696E9C82;
static bool g_VariablesRegistered_1696E9C73;

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void String_140474FD0(KeyValues*, const char*);
struct Variable { byte reserved[0x6c]; int value; };
struct ConVarRef { Variable* var; Variable* data; };

extern "C" Variable missing_1423323C0;
extern "C" int slot_14D4DCF8C;
extern "C" void ConVarInit_140925080(ConVarRef*, const char*);
struct Engine
{
    struct Table
    {
        void* slots[279];
        int (*User)(Engine*);
    }* methods;
};
extern "C" Engine* engine_14D415040;
struct List
{
    void* methods;
    byte gap[0x3a0];
    bool selected;
    int index, key;
    void* editor;
};
struct Settings
{
    struct Table
    {
        void* reserved[6];
        void (*Apply)(Settings*, KeyValues*);
    }* methods;
};
struct Panel
{
    void* methods;
    byte reserved[0x278];
    Settings* settings;
    byte padding[0x160];
    void* rui;
    List* list;
    int state, user;
    void* bindings[256];
    int count;
};
extern "C" byte methods_1414938F8, list_14147C758;
extern "C" void NestedPanel_1409795D0(Panel*, void*, const char*);
extern "C" void ListPanel_1404E8150(List*, Panel*, const char*);
extern "C" void* Editor_1404AA5A0(void*);
extern "C" void* RuiPanel_140938950(void*, Panel*, const char*);
extern "C" void Populate_1409A02C0(Panel*);
extern "C" void LoadSettings_1404CA510(Panel*, KeyValues*);
static bool selected_1696E9BC4;
extern "C" void Selected_140229224();

struct LocalRef
{
    ConVarRef slots[2];
    LocalRef(const char* name) { ConVarInit_140925080(slots, name); }
};

static FORCEINLINE int User()
{
    static LocalRef forceUser_16A2EAD20("in_forceuser");
    auto ref = forceUser_16A2EAD20.slots;
    if (ref->var != &missing_1423323C0)
    {
        int value = ref[slot_14D4DCF8C].data->value;
        return value < 0 ? 0 : value > 1 ? 1 : value;
    }
    return engine_14D415040->methods->User(engine_14D415040) < 0 ? 0 :
           engine_14D415040->methods->User(engine_14D415040);
}
}

// @decomp va=0x14099F3A0 symbol=KeyboardBindings_Init_14099F3A0 status=cleaned name=KeyboardBindingsPanel::KeyboardBindingsPanel subsys=hud_and_rui
extern "C" Panel* KeyboardBindings_Init_14099F3A0(Panel* self, void* parent, const char* name)
{
    NestedPanel_1409795D0(self, parent, name);
    self->methods = &methods_1414938F8;
    if (!g_MessagesRegistered_1696E9BCB)
    {
        g_MessagesRegistered_1696E9BCB = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "KeyboardBindingsPanel");
        entry->className = ClassName_14099F390;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "CNestedPanel");
    }

    if (!g_AnimationsRegistered_1696E9C82)
    {
        g_AnimationsRegistered_1696E9C82 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "KeyboardBindingsPanel");
        entry->className = ClassName_14099F390;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "CNestedPanel");
    }

    if (!g_VariablesRegistered_1696E9C73)
    {
        g_VariablesRegistered_1696E9C73 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "KeyboardBindingsPanel");
        entry->className = ClassName_14099F390;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "CNestedPanel");
    }

    Install(selected_1696E9BC4, "KeyboardBindingsPanel", "ItemSelected", Selected_140229224, "itemID");
    auto row = self->bindings;
    auto tail = reinterpret_cast<uintptr_t>(row + 6);
    for (int i = 0; i < 32; ++i, row += 8, tail += 8 * sizeof(*row))
    {
        *row = nullptr;
        for (int j = 0; j < 7; ++j)
            reinterpret_cast<void**>(tail)[j - 5] = nullptr;
    }
    self->user = 0;
    self->user = User();
    auto list = static_cast<List*>(Memory()->Allocate(0x3c8));
    if (list)
    {
        ListPanel_1404E8150(list, self, "listpanel_keybindlist");
        list->methods = &list_14147C758;
        list->selected = false;
        auto allocator = g_MemAlloc_14D40B538;
        list->index = 0;
        if (!allocator)
            g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        auto storage = allocator->Allocate(0x290);
        list->editor = storage ? Editor_1404AA5A0(storage) : nullptr;
        list->key = 0;
    }
    else
        list = nullptr;
    auto allocator = g_MemAlloc_14D40B538;
    self->list = list;
    if (!allocator)
        g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    auto memory = allocator->Allocate(0x310);
    self->rui = memory ? RuiPanel_140938950(memory, self, "ruipanel_keybindlist") : nullptr;
    Populate_1409A02C0(self);
    self->count = 0;
    auto settings = new KeyValues("KeyBindingsPanelSettings.res");
    if (auto key = FindKey_1404744E0(settings, "wide", true))
        String_140474FD0(key, "f0");
    if (auto key = FindKey_1404744E0(settings, "tall", true))
        String_140474FD0(key, "f0");
    LoadSettings_1404CA510(self, settings);
    self->settings->methods->Apply(self->settings, settings);
    return self;
}
