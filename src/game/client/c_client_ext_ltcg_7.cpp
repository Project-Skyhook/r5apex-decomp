#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// @decomp-ltcg

// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModFrame_SetCommandTarget.
// ---------------------------------------------------------------------------

namespace {
struct Panel;
struct Surface;
struct KeyValues;
struct CommandEngine;
struct PanelMethods {
    void* (*GetVPanel)(Panel*);
    void* pad008[(0xc0 - 8) / 8];
    const char* (*GetName)(Panel*);
    void* pad0c8[(0x9e8 - 0xc8) / 8];
    KeyValues* (*GetSettings)(Panel*);
    void (*ExpandCommand)(Panel*, const char*, char*);
};
struct Panel {
    PanelMethods* methods;
    byte pad008[0x3b8 - 8];
    Panel* target;
};
struct SurfaceMethods {
    void* pad000[0x108 / 8];
    int (*GetChildCount)(Surface*, void*);
    void* (*GetChild)(Surface*, void*, int);
    void* pad118[(0x270 - 0x118) / 8];
    Panel* (*ResolvePanel)(Surface*, void*, const char*);
};
struct Surface { SurfaceMethods* methods; };
struct CommandEngineMethods {
    void* pad000[0xb8 / 8];
    void (*Execute)(CommandEngine*, const char*);
};
struct CommandEngine { CommandEngineMethods* methods; };
struct CommandText {
    const void* methods;
    byte prefix;
    char text[0x117];
};

extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" const char g_EmptyString_141324120[];
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_ButtonType_14288DC98[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int ToLower_1411BC5AC(int);
extern "C" char g_LastCommandTarget_1655B4960[256];
extern "C" CommandEngine* g_CommandEngine_14D415040;
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" CommandText* FormatCommand_140222110(CommandText*, const char*, ...);
extern "C" void CopyTarget_1411BD6D0(char*, const char*, size_t);

static DECOMP_NOINLINE void ActivateCommandTarget_14092A1A0(Panel*, const char* target) {
    if (!Compare_140466D30(target, g_LastCommandTarget_1655B4960))
        return;
    CommandText command;
    if (g_LastCommandTarget_1655B4960[0]) {
        CommandText* formatted = FormatCommand_140222110(&command, "ent_fire %s fireuser2", g_LastCommandTarget_1655B4960);
        g_CommandEngine_14D415040->methods->Execute(g_CommandEngine_14D415040, formatted->text);
    }
    CopyTarget_1411BD6D0(g_LastCommandTarget_1655B4960, target, sizeof(g_LastCommandTarget_1655B4960));
    const bool valid = g_LastCommandTarget_1655B4960[0] != '\0';
    g_LastCommandTarget_1655B4960[sizeof(g_LastCommandTarget_1655B4960) - 1] = '\0';
    if (valid) {
        CommandText* formatted = FormatCommand_140222110(&command, "ent_fire %s fireuser1", g_LastCommandTarget_1655B4960);
        g_CommandEngine_14D415040->methods->Execute(g_CommandEngine_14D415040, formatted->text);
    }
}

static FORCEINLINE int ChildCount(Panel* parent) {
    Surface* surface = g_PanelSurface_14D40B358;
    if (surface) {
        SurfaceMethods* methods = surface->methods;
        return methods->GetChildCount(surface, parent->methods->GetVPanel(parent));
    }
    return 0;
}
}

// @decomp va=0x140928880 symbol=BaseModFrame_SetCommandTarget status=cleaned name=BaseModFrame_SetCommandTarget subsys=client_entities
extern "C" void BaseModFrame_SetCommandTarget(Panel* panel, const char* childName) {
    Panel* child = nullptr;
    for (int index = 0; index < ChildCount(panel); ++index) {
        Surface* surface = g_PanelSurface_14D40B358;
        SurfaceMethods* methods = surface->methods;
        void* handle = methods->GetChild(surface, panel->methods->GetVPanel(panel), index);
        child = methods->ResolvePanel(surface, handle, g_ClientModule_167F4FAF0);
        if (child && !strcmp(childName, child->methods->GetName(child)))
            goto found;
    }
    return;
found:
    panel->target = child;
    Panel* button = DynamicCast_14119FA5C(child, 0, g_PanelType_1428825B0, g_ButtonType_14288DC98, 0);
    if (!button)
        return;
    const char* command = GetString_140474AE0(button->methods->GetSettings(button), "command", g_EmptyString_141324120);
    const char* prefix = "virtual_ui_command_";
    const uintp displacement = reinterpret_cast<uintp>(prefix) - reinterpret_cast<uintp>(command);
    for (;;) {
        const char letter = *reinterpret_cast<const char*>(reinterpret_cast<uintp>(command) + displacement);
        if (!letter)
            break;
        const int actual = *command;
        const int expected = ToLower_1411BC5AC(letter);
        const int lowered = ToLower_1411BC5AC(actual);
        // Keep the cursor advance after both character conversions.
        _ReadWriteBarrier();
        ++command;
        if (lowered == expected)
            continue;
        return;
    }
    if (command) {
        char target[256];
        memset(target, 0, sizeof(target));
        panel->methods->ExpandCommand(panel, command, target);
        ActivateCommandTarget_14092A1A0(panel, target);
    }
}

extern "C" byte* g_Input_14D4DCFE8;
extern "C" void* g_Panels_14D40B3C0;
extern "C" const char* GetFooterText_140929BF0();
extern "C" void BaseUpdate_1404A5470(Panel*);

static FORCEINLINE Panel* GetInputPanel()
{
    s64 handle = *reinterpret_cast<s64*>(g_Input_14D4DCFE8 + 0x310);
    if (handle == -1)
        return nullptr;
    using Get = void* (*)(void*, s64);
    void* item = (*reinterpret_cast<Get**>(g_Panels_14D40B3C0))[19](g_Panels_14D40B3C0, handle);
    if (!item)
        return nullptr;
    auto* surface = g_PanelSurface_14D40B358;
    return surface->methods->ResolvePanel(surface, item, g_ClientModule_167F4FAF0);
}

// @decomp va=0x1409280a0 symbol=UpdatePanelCommandTarget_1409280A0 status=cleaned name=UpdatePanelCommandTarget subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdatePanelCommandTarget_1409280A0(Panel* panel)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<byte*>(panel) + 0x6e8))
    {
        using Query = bool (*)(Panel*);
        const char* target = "";
        if ((*reinterpret_cast<Query**>(panel))[0x138 / 8](panel) && !GetInputPanel())
            target = GetFooterText_140929BF0();
        ActivateCommandTarget_14092A1A0(panel, target);
    }
    BaseUpdate_1404A5470(panel);
}
