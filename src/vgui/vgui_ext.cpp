// Consolidated Source Engine decompilation unit.
#include <string.h>
#include "tier0/platform.h"
#include "tier1/utl_buffer_purge.h"
#include <cstring>
#include <new>

// --- Merged from ui1_analog_bar_settings.cpp ---
namespace src_u0 {
// Source Engine vgui: vgui::AnalogBar::ApplySettings implementation.

namespace
{
struct AnalogBar
{
    byte reserved[0x284];
    float analogValue;
    byte reserved2[0x10];
    char* variable;
};
struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
    }* methods;
};
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" float GetFloat_140474A20(void*, const char*, float);
extern "C" void ApplyPanelSettings_1404CA510(AnalogBar*, void*);
}

// @decomp va=0x1404837e0 symbol=AnalogBar_ApplySettings_1404837E0 status=cleaned name=vgui::AnalogBar::ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void AnalogBar_ApplySettings_1404837E0(AnalogBar* bar, void* settings)
{
    bar->analogValue = GetFloat_140474A20(settings, "analogValue", 0.0f);
    const char* variable = GetString_140474AE0(settings, "variable", "");
    if (variable && *variable)
    {
        size_t length = strlen(variable);
        auto allocator = g_MemAlloc_14D40B538;
        if (!allocator)
        {
            allocator = GetMemAlloc_140462930();
            g_MemAlloc_14D40B538 = allocator;
        }
        auto name = static_cast<char*>(allocator->methods->Allocate(allocator, length + 1));
        bar->variable = name;
        char c;
        do
        {
            c = *variable++;
            *name++ = c;
        } while (c);
    }
    ApplyPanelSettings_1404CA510(bar, settings);
}
} // namespace src_u0

// --- Merged from ui1_animating_image_panel_destroy.cpp ---
namespace src_u1 {
// Source Engine vgui: vgui::AnimatingImagePanel::DeleteAnimatingImagePanel implementation.

namespace
{
struct ImageVector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct AnimatingImagePanel
{
    byte panel[0x288];
    ImageVector images;
    void* image;
    byte flags[3];
};
static_assert(sizeof(AnimatingImagePanel) == 0x2b8, "AnimatingImagePanel size");

extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x140483f90 symbol=DeleteAnimatingImagePanel_140483F90 status=cleaned name=vgui::AnimatingImagePanel::DeleteAnimatingImagePanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE AnimatingImagePanel* DeleteAnimatingImagePanel_140483F90(AnimatingImagePanel* panel, unsigned flags)
{
    panel->images.Clear();
    DestroyPanel_1404C3050(panel);
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}
} // namespace src_u1

// --- Merged from ui1_animating_image_panel_large.cpp ---
namespace src_u2 {
// Source Engine vgui: AnimatingImagePanel_Init implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

#pragma pack(push, 4)
struct AnimationState
{
    int frame, nextFrame, frameTime;
    void** images;
    size_t capacity, growSize;
    int count;
    int reserved;
    void* image;
    bool stopped, scale, loop;
};
#pragma pack(pop)

struct VGui
{
    struct Methods
    {
        void* slots[21];
        void (*AddTickSignal)(VGui*, void*, int);
    }* methods;
};
static VGui* g_VGui_14D40B3C0;
extern "C" Panel::Methods g_AnimatingImagePanelMethods_14136CEE8;
extern "C" void* CreateAnimatingImagePanel_140483DC0();
static bool g_MessagesRegistered_1696CC618;
static bool g_AnimationsRegistered_1696CC61A;
static bool g_VariablesRegistered_1696CC619;
}

// @decomp va=0x140483e20 symbol=AnimatingImagePanel_Init_140483E20 status=cleaned name=AnimatingImagePanel_Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* AnimatingImagePanel_Init_140483E20(Panel* self)
{
    Panel_Init_1404C1920(self, nullptr, nullptr);
    self->methods = &g_AnimatingImagePanelMethods_14136CEE8;

    if (!g_MessagesRegistered_1696CC618)
    {
        g_MessagesRegistered_1696CC618 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "AnimatingImagePanel");
        entry->factory = CreateAnimatingImagePanel_140483DC0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC61A)
    {
        g_AnimationsRegistered_1696CC61A = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "AnimatingImagePanel");
        entry->factory = CreateAnimatingImagePanel_140483DC0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC619)
    {
        g_VariablesRegistered_1696CC619 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "AnimatingImagePanel");
        entry->factory = CreateAnimatingImagePanel_140483DC0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    auto& state = *reinterpret_cast<AnimationState*>(reinterpret_cast<byte*>(self) + 0x27c);
    state.images = nullptr;
    state.capacity = 0;
    state.growSize = 0;
    state.count = 0;
    auto handle = *reinterpret_cast<void**>(reinterpret_cast<byte*>(self) + 0x68);
    state.frame = 0;
    state.nextFrame = 0;
    state.frameTime = 100;
    state.image = nullptr;
    state.scale = false;
    state.loop = false;
    state.stopped = false;
    auto vgui = g_VGui_14D40B3C0;
    vgui->methods->AddTickSignal(vgui, handle, 0);
    return self;
}
} // namespace src_u2

// --- Merged from ui1_build_group_create_control.cpp ---
namespace src_u3 {
// Source Engine vgui: BuildGroup_CreateControl implementation.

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
} // namespace src_u3

// --- Merged from ui1_build_group_events.cpp ---
namespace src_u4 {
// Source Engine vgui: vgui::BuildGroup::SetCapturing, vgui::BuildGroup::OnMouseReleased, and vgui::BuildGroup::OnKeyTyped helpers.

namespace
{
struct Panel
{
    struct Methods
    {
        void* slot;
        void* slots0[14];
        void (*RequestFocus)(Panel*, int);
        void* slots1[30];
        Panel* (*GetParent)(Panel*);
        void* slots2[54];
        void (*OnCommand)(Panel*, const char*);
        void* slots3[142];
        void* (*GetBuildGroup)(Panel*);
    }* methods;
};
struct BuildGroup
{
    struct Methods
    {
        void* slots0[13];
        bool (*MouseReleased)(BuildGroup*, int, Panel*);
        void* slots1[10];
        bool (*KeyTyped)(BuildGroup*, u16, Panel*);
    }* methods;
    byte reserved[4];
    bool capturing;
    byte reserved2[0x1f];
    bool mouseDown;
    byte reserved3[0x23];
    void* dragPanel;
    byte reserved4[0x30];
    s64 dialogHandle;
    byte reserved5[8];
    Panel* focusPanel;
};
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*ResolveHandle)(VGui*, s64);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[78];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
struct Input
{
    struct Methods
    {
        void* slots[2];
        void (*SetMouseCapture)(Input*, void*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" Input* g_Input_14D40B3B8;
extern "C" char g_Module_167F4FAF0[];
extern "C" char g_PanelType_1428825B0[];
extern "C" char g_EditablePanelType_1428825D8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);

static FORCEINLINE Panel* ResolveDialog(s64 handle)
{
    if (handle != -1)
    {
        auto resolved = g_VGui_14D40B3C0->methods->ResolveHandle(g_VGui_14D40B3C0, handle);
        if (resolved)
            return g_PanelManager_14D40B358->methods->Resolve(g_PanelManager_14D40B358, resolved, g_Module_167F4FAF0);
    }
    return nullptr;
}

static FORCEINLINE BuildGroup* GetParentBuildGroup(Panel* panel)
{
    if (panel->methods->GetParent(panel))
    {
        auto parent = panel->methods->GetParent(panel);
        auto editable = DynamicCast_14119FA5C(parent, 0, g_PanelType_1428825B0, g_EditablePanelType_1428825D8, 0);
        if (editable)
            return static_cast<BuildGroup*>(editable->methods->GetBuildGroup(editable));
    }
    return nullptr;
}
}

// @decomp va=0x14048be00 symbol=BuildGroup_SetCapturing_14048BE00 status=cleaned name=vgui::BuildGroup::SetCapturing subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_SetCapturing_14048BE00(BuildGroup* group, bool state)
{
    if (group->capturing != state)
    {
        group->capturing = state;
        group->dragPanel = nullptr;
        if (!state)
        {
            if (ResolveDialog(group->dialogHandle))
            {
                auto dialog = ResolveDialog(group->dialogHandle);
                dialog->methods->OnCommand(dialog, "Close");
            }
            group->focusPanel->methods->RequestFocus(group->focusPanel, 0);
        }
    }
}

// @decomp va=0x14048d930 symbol=BuildGroup_OnMouseReleased_14048D930 status=cleaned name=vgui::BuildGroup::OnMouseReleased subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool BuildGroup_OnMouseReleased_14048D930(BuildGroup* group, int button, Panel* panel)
{
    if (ResolveDialog(group->dialogHandle))
    {
        auto input = g_Input_14D40B3B8;
        group->mouseDown = false;
        input->methods->SetMouseCapture(input, nullptr);
        return true;
    }

    auto target = GetParentBuildGroup(panel);
    if (target && target != group)
        target->methods->MouseReleased(target, button, panel);
    return false;
}

// @decomp va=0x14048da40 symbol=BuildGroup_OnKeyTyped_14048DA40 status=cleaned name=vgui::BuildGroup::OnKeyTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool BuildGroup_OnKeyTyped_14048DA40(BuildGroup* group, u16 key, Panel* panel)
{
    if (ResolveDialog(group->dialogHandle))
        return true;

    auto target = GetParentBuildGroup(panel);
    if (target && target != group)
        target->methods->KeyTyped(target, key, panel);
    return false;
}
} // namespace src_u4

// --- Merged from ui1_build_group_property_edit.cpp ---
namespace src_u5 {
// Source Engine vgui: BuildGroup_ApplyPropertyEdit and BuildGroup_ApplyPropertyEditAndSelect helpers.

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* slots[7];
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

struct Panel
{
    struct Methods
    {
        void* slots[59];
        void (*ApplySettings)(Panel*, KeyValues*);
    }* methods;
};
struct PropertyEdit
{
    byte reserved[8];
    u16 key;
    u16 value;
    byte reserved2[4];
    s64 panelHandle;
};
struct SymbolRecord
{
    byte reserved[8];
    u16 chunk;
    u16 offset;
};
struct SymbolChunk
{
    byte header[0x12];
};

extern "C" SymbolRecord* g_SymbolRecords_141F0A408;
extern "C" SymbolChunk** g_SymbolChunks_141F0A440;
extern "C" Panel* FindEditPanel_140488240(void*, PropertyEdit*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void KeyValues_SetString_140474FD0(KeyValues*, const char*);
extern "C" void KeyValues_Destroy_140473210(void*);

static FORCEINLINE const char* Resolve(const SymbolRecord* symbols, SymbolChunk* const* chunks, u16 index)
{
    if (index == 0xffff)
        return "";
    const auto& record = symbols[index];
    return reinterpret_cast<const char*>(chunks[record.chunk]) + (sizeof(SymbolChunk) + record.offset);
}
template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}
struct VGui;
struct PanelManager;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];

static FORCEINLINE Panel* ResolveTarget(s64 handle)
{
    if (handle != -1)
    {
        auto ptr = Invoke<19, void*>(g_VGui_14D40B3C0, handle);
        if (ptr)
            return Invoke<78, Panel*>(g_PanelManager_14D40B358, ptr, g_Module_167F4FAF0);
    }
    return nullptr;
}

static FORCEINLINE void ApplyPropertyEdit(void* group, PropertyEdit* edit)
{
    auto panel = FindEditPanel_140488240(group, edit);
    if (!panel)
        return;
    void* memory = KeyValues::operator new(sizeof(KeyValues));
    KeyValues* data;
    if (memory)
    {
        const char* key = Resolve(g_SymbolRecords_141F0A408, g_SymbolChunks_141F0A440, edit->key);
        data = ::new (memory) KeyValues(key);
    }
    else
        data = nullptr;

    auto chunks = g_SymbolChunks_141F0A440;
    auto symbols = g_SymbolRecords_141F0A408;
    const char* value = Resolve(symbols, chunks, edit->value);
    const char* key = Resolve(symbols, chunks, edit->key);
    auto field = FindKey_1404744E0(data, key, true);
    if (field)
        KeyValues_SetString_140474FD0(field, value);
    panel->methods->ApplySettings(panel, data);
    if (data)
    {
        KeyValues_Destroy_140473210(data);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, data);
    }
}

}

// @decomp va=0x1404885f0 symbol=BuildGroup_ApplyPropertyEdit_1404885F0 status=cleaned name=BuildGroup_ApplyPropertyEdit subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_ApplyPropertyEdit_1404885F0(void* group, PropertyEdit* edit)
{
    ApplyPropertyEdit(group, edit);
}

// @decomp va=0x1404883c0 symbol=BuildGroup_ApplyPropertyEditAndSelect_1404883C0 status=cleaned name=BuildGroup_ApplyPropertyEditAndSelect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_ApplyPropertyEditAndSelect_1404883C0(void* group, PropertyEdit* edit)
{
    if (!ResolveTarget(edit->panelHandle))
        Invoke<46, void>(group);
    ApplyPropertyEdit(group, edit);
}
} // namespace src_u5

// --- Merged from ui1_build_group_reload_controls.cpp ---
namespace src_u6 {
// Source Engine vgui: BuildGroup_ReloadControlSettings implementation.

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

template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}
struct Panel
{
    struct Methods { void* (*Handle)(Panel*); }* methods;
};
struct BuildGroup
{
    void** methods;
    byte reserved[0x48];
    Panel* activePanel;
    byte reserved2[0x28];
    const char* pathId;
    s64 dialogHandle;
    byte reserved3[8];
    Panel* focusPanel;
    byte reserved4[0x18];
    int editState;
};
struct VGui
{
    struct Methods
    {
        void* slots0[19];
        void* (*ResolveHandle)(VGui*, s64);
        void* slots1[3];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
struct PanelManager;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" char g_PanelType_1428825B0[];
extern "C" char g_EditablePanelType_1428825D8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE Panel* ResolveDialog(s64 handle)
{
    if (handle != -1)
    {
        auto vgui = g_VGui_14D40B3C0;
        auto ptr = vgui->methods->ResolveHandle(vgui, handle);
        if (ptr)
            return Invoke<78, Panel*>(g_PanelManager_14D40B358, ptr, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x14048efd0 symbol=BuildGroup_ReloadControlSettings_14048EFD0 status=cleaned name=BuildGroup_ReloadControlSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_ReloadControlSettings_14048EFD0(BuildGroup* group, const char* resource)
{
    group->editState = 0;
    auto panel = group->focusPanel;
    group->activePanel = panel;
    auto editable = DynamicCast_14119FA5C(panel, 0, g_PanelType_1428825B0, g_EditablePanelType_1428825D8, 0);
    const char* pathId = group->pathId;
    if (editable)
        Invoke<239, void>(editable, resource, pathId, static_cast<KeyValues*>(nullptr), static_cast<KeyValues*>(nullptr));
    else
        Invoke<4, void>(group, resource, pathId, static_cast<KeyValues*>(nullptr), static_cast<KeyValues*>(nullptr));
    auto message = new KeyValues("SetActiveControl");
    auto selected = Invoke<3, Panel*>(group);
    auto field = FindKey_1404744E0(message, "PanelPtr", true);
    if (field)
    {
        field->data = selected;
        reinterpret_cast<byte*>(&field->type)[0] = 4;
    }
    auto dialog = ResolveDialog(group->dialogHandle);
    auto vgui = g_VGui_14D40B3C0;
    auto methods = vgui->methods;
    methods->PostMessage(vgui, dialog->methods->Handle(dialog), message, nullptr, 0.0f);
}
} // namespace src_u6

// --- Merged from ui1_build_group_toggle_overlay.cpp ---
namespace src_u7 {
// Source Engine vgui: vgui::BuildGroup::ToggleRulers implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[5];
        void (*Repaint)(Panel*);
    }* methods;
};

struct Label
{
    byte data[0x318];
};

struct BuildGroup
{
    struct Methods
    {
        void* slots[16];
        void (*SetRulersVisible)(BuildGroup*, bool);
    }* methods;
    byte reserved[0x88];
    Panel* parent;
    byte reserved2[0x68];
    Label* rulers[4];
    bool showRulers;
};

struct MemAlloc
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(MemAlloc*, size_t);
    }* methods;
};
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
extern "C" u8* Construct_1404AAA00(u8*, void*, const char*, const char*);

static FORCEINLINE Label* CreateRuler(BuildGroup* group)
{
    auto allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    auto storage = static_cast<u8*>(allocator->methods->Allocate(allocator, sizeof(Label)));
    if (storage)
        return reinterpret_cast<Label*>(Construct_1404AAA00(storage, group->parent, nullptr, ""));
    return nullptr;
}
}

// @decomp va=0x14048bf00 symbol=BuildGroup_ToggleRulers_14048BF00 status=cleaned name=vgui::BuildGroup::ToggleRulers subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_ToggleRulers_14048BF00(BuildGroup* group)
{
    group->showRulers = !group->showRulers;
    if (!group->rulers[0])
    {
        group->rulers[0] = CreateRuler(group);
        group->rulers[1] = CreateRuler(group);
        group->rulers[2] = CreateRuler(group);
        group->rulers[3] = CreateRuler(group);
    }
    group->methods->SetRulersVisible(group, group->showRulers);
    auto parent = group->parent;
    parent->methods->Repaint(parent);
}
} // namespace src_u7

// --- Merged from ui1_button_default_state.cpp ---
namespace src_u8 {
// Source Engine vgui: Button_SetCurrentDefault and Button_SetDefault helpers.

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

struct Button
{
    struct Methods
    {
        void* (*Handle)(Button*);
        void* slots0[4];
        void (*Repaint)(Button*);
        void* slots1[41];
        void* (*Parent)(Button*);
        void* slots2[24];
        void (*InvalidateLayout)(Button*, bool, bool);
    }* methods;
    byte reserved[0x60];
    void* buttonTarget;
    byte reserved2[0x2b0];
    u16 flags;
};

struct VGui
{
    struct Methods
    {
        void* slots0[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* slots1[4];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE void SetDefault(Button* button, int state, const char* messageName)
{
    const u16 mask = 0x40;
    const bool enabled = state != 0;
    const auto flags = button->flags;
    const byte lowFlags = static_cast<byte>(flags);
    const bool alreadyEnabled = ((lowFlags >> 6) & 1) != 0;
    if (alreadyEnabled != enabled)
    {
        button->flags = enabled ? flags | mask : flags & ~mask;
        if (enabled && button->methods->Parent(button))
        {
            auto message = new KeyValues(messageName);
            auto vgui = g_VGui_14D40B3C0;
            const int handle = static_cast<int>(vgui->methods->MakeHandle(vgui, button->buttonTarget));
            if (auto value = FindKey_1404744E0(message, "button", true))
            {
                *reinterpret_cast<int*>(&value->data) = handle;
                reinterpret_cast<byte*>(&value->type)[0] = 2;
            }
            vgui = g_VGui_14D40B3C0;
            auto methods = vgui->methods;
            auto sender = button->methods->Handle(button);
            methods->PostMessage(vgui, button->methods->Parent(button), message, sender, 0.0f);
        }
        button->methods->InvalidateLayout(button, false, false);
        button->methods->Repaint(button);
    }
}
}

// @decomp va=0x140498ab0 symbol=Button_SetCurrentDefault_140498AB0 status=cleaned name=Button_SetCurrentDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_SetCurrentDefault_140498AB0(Button* button, int state)
{
    SetDefault(button, state, "CurrentDefaultButtonSet");
}

// @decomp va=0x140498c70 symbol=Button_SetDefault_140498C70 status=cleaned name=Button_SetDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_SetDefault_140498C70(Button* button, int state)
{
    SetDefault(button, state, "DefaultButtonSet");
}
} // namespace src_u8

// --- Merged from ui1_button_factory.cpp ---
namespace src_u9 {
// Source Engine vgui: CreateButton implementation.

namespace
{
struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
    }* methods;
};
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
extern "C" void* Button_Init_140496FF0(void*, void*, const char*, const char*, void*, const char*);
}

// @decomp va=0x140496f90 symbol=CreateButton_140496F90 status=cleaned name=CreateButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CreateButton_140496F90()
{
    auto allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    auto storage = allocator->methods->Allocate(allocator, 0x468);
    return storage ? Button_Init_140496FF0(storage, nullptr, nullptr, "Button", nullptr, nullptr) : nullptr;
}
} // namespace src_u9

// --- Merged from ui1_column_dragger_move.cpp ---
namespace src_u10 {
// Source Engine vgui: Dragger::OnCursorMoved implementation.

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

struct Dragger
{
    struct Methods
    {
        void* (*Handle)(Dragger*);
        void* slots[46];
        void* (*Parent)(Dragger*);
    }* methods;
    byte reserved[0x270];
    int column;
    bool dragging;
    byte reserved2[3];
    int lastX;
};

struct Input
{
    struct Methods
    {
        void* slots[8];
        void (*GetCursorPosition)(Input*, int&, int&);
    }* methods;
};

struct VGui
{
    struct Methods
    {
        void* slots[23];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};

extern "C" Input* g_Input_14D40B3B8;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE void SetInteger(KeyValues* message, const char* name, int number)
{
    auto value = FindKey_1404744E0(message, name, true);
    if (value)
    {
        *reinterpret_cast<int*>(&value->data) = number;
        reinterpret_cast<byte*>(&value->type)[0] = 2;
    }
}
}

// @decomp va=0x1404ae840 symbol=Dragger_OnCursorMoved_1404AE840 status=cleaned name=Dragger::OnCursorMoved subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Dragger_OnCursorMoved_1404AE840(Dragger* dragger, int x, int y)
{
    if (!dragger->dragging)
        return;
    auto input = g_Input_14D40B3B8;
    input->methods->GetCursorPosition(input, x, y);
    auto message = new KeyValues("ColumnResized");
    SetInteger(message, "column", dragger->column);
    SetInteger(message, "delta", x - dragger->lastX);
    dragger->lastX = x;
    if (dragger->methods->Parent(dragger))
    {
        auto vgui = g_VGui_14D40B3C0;
        auto methods = vgui->methods;
        const auto sender = dragger->methods->Handle(dragger);
        methods->PostMessage(vgui, dragger->methods->Parent(dragger), message, sender, 0.0f);
    }
}
} // namespace src_u10

// --- Merged from ui1_continuous_analog_bar_large.cpp ---
namespace src_u11 {
// Source Engine vgui: ContinuousAnalogBar_Create implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void AnalogBar_Init_140482F60(Panel*);
extern "C" Panel::Methods g_ContinuousAnalogBarMethods_14136C6F0;
extern "C" void* CreateContinuousAnalogBar_140482F00();
static bool g_MessagesRegistered_1696CC604;
static bool g_AnimationsRegistered_1696CC60B;
static bool g_VariablesRegistered_1696CC606;
}

// @decomp va=0x1404839c0 symbol=ContinuousAnalogBar_Create_1404839C0 status=cleaned name=ContinuousAnalogBar_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* ContinuousAnalogBar_Create_1404839C0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2b0));
    if (self)
    {
        AnalogBar_Init_140482F60(self);
        self->methods = &g_ContinuousAnalogBarMethods_14136C6F0;

        if (!g_MessagesRegistered_1696CC604)
        {
            g_MessagesRegistered_1696CC604 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ContinuousAnalogBar");
            entry->factory = CreateContinuousAnalogBar_140482F00;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "AnalogBar");
        }

        if (!g_AnimationsRegistered_1696CC60B)
        {
            g_AnimationsRegistered_1696CC60B = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ContinuousAnalogBar");
            entry->factory = CreateContinuousAnalogBar_140482F00;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "AnalogBar");
        }

        if (!g_VariablesRegistered_1696CC606)
        {
            g_VariablesRegistered_1696CC606 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ContinuousAnalogBar");
            entry->factory = CreateContinuousAnalogBar_140482F00;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "AnalogBar");
        }

        return self;
    }
    return nullptr;
}
} // namespace src_u11

// --- Merged from ui1_divider_large.cpp ---
namespace src_u12 {
// Source Engine vgui: Divider_Init implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" Panel::Methods g_DividerMethods_1413750B8;
extern "C" void* CreateDivider_14049E340();
static bool g_MessagesRegistered_1696CC744;
static bool g_AnimationsRegistered_1696CC750;
static bool g_VariablesRegistered_1696CC734;
}

// @decomp va=0x14049e3a0 symbol=Divider_Init_14049E3A0 status=cleaned name=Divider_Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Divider_Init_14049E3A0(Panel* self, Panel* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_DividerMethods_1413750B8;

    if (!g_MessagesRegistered_1696CC744)
    {
        g_MessagesRegistered_1696CC744 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Divider");
        entry->factory = CreateDivider_14049E340;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC750)
    {
        g_AnimationsRegistered_1696CC750 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Divider");
        entry->factory = CreateDivider_14049E340;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC734)
    {
        g_VariablesRegistered_1696CC734 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Divider");
        entry->factory = CreateDivider_14049E340;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    auto manager = g_PanelManager_14D40B358;
    manager->methods->SetSize(manager, self->methods->Handle(self), 128, 2);
    return self;
}
} // namespace src_u12

// --- Merged from ui1_focus_navigation.cpp ---
namespace src_u13 {
// Source Engine vgui: vgui::FocusNavGroup::FindHotkey implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[21];
        int (*GetTabPosition)(Panel*);
        void* unused[16];
        bool (*IsVisible)(Panel*);
        void* slots1[23];
        bool (*IsEnabled)(Panel*);
        void* slots2[24];
        Panel* (*FindHotkey)(Panel*, u16);
        void* slots3[116];
        Panel* (*GetFocusTarget)(Panel*);
    }* methods;
};
struct FocusNavGroup
{
    byte reserved[0x20];
    Panel* panel;
};
struct PanelManager
{
    struct Methods
    {
        void* slots0[33];
        int (*GetChildCount)(PanelManager*, void*);
        void* (*GetChild)(PanelManager*, void*, int);
        void* slots1[43];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" Panel* GetNavDown_1404D3A90(Panel*);
extern "C" Panel* GetNavUp_1404D3930(Panel*);
extern "C" Panel* GetNavRight_1404D3E40(Panel*, int);
extern "C" Panel* GetNavLeft_1404D3BF0(Panel*, int);
extern "C" char g_Module_167F4FAF0[];
}

// @decomp va=0x1404a1c70 symbol=FocusNavGroup_FindHotkey_1404A1C70 status=cleaned name=vgui::FocusNavGroup::FindHotkey subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* FocusNavGroup_FindHotkey_1404A1C70(FocusNavGroup* group, u16 key)
{
    for (int index = 0; ; ++index)
    {
        auto manager = g_PanelManager_14D40B358;
        auto panel = group->panel;
        int count;
        if (manager)
        {
            count = manager->methods->GetChildCount(manager, panel->methods->Handle(panel));
            manager = g_PanelManager_14D40B358;
        }
        else
            count = 0;
        if (index >= count)
            return nullptr;
        panel = group->panel;
        auto methods = manager->methods;
        auto handle = methods->GetChild(manager, panel->methods->Handle(panel), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        if (child)
        {
            auto target = child->methods->FindHotkey(child, key);
            if (target && target->methods->IsVisible(target) && target->methods->IsEnabled(target))
                return target;
        }
    }
}

// @decomp va=0x1404a1d70 symbol=FocusNavGroup_FindFirstTarget status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* FocusNavGroup_FindFirstTarget(FocusNavGroup* group)
{
    for (int index = 0; ; ++index)
    {
        auto manager = g_PanelManager_14D40B358;
        auto panel = group->panel;
        int count;
        if (manager)
        {
            count = manager->methods->GetChildCount(manager, panel->methods->Handle(panel));
            manager = g_PanelManager_14D40B358;
        }
        else
            count = 0;
        if (index >= count)
            return nullptr;
        panel = group->panel;
        auto methods = manager->methods;
        auto handle = methods->GetChild(manager, panel->methods->Handle(panel), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        if (!child || child->methods->GetTabPosition(child) != 1)
            continue;
        if (!child->methods->IsVisible(child) || !child->methods->IsEnabled(child))
        {
            Panel* next = GetNavDown_1404D3A90(child);
            if (!next)
                next = GetNavUp_1404D3930(child);
            if (!next)
                next = GetNavRight_1404D3E40(child, 0);
            if (!next)
                next = GetNavLeft_1404D3BF0(child, 0);
            if (!next)
                continue;
            child = next;
        }
        auto target = child->methods->GetFocusTarget(child);
        return target ? target : child;
    }
}
} // namespace src_u13

// --- Merged from ui1_frame_activation.cpp ---
namespace src_u14 {
// Source Engine vgui: Frame_Activate implementation.

namespace
{
struct Frame
{
    struct Methods
    {
        void* (*Handle)(Frame*);
        void* slots0[37];
        void (*SetVisible)(Frame*, bool);
        bool (*IsVisible)(Frame*);
        void* slots1[22];
        void (*SetEnabled)(Frame*, bool);
        void* slots2[203];
        void (*ActivateExisting)(Frame*);
        void* slots3[14];
        bool (*ShouldActivate)(Frame*);
        void (*OnActivated)(Frame*);
    }* methods;
    byte reserved[0x394];
    s8 state;
};
struct Surface
{
    struct Methods
    {
        void* slots0[59];
        void (*SetMinimized)(Surface*, void*, bool);
        void* slots1[18];
        bool (*SupportsFeature)(Surface*, int);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[41];
        void (*MoveToFront)(PanelManager*, void*);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" PanelManager* g_PanelManager_14D40B358;
}

// @decomp va=0x1404a5130 symbol=Frame_Activate_1404A5130 status=cleaned name=Frame_Activate subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_Activate_1404A5130(Frame* frame)
{
    if ((frame->methods->IsVisible(frame) && !frame->methods->ShouldActivate(frame)) ||
        !g_Surface_14D40B3B0->methods->SupportsFeature(g_Surface_14D40B3B0, 5))
    {
        frame->methods->ActivateExisting(frame);
        return;
    }

    auto manager = g_PanelManager_14D40B358;
    auto managerMethods = manager->methods;
    managerMethods->MoveToFront(manager, frame->methods->Handle(frame));
    auto surface = g_Surface_14D40B3B0;
    auto surfaceMethods = surface->methods;
    surfaceMethods->SetMinimized(surface, frame->methods->Handle(frame), true);
    frame->methods->SetVisible(frame, true);
    frame->methods->SetEnabled(frame, true);
    if (frame->state < 0)
        frame->state &= 0x3f;
    frame->methods->OnActivated(frame);
}
} // namespace src_u14

// --- Merged from ui1_frame_apply_settings.cpp ---
namespace src_u15 {
// Source Engine vgui: Frame_ApplySettings implementation.

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

struct Panel
{
    struct Methods
    {
        void* slots[6];
        void (*ApplySettings)(Panel*, KeyValues*);
    }* methods;
};

struct Frame
{
    struct Methods
    {
        void* slots0[26];
        int (*GetScheme)(Frame*);
        void* slots1[238];
        void (*SetTitle)(Frame*, const char*, bool);
        void* slots2[20];
        void (*SetTitleBarVisible)(Frame*, bool);
    }* methods;
    byte reserved[0x278];
    Panel* client;
    byte reserved2[0xf8];
    int insetX;
    byte reserved3[0x14];
    u32 titleFont;
    char reserved4[1];
    byte flags;
};

struct Scheme
{
    struct Methods
    {
        void* slots[3];
        u32 (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, int);
    }* methods;
};

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void PanelSettings_1404CA510(Frame*, KeyValues*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int GetInt_1404748F0(KeyValues*, const char*, int);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
}

// @decomp va=0x1404a6cc0 symbol=Frame_ApplySettings_1404A6CC0 status=cleaned name=Frame_ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_ApplySettings_1404A6CC0(Frame* frame, KeyValues* settings)
{
    if (auto visibility = FindKey_1404744E0(settings, "visible", true))
    {
        visibility->value.integer = -1;
        visibility->type = 2;
    }
    PanelSettings_1404CA510(frame, settings);
    auto client = frame->client;
    client->methods->ApplySettings(client, settings);

    auto titleBarVisible = FindKey_1404744E0(settings, "settitlebarvisible", false);
    if (titleBarVisible && !ReadInt(titleBarVisible))
        frame->methods->SetTitleBarVisible(frame, false);

    auto title = GetString_140474AE0(settings, "title", "");
    if (title && *title)
        frame->methods->SetTitle(frame, title, true);
    auto font = GetString_140474AE0(settings, "title_font", "");
    if (font && *font)
    {
        auto manager = g_SchemeManager_14D40B3A8;
        auto methods = manager->methods;
        auto scheme = methods->GetScheme(manager, frame->methods->GetScheme(frame));
        if (scheme)
            frame->titleFont = scheme->methods->GetFont(scheme, font, false);
    }
    if (auto inset = FindKey_1404744E0(settings, "clientinsetx_override", false))
    {
        auto x = GetInt_1404748F0(inset, nullptr, 0);
        frame->flags |= 0x40;
        frame->insetX = x;
    }
}
} // namespace src_u15

// --- Merged from ui1_frame_system_button_destroy.cpp ---
namespace src_u16 {
// Source Engine vgui: vgui::FrameSystemButton::DeleteFrameSystemButton implementation.

namespace
{
struct Image
{
    struct Methods
    {
        void* slots[6];
        void (*Release)(Image*, unsigned);
    }* methods;
};
struct ImageVector
{
    BufferCleanup::Buffer memory;
    size_t count;
    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(memory);
    }
};
struct FrameSystemButton
{
    const void* methods;
    byte reserved1[0x480];
    Image* arrow;
    byte reserved2[0x30];
    ImageVector images[2];
};
extern "C" char g_FrameButtonMethods_14137F3D8[];
extern "C" void DestroyButton_1404979A0(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404a3a60 symbol=DeleteFrameSystemButton_1404A3A60 status=cleaned name=vgui::FrameSystemButton::DeleteFrameSystemButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE FrameSystemButton* DeleteFrameSystemButton_1404A3A60(FrameSystemButton* button, unsigned flags)
{
    button->images[1].Clear();
    button->images[0].Clear();
    auto arrow = button->arrow;
    button->methods = g_FrameButtonMethods_14137F3D8;
    if (arrow)
        arrow->methods->Release(arrow, 1);
    DestroyButton_1404979A0(button);
    if (flags & 1)
        Delete_14117FCF0(button, sizeof(*button));
    return button;
}
} // namespace src_u16

// --- Merged from ui1_frame_system_button_press.cpp ---
namespace src_u17 {
// Source Engine vgui: vgui::FrameSystemButton::OnMouseDoublePressed implementation.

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

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[23];
        const char* (*Name)(Panel*);
        void* slots1[19];
        void (*PostMessage)(Panel*, void*, KeyValues*, float);
        void* slots2[2];
        void* (*Parent)(Panel*);
    }* methods;
};

struct FrameSystemButton : Panel
{
    byte reserved[0x468];
    Panel* menu;
    byte reserved2[0x40];
    bool ready;
};

struct PanelManager
{
    struct Methods
    {
        void* slots0[33];
        int (*GetChildCount)(PanelManager*, void*);
        void* (*GetChild)(PanelManager*, void*, int);
        void* slots1[43];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};

extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int CompareNames_140466D30(const char*, const char*);
}

// @decomp va=0x1404a38b0 symbol=FrameSystemButton_OnMouseDoublePressed_1404A38B0 status=cleaned name=vgui::FrameSystemButton::OnMouseDoublePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FrameSystemButton_OnMouseDoublePressed_1404A38B0(FrameSystemButton* button, int code)
{
    if (!button->ready || code != 0x6c)
        return;
    auto menu = button->menu;
    if (menu)
    {
        for (int index = 0; ; ++index)
        {
            auto manager = g_PanelManager_14D40B358;
            int count;
            if (manager)
            {
                auto methods = manager->methods;
                count = methods->GetChildCount(manager, menu->methods->Handle(menu));
                manager = g_PanelManager_14D40B358;
            }
            else
                count = 0;
            if (index >= count)
                break;
            auto methods = manager->methods;
            auto handle = methods->GetChild(manager, menu->methods->Handle(menu), index);
            auto item = methods->Resolve(manager, handle, g_Module_167F4FAF0);
            if (item && CompareNames_140466D30(item->methods->Name(item), "Close") == 0)
            {
                auto message = new KeyValues("CloseFrameButtonPressed");
                auto buttonMethods = button->methods;
                buttonMethods->PostMessage(button, buttonMethods->Parent(button), message, 0.0f);
                break;
            }
        }
    }
}
} // namespace src_u17

// --- Merged from ui1_graph_panel_large.cpp ---
namespace src_u18 {
// Source Engine vgui: GraphPanel_Create implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct GraphPanel : Panel
{
    void* volatile points;
    volatile size_t capacity, growSize;
    int head, tail, firstFree, count, allocated;
    volatile int lastAlloc;
    void* elements;
    float range, reserved, last;
    bool paused;
    float low, high;
    bool scale;
    void* lines;
    size_t lineCapacity, lineGrow;
    int lineCount;
    int reserved2;
    int xGap, yGap;
};
extern "C" Panel::Methods g_GraphPanelMethods_141379668;
extern "C" void* CreateGraphPanel_1404A82E0();
static bool g_MessagesRegistered_1696CC7A8;
static bool g_AnimationsRegistered_1696CC7B8;
static bool g_VariablesRegistered_1696CC7B9;
}

// @decomp va=0x1404a82f0 symbol=GraphPanel_Create_1404A82F0 status=cleaned name=GraphPanel_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* GraphPanel_Create_1404A82F0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x300));
    if (self)
    {
        Panel_Init_1404C1920(self, nullptr, nullptr);
        self->methods = &g_GraphPanelMethods_141379668;

        if (!g_MessagesRegistered_1696CC7A8)
        {
            g_MessagesRegistered_1696CC7A8 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GraphPanel");
            entry->factory = CreateGraphPanel_1404A82E0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
        }

        if (!g_AnimationsRegistered_1696CC7B8)
        {
            g_AnimationsRegistered_1696CC7B8 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "GraphPanel");
            entry->factory = CreateGraphPanel_1404A82E0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
        }

        if (!g_VariablesRegistered_1696CC7B9)
        {
            g_VariablesRegistered_1696CC7B9 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "GraphPanel");
            entry->factory = CreateGraphPanel_1404A82E0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
        }

        auto graph = static_cast<GraphPanel*>(self);
        graph->points = nullptr;
        graph->capacity = 0;
        graph->growSize = 0;
        graph->lastAlloc = -1;
        graph->elements = graph->points;
        graph->head = -1;
        graph->tail = -1;
        graph->firstFree = -1;
        graph->count = graph->allocated = 0;
        graph->lines = nullptr;
        graph->lineCapacity = 0;
        graph->lineGrow = 0;
        graph->lineCount = 0;
        graph->range = 100.0f;
        graph->reserved = 0;
        graph->low = 0;
        graph->high = 1.0f;
        graph->scale = true;
        graph->last = 0;
        graph->paused = false;
        graph->xGap = 2;
        graph->yGap = 2;
    }
    else
        self = nullptr;
    return self;
}
} // namespace src_u18

// --- Merged from ui1_gui_message_box_ctor.cpp ---
namespace src_u19 {
// Source Engine vgui: MessageBox_Init implementation.

namespace
{
struct MessageBox
{
    const void* methods;
    byte reserved[0x3c0];
    void* label;
};
extern "C" char g_GuiMessageBoxMethods_141380AF8[];
extern "C" void* CreateGuiMessageBox_1404BDCC0();
extern "C" void Frame_Init_1404A3B70(MessageBox*, void*, const char*, bool, bool);
extern "C" void Frame_SetTitle_1404A5E40(MessageBox*, const char*, bool);
extern "C" u8* Construct_1404AAA00(u8*, void*, const char*, const char*);
extern "C" void MessageBox_Setup_1404BDFA0(MessageBox*);

struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
    }* methods;
};
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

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
extern "C" void OnShutdownRequest_140496C84();
extern "C" void RegisterMessage_1402227B0(Messages*, const Message&);
static bool messageMapRegistered;
static bool animationMapRegistered;
static bool variableMapRegistered;
static bool shutdownRegistered;
}

// @decomp va=0x1404bdd30 symbol=MessageBox_Init_1404BDD30 status=cleaned name=MessageBox_Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MessageBox* MessageBox_Init_1404BDD30(MessageBox* self, const char* title, const char* text, void* parent)
{
    Frame_Init_1404A3B70(self, parent, nullptr, false, true);
    self->methods = g_GuiMessageBoxMethods_141380AF8;
    if (!messageMapRegistered)
    {
        messageMapRegistered = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GuiMessageBox");
        entry->factory = CreateGuiMessageBox_1404BDCC0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Frame");
    }
    if (!animationMapRegistered)
    {
        animationMapRegistered = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "GuiMessageBox");
        entry->factory = CreateGuiMessageBox_1404BDCC0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Frame");
    }
    if (!variableMapRegistered)
    {
        variableMapRegistered = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "GuiMessageBox");
        entry->factory = CreateGuiMessageBox_1404BDCC0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Frame");
    }
    if (!shutdownRegistered)
    {
        shutdownRegistered = true;
        Handler handler = { OnShutdownRequest_140496C84, 0, 0, 0 };
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GuiMessageBox");
        alignas(16) Message message;
        message.name = "ShutdownRequest";
        message.handler = handler;
        message.count = 0;
        message.type = 0;
        message.argument = nullptr;
        message.argumentSymbol = 0;
        message.argument2 = nullptr;
        message.argumentSymbol2 = 0;
        message.type2 = 0;
        RegisterMessage_1402227B0(entry, message);
    }
    Frame_SetTitle_1404A5E40(self, title, true);
    auto allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    auto storage = static_cast<u8*>(allocator->methods->Allocate(allocator, 0x318));
    self->label = storage ? Construct_1404AAA00(storage, self, nullptr, text) : nullptr;
    MessageBox_Setup_1404BDFA0(self);
    return self;
}
} // namespace src_u19

// --- Merged from ui1_image_list_destroy.cpp ---
namespace src_u20 {
// Source Engine vgui: DeleteImageList implementation.

namespace
{
struct Image
{
    struct Methods
    {
        void* slots[6];
        void (*Release)(Image*, unsigned);
    }* methods;
};

struct ImageList
{
    BufferCleanup::Buffer storage;
    int count;
    byte reserved[4];
    bool ownsImages;
};

extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404afbb0 symbol=DeleteImageList_1404AFBB0 status=cleaned name=DeleteImageList subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ImageList* DeleteImageList_1404AFBB0(ImageList* list)
{
    if (list->ownsImages)
    {
        for (int i = 1; i < list->count; ++i)
        {
            auto image = static_cast<Image**>(list->storage.data)[i];
            if (image)
                image->methods->Release(image, 1);
        }
    }

    list->count = 0;
    BufferCleanup::Purge(list->storage);
    BufferCleanup::Purge(list->storage);
    Delete_14117FCF0(list, sizeof(*list));
    return list;
}
} // namespace src_u20

// --- Merged from ui1_image_panel_get_settings.cpp ---
namespace src_u21 {
// Source Engine vgui: vgui::ImagePanel::GetSettings implementation.

namespace
{
struct KeyValues
{
    byte reserved[0x18];
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    byte type;
};

struct Border
{
    struct Methods
    {
        void* slots[7];
        const char* (*Name)(Border*);
    }* methods;
};

struct ImagePanel
{
    struct Methods
    {
        void* slots[75];
        Border* (*GetBorder)(ImagePanel*);
    }* methods;
    byte reserved[0x280];
    const char* image;
    const char* fillColor;
    const char* drawColor;
    byte scaleImage;
    byte tileImage;
    byte tileHorizontally;
    byte tileVertically;
    float scaleAmount;
    byte reserved2[0x14];
    int tileHorizontalOverride;
    int tileVerticalOverride;
};

extern "C" void Panel_GetSettings_1404CBD80(ImagePanel*, KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetStringValue_140474FD0(KeyValues*, const char*);

static FORCEINLINE void SetString(KeyValues* settings, const char* key, const char* text)
{
    auto value = FindKey_1404744E0(settings, key, true);
    if (value)
        SetStringValue_140474FD0(value, text);
}

static FORCEINLINE void SetBoolean(KeyValues* settings, const char* key, byte state)
{
    auto value = FindKey_1404744E0(settings, key, true);
    if (value)
    {
        value->type = 2;
        value->value.integer = state != 0;
    }
}

static FORCEINLINE void SetInteger(KeyValues* settings, const char* key, int number)
{
    auto value = FindKey_1404744E0(settings, key, true);
    if (value)
    {
        value->value.integer = number;
        value->type = 2;
    }
}
}

// @decomp va=0x1404a99c0 symbol=ImagePanel_GetSettings_1404A99C0 status=cleaned name=vgui::ImagePanel::GetSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImagePanel_GetSettings_1404A99C0(ImagePanel* panel, KeyValues* settings)
{
    Panel_GetSettings_1404CBD80(panel, settings);
    if (auto image = panel->image)
        SetString(settings, "image", image);
    if (auto fill = panel->fillColor)
        SetString(settings, "fillcolor", fill);
    if (auto draw = panel->drawColor)
        SetString(settings, "drawcolor", draw);
    if (panel->methods->GetBorder(panel))
    {
        auto border = panel->methods->GetBorder(panel);
        SetString(settings, "border", border->methods->Name(border));
    }
    SetBoolean(settings, "scaleImage", panel->scaleImage);
    const float scale = panel->scaleAmount;
    if (auto value = FindKey_1404744E0(settings, "scaleAmount", true))
    {
        value->value.real = scale;
        value->type = 3;
    }
    SetBoolean(settings, "tileImage", panel->tileImage);
    SetBoolean(settings, "tileHorizontally", panel->tileHorizontally);
    SetBoolean(settings, "tileVertically", panel->tileVertically);
    SetInteger(settings, "tileHorizontalOverride", panel->tileHorizontalOverride);
    SetInteger(settings, "tileVerticalOverride", panel->tileVerticalOverride);
}
} // namespace src_u21

// --- Merged from ui1_image_panel_methods.cpp ---
namespace src_u22 {
// Source Engine vgui: vgui::AnimatingImagePanel::AddImage, vgui::ImagePanel::ApplySchemeSettings, and vgui::ImagePanel::SetImageName helpers.

namespace
{
struct Image
{
    struct Methods
    {
        void* slots[3];
        void (*GetSize)(Image*, int*, int*);
    }* methods;
};
struct AnimatingImagePanel
{
    byte reserved[0x288];
    void* frames;
    byte reserved2[0x22];
    bool scaleImage;
};
struct ImagePanel
{
    struct Methods
    {
        void* slots0[72];
        void (*InvalidateLayout)(ImagePanel*, bool, bool);
        void* slots1[167];
        void (*SetImage)(ImagePanel*, Image*);
    }* methods;
    byte reserved[0x280];
    char* imageName;
    byte reserved2[0x10];
    bool hardwareFilter;
};
struct SchemeManager
{
    struct Methods
    {
        void* slots[7];
        Image* (*GetImage)(SchemeManager*, const char*, bool);
    }* methods;
};
struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
        void* slots[3];
        void (*Free)(MemAlloc*, void*);
    }* methods;
};
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" int UtlVecAddU64_1401e97e0(void*, const void*);
extern "C" void W13P_Panel_SetSize(void*, int, int);
extern "C" void ApplyPanelScheme_1404C98C0(ImagePanel*, void*);
}

// @decomp va=0x1404840a0 symbol=AnimatingImagePanel_AddImage_1404840A0 status=cleaned name=vgui::AnimatingImagePanel::AddImage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void AnimatingImagePanel_AddImage_1404840A0(AnimatingImagePanel* panel, Image* image)
{
    auto geometry = image;
    UtlVecAddU64_1401e97e0(&panel->frames, &image);
    if (!panel->scaleImage && geometry)
    {
        int height, width;
        geometry->methods->GetSize(geometry, &width, &height);
        W13P_Panel_SetSize(panel, width, height);
    }
}

// @decomp va=0x1404aa350 symbol=ImagePanel_ApplySchemeSettings_1404AA350 status=cleaned name=vgui::ImagePanel::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImagePanel_ApplySchemeSettings_1404AA350(ImagePanel* panel, void* scheme)
{
    ApplyPanelScheme_1404C98C0(panel, scheme);
    auto imageName = panel->imageName;
    if (imageName && strlen(imageName))
    {
        auto methods = panel->methods;
        auto manager = g_SchemeManager_14D40B3A8;
        auto image = manager->methods->GetImage(manager, imageName, panel->hardwareFilter);
        methods->SetImage(panel, image);
    }
}




// @decomp va=0x1404a93e0 symbol=ImagePanel_SetImageName_1404A93E0 status=cleaned name=vgui::ImagePanel::SetImageName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImagePanel_SetImageName_1404A93E0(ImagePanel* panel, const char* name)
{
    if (name && panel->imageName && !Compare_140466D30(name, panel->imageName))
        return;
    ptrdiff_t size = strlen(name) + 1;
    auto allocator = g_MemAlloc_14D40B538;
    auto oldName = panel->imageName;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    allocator->methods->Free(allocator, oldName);
    allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    auto newName = static_cast<char*>(allocator->methods->Allocate(allocator, size));
    panel->imageName = newName;
    Strncpy_1411BD6D0(newName, name, size);
    if (size > 0)
        newName[size - 1] = 0;
    panel->methods->InvalidateLayout(panel, false, true);
}
} // namespace src_u22

// --- Merged from ui1_label_content_alignment.cpp ---
namespace src_u23 {
// Source Engine vgui: Label_CalculateContentBounds implementation.

namespace
{
struct Image
{
    struct Methods
    {
        void* slots[3];
        void (*GetContentSize)(Image*, int&, int&);
    }* methods;
};

struct LabelImage
{
    Image* image;
    short offset;
};

struct Label
{
    struct Methods
    {
        void* slots[81];
        void (*GetPaintSize)(Label*, int&, int&);
    }* methods;
    byte reserved[0x278];
    int alignment;
    byte reserved2[0xc];
    LabelImage* images;
    byte reserved3[0x10];
    int count;
};
}

// @decomp va=0x1404ab9f0 symbol=Label_CalculateContentBounds_1404AB9F0 status=cleaned name=Label_CalculateContentBounds subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_CalculateContentBounds_1404AB9F0(Label* label, int& x, int& y, int& right, int& bottom)
{
    int width, height;
    label->methods->GetPaintSize(label, width, height);
    x = 0;
    y = 0;
    int contentWidth = 0;
    int contentHeight = 0;
    int alignment = label->alignment;
    for (int i = 0; i < label->count; ++i)
    {
        const auto& image = label->images[i];
        if (image.image)
        {
            int imageWidth, imageHeight;
            image.image->methods->GetContentSize(image.image, imageWidth, imageHeight);
            if (imageWidth > width)
                alignment = 3;
            contentHeight = contentHeight > imageHeight ? contentHeight : imageHeight;
            contentWidth += imageWidth + image.offset;
        }
    }

    switch (alignment)
    {
        case 0: case 3: case 6:
            x = 0;
            break;
        case 1: case 4: case 7:
            x = (width - contentWidth) / 2;
            break;
        case 2: case 5: case 8:
            x = width - contentWidth;
            break;
    }
    switch (label->alignment)
    {
        case 0: case 1: case 2:
            y = 0;
            break;
        case 3: case 4: case 5:
            y = (height - contentHeight) / 2;
            break;
        case 6: case 7: case 8:
            y = height - contentHeight;
            break;
    }
    right = x + contentWidth;
    bottom = y + contentHeight;
}
} // namespace src_u23
