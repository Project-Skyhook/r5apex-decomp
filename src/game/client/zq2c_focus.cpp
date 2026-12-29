// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Key;
struct Frame;
struct PanelSurface;
struct Methods {
    void* (*GetVPanel)(Frame*);
    void* pad08[(0xc0 - 8) / 8];
    const char* (*GetName)(Frame*);
    void* padc8[(0x5d8 - 0xc8) / 8];
    void (*RequestFocus)(Frame*);
    void* pad5e0[(0x9f8 - 0x5e0) / 8];
    void (*MapEntityName)(Frame*, const char*, char*);
};
struct Frame {
    Methods* methods;
    byte pad008[0x3b8 - 8];
    Frame* focusOverride;
    byte pad3c0[0x6e8 - 0x3c0];
    Key* settings;
};
struct SurfaceMethods {
    void* pad00[0x108 / 8];
    int (*GetChildCount)(PanelSurface*, void*);
    void* (*GetChild)(PanelSurface*, void*, int);
    void* pad118[(0x270 - 0x118) / 8];
    Frame* (*ResolvePanel)(PanelSurface*, void*, const char*);
};
struct PanelSurface { SurfaceMethods* methods; };
struct FormattedString {
    void* methods;
    byte flags;
    char text[256];
    uint64 length;
    uint64 extra;
};

extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" void Frame_NavigateToDefault_1404A4F10(Frame*);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" FormattedString* Format_140222110(FormattedString*, const char*, ...);
// Callee stub for entity navigation.
static DECOMP_NOINLINE void BaseModUI_NavigateToEntity_14092A1A0(Frame*, const char* name)
{
    static volatile char first;
    first = *name;
}
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE int ChildCount(Frame* frame) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    if (surface) {
        SurfaceMethods* methods = surface->methods;
        auto* dispatch = reinterpret_cast<Methods*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)frame->methods)));
        void* panel = dispatch->GetVPanel(frame);
        return methods->GetChildCount(surface, reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)panel))));
    }
    return 0;
}
}

extern "C" __declspec(dllexport) void KeepEntityNavigation(Frame* frame, const char* name)
{
    BaseModUI_NavigateToEntity_14092A1A0(frame, name);
}

// @decomp va=0x140928140 symbol=BaseModFrame_FocusDefault status=cleaned name=shared_vfunc_928140 subsys=client_entities
extern "C" void BaseModFrame_FocusDefault(Frame* frame) {
    Frame_NavigateToDefault_1404A4F10(frame);
    {
        char mappedName[288];
        const char* entity = GetString_140474AE0(frame->settings, "default/entity", nullptr);
        if (entity) {
            frame->methods->MapEntityName(frame, entity, mappedName);
            BaseModUI_NavigateToEntity_14092A1A0(frame, mappedName);
        }
    }
    const char* control = GetString_140474AE0(frame->settings, "default/control", nullptr);
    if (control) {
        FormattedString path;
        const char* setting = Format_140222110(&path, "controls/%s/name", control)->text;
        const char* name = GetString_140474AE0(frame->settings, setting, control);
        for (int index = 0; index < ChildCount(frame); ++index) {
            PanelSurface* surface = g_PanelSurface_14D40B358;
            SurfaceMethods* methods = surface->methods;
            void* handle = methods->GetChild(surface, frame->methods->GetVPanel(frame), index);
            Frame* child = methods->ResolvePanel(surface, handle, g_ClientModule_167F4FAF0);
            if (child && Compare_140466D30(child->methods->GetName(child), name) == 0) {
                Frame* focus = frame->focusOverride;
                if (focus)
                    focus->methods->RequestFocus(focus);
                else
                    child->methods->RequestFocus(child);
                break;
            }
        }
    }
}
