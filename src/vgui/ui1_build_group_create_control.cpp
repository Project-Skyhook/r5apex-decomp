// Source Engine vgui: BuildGroup_CreateControl implementation.
#include <cstring>
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* slots0;
        const char* (*SymbolText)(KeySystem*, int);
        void* slots[5];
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

template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}
struct Panel
{
    void** methods;
    byte reserved[0x68];
    char* name;
    byte reserved2[0x80];
    u16 flags;
};
struct BuildGroup
{
    byte reserved[0x90];
    Panel* factory;
    Panel* parent;
};
struct PanelManager
{
    struct Methods
    {
        void* slots0[2];
        void (*SetPosition)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void* InitKeyValueString_140472DC0(void*, const char*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void KeyValues_Destroy_140473210(void*);
extern "C" void AssignText_14047FA30(char**, const char*, size_t);
extern "C" void ApplyControlSettings_1404CA3C0(Panel*, KeyValues*);
}

// @decomp va=0x14048f760 symbol=BuildGroup_CreateControl_14048F760 status=cleaned name=BuildGroup_CreateControl subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* BuildGroup_CreateControl_14048F760(BuildGroup* group, KeyValues* settings)
{
    const char* empty = "";
    const char* control = GetString_140474AE0(settings, "ControlName", empty);
    void* memory = KeyValues::operator new(sizeof(KeyValues));
    KeyValues* message;
    if (memory)
        message = static_cast<KeyValues*>(InitKeyValueString_140472DC0(memory, "ControlFactory", "ControlName", control));
    else
        message = nullptr;
    Invoke<14, void>(group->factory, message);

    auto field = FindKey_1404744E0(message, "PanelPtr", false);
    Panel* panel = field && static_cast<byte>(field->type) == 4 ? static_cast<Panel*>(field->data) : nullptr;
    if (message)
    {
        KeyValues_Destroy_140473210(message);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, message);
    }
    if (!panel)
        return nullptr;

    Invoke<49, void>(panel, group->parent);
    Invoke<82, void>(panel, group);
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->SetPosition(manager, Invoke<0, void*>(panel), 0, 0);

    const char* name = empty;
    if (settings)
    {
        const auto bytes = reinterpret_cast<const byte*>(settings);
        const auto symbol = (reinterpret_cast<const u16*>(&settings->type)[1] << 8) | bytes[3];
        name = g_KeySystem_141F105C0.methods->SymbolText(&g_KeySystem_141F105C0, symbol);
    }
    char** destination = &panel->name;
    size_t length = 0;
    if (name)
        length = strlen(name) + 1;
    AssignText_14047FA30(destination, name, length);
    ApplyControlSettings_1404CA3C0(panel, settings);
    Invoke<54, void>(panel, group->parent);

    const auto panelMethods = panel->methods;
    panel->flags |= 3;
    reinterpret_cast<void (*)(Panel*, bool)>(panelMethods[52])(panel, true);
    return panel;
}



