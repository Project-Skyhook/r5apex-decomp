// Source Engine game/shared: BaseViewport_Construct implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
using ClassName = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassName className;
};
struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassName className;
};
struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassName className;
};

using ComparePanelNames = bool (*)(const char* const*, const char* const*);
struct Viewport
{
    struct Table { void* (*Handle)(Viewport*); }* methods;
    byte reserved08[0x60];
    void* rawPanel;
    byte reserved70[0x260];
    void* lookupMethods;
    byte reserved2d8[8];
    void* events;
    void* background;
    ComparePanelNames compare;
    void* volatile dictionary;
    s64 volatile dictionaryCapacity;
    s64 volatile dictionaryGrow;
    s32 root;
    s32 treeCount;
    s32 firstFree, lastAllocated;
    void* nodes;
    void* panels;
    s64 panelCapacity;
    s64 volatile panelGrow;
    s32 panelCount;
    byte pad344[4];
    bool external;
    bool initialized;
    bool active;
    byte pad34b[5];
    void* focus;
    void* lastFocus;
    byte pad360[16];
    u64 splitIndex;
    u16 token;
};

struct PanelManager
{
    struct Table
    {
        void* reserved[0x1a8 / 8];
        void (*Enable)(PanelManager*, void*, bool);
    }* methods;
};

struct Surface
{
    struct Table
    {
        void* reserved[0x3b8 / 8];
        void (*Initialize)(Surface*);
    }* methods;
};

struct Manager
{
    struct Table
    {
        void* reserved[0x118 / 8];
        u16 (*Register)(Manager*, void*);
    }* methods;
};
}

extern "C" void EditablePanel_Init_14049E5B0(Viewport*, Viewport*, const char*);
extern "C" const char* BaseViewportClassName_140A6BC90();
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);
extern "C" Viewport::Table g_BaseViewportMethods_1414BC6E0;
extern "C" void* g_ViewportMethods_1414BBCF8[];
extern "C" bool ComparePanelNames_1401B3420(const char* const*, const char* const*);
extern "C" void ConfigureViewport_1404CE0C0(Viewport*, bool);
extern "C" PanelManager* g_Panels_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Manager* g_Manager_14D40B3C0;
static bool g_messageMap;
static bool g_animationMap;
static bool g_variableMap;

// @decomp va=0x140a6be80 symbol=BaseViewport_Construct_140A6BE80 status=cleaned name=BaseViewport_Construct subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Viewport* BaseViewport_Construct_140A6BE80(Viewport* viewport)
{
    EditablePanel_Init_14049E5B0(viewport, nullptr, "CBaseViewport");
    viewport->methods = &g_BaseViewportMethods_1414BC6E0;
    viewport->lookupMethods = g_ViewportMethods_1414BBCF8;
    if (!g_messageMap)
    {
        g_messageMap = true;
        auto* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CBaseViewport");
        entry->className = BaseViewportClassName_140A6BC90;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
    }
    if (!g_animationMap)
    {
        g_animationMap = true;
        auto* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseViewport");
        entry->className = BaseViewportClassName_140A6BC90;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
    }
    if (!g_variableMap)
    {
        g_variableMap = true;
        auto* entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CBaseViewport");
        entry->className = BaseViewportClassName_140A6BC90;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
    }

    viewport->compare = nullptr;
    viewport->dictionary = nullptr;
    viewport->dictionaryCapacity = 0;
    viewport->dictionaryGrow = 0;
    viewport->nodes = viewport->dictionary;
    viewport->root = -1;
    viewport->treeCount = 0;
    viewport->firstFree = -1;
    viewport->lastAllocated = -1;
    _ReadWriteBarrier();
    if (!viewport->compare)
    {
        _ReadWriteBarrier();
        viewport->compare = ComparePanelNames_1401B3420;
    }

    viewport->panels = nullptr;
    viewport->panelCapacity = 0;
    viewport->panelGrow = 0;
    viewport->panelCount = 0;
    viewport->initialized = false;
    viewport->active = false;
    viewport->events = nullptr;
    ConfigureViewport_1404CE0C0(viewport, false);

    PanelManager* panels = g_Panels_14D40B358;
    const auto* methods = panels->methods;
    methods->Enable(panels, viewport->methods->Handle(viewport), false);
    g_Surface_14D40B3B0->methods->Initialize(g_Surface_14D40B3B0);
    Manager* manager = g_Manager_14D40B3C0;
    viewport->background = nullptr;
    viewport->external = false;
    viewport->focus = nullptr;
    viewport->lastFocus = nullptr;
    viewport->splitIndex = ~0ull;
    _ReadWriteBarrier();
    viewport->token = manager->methods->Register(manager, viewport->rawPanel);
    return viewport;
}

