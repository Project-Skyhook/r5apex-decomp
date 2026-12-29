// Shared UI: FullscreenViewport panel display helper with KeyValues data.
// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Key;
struct Panel
{
    struct Table
    {
        void* reserved[2];
        void (*SetData)(Panel*, Key*);
    }* table;
};
struct Viewport
{
    struct Table
    {
        void* reserved;
        void (*ShowPanel)(Viewport*, Panel*, bool);
        void (*ShowByName)(Viewport*, const char*, bool);
        void (*ShowWithData)(Viewport*, const char*, bool, Key*, bool);
        void* pad;
        Panel* (*FindPanel)(Viewport*, const char*);
    }* table;
};
struct KeySystem
{
    struct Methods
    {
        void* pad[2];
        void (*Free)(KeySystem*, Key*);
    }* methods;
};
extern "C" KeySystem g_Keys_141F105C0;
extern "C" Viewport* g_Fullscreen_1693EF490;
extern "C" Viewport* g_Viewport_1693EF480;
extern "C" void DestroyKey_140473210(Key*);
}

// @decomp va=0x140a6c6e0 symbol=ShowPanelWithData_140A6C6E0 status=cleaned name=FullscreenViewport::ShowPanelWithData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ShowPanelWithData_140A6C6E0(Viewport* self, const char* name, bool show, Key* data, bool release)
{
    if (!data)
    {
        self->table->ShowByName(self, name, show);
        return;
    }
    byte* base = reinterpret_cast<byte*>(self) - 0x2d0;
    u64 address;
    _addcarry_u64(0, uintptr_t(self), 0, &address);
    Viewport* view = reinterpret_cast<Viewport*>(address);
    if (!base)
        view = nullptr;
    if (view != g_Fullscreen_1693EF490)
        g_Fullscreen_1693EF490->table->ShowWithData(g_Fullscreen_1693EF490, name, show, data, false);

    if (Panel* panel = self->table->FindPanel(self, name))
    {
        panel->table->SetData(panel, data);
        g_Viewport_1693EF480->table->ShowPanel(g_Viewport_1693EF480, panel, show);
    }
    if (release)
    {
        DestroyKey_140473210(data);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, data);
    }
}
