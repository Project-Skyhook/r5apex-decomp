#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyPanel, CreatePanel.
// ---------------------------------------------------------------------------

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad0[71];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* pad1[18];
        void (*SetScheme)(Panel*, const char*);
        void* pad2[49];
        void (*SetVisible)(Panel*, bool);
    }* methods;
};
struct Script
{
    void* methods;
    s64 handle;
    byte reserved[0xfa10];
    void* vm;
};
struct Screen
{
    byte reserved[0xa08];
    int width, height;
    byte padding[0xa0];
    Panel* panel;
    void* data;
    Script* script;
};
struct Factory
{
    struct Methods
    {
        void* unused[2];
        Panel* (*Create)(Factory*, const char*, void*, Screen**, void*, void*);
        void (*Destroy)(Factory*, Panel*);
    }* methods;
};
struct PanelSystem
{
    struct Methods
    {
        void* pad0[3];
        void (*GetSize)(PanelSystem*, void*, int*, int*);
        void* pad1[8];
        void (*GetBounds)(PanelSystem*, void*, int*, int*);
    }* methods;
};
extern "C" Factory* GetFactory_14072B670();
extern "C" void ReleaseHandle_1410567B0(void*, s64);
extern "C" void ReleaseScript_14097CDE0(Script*);
extern "C" PanelSystem* g_Panels_14D40B358;
}

// @decomp va=0x1406e2fd0 symbol=DestroyPanel_1406E2FD0 status=cleaned name=DestroyPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyPanel_1406E2FD0(Screen* screen)
{
    Script* script = screen->script;
    if (script)
    {
        if (script->handle != -1)
            ReleaseHandle_1410567B0(script->vm, script->handle);
        script->handle = -1;
        ReleaseScript_14097CDE0(script);
        screen->script = nullptr;
    }
    if (screen->panel)
    {
        Factory* factory = GetFactory_14072B670();
        factory->methods->Destroy(factory, screen->panel);
        screen->panel = nullptr;
    }
}

// @decomp va=0x1406e2ea0 symbol=CreatePanel_1406E2EA0 status=cleaned name=CreatePanel subsys=client_entities
extern "C" DECOMP_NOINLINE void CreatePanel_1406E2EA0(Screen* screen, const char* name)
{
    DestroyPanel_1406E2FD0(screen);
    Screen* owner = screen;
    if (screen->panel)
    {
        Factory* factory = GetFactory_14072B670();
        factory->methods->Destroy(factory, screen->panel);
        screen->panel = nullptr;
    }

    Factory* factory = GetFactory_14072B670();
    screen->panel = factory->methods->Create(factory, name, nullptr, &owner, nullptr, nullptr);
    Panel* panel = screen->panel;
    if (panel)
    {
        int w, h;
        PanelSystem* panels = g_Panels_14D40B358;
        auto methods = panels->methods;
        methods->GetSize(panels, panel->methods->Handle(panel), &w, &h);
        panels = g_Panels_14D40B358;
        methods = panels->methods;
        methods->GetBounds(panels, panel->methods->Handle(panel), &screen->width, &screen->height);
        panel->methods->SetScheme(panel, "HudScriptedScheme");
        panel->methods->SetVisible(panel, true);
        panel->methods->InvalidateLayout(panel, false, true);
    }
    else
    {
        screen->width = 0;
        screen->height = 0;
    }
}
