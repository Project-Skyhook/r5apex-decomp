// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqwc_handle_setters.cpp ---
namespace src_m0 {
// Server networked entity handle field setters.

namespace
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;

struct Entity { void* table; u32 handle; };
struct Entry { Entity* entity; u32 serial; u8 reserved[36]; };
extern "C" Entry g_Entries_14241F1A8[];

template<size_t IndexOffset>
static FORCEINLINE void Assign(u8* self, Entity* value)
{
    u32* field = reinterpret_cast<u32*>(self + IndexOffset);
    u32 handle = *field;
    Entity* current;
    if (handle != 0xffffffff)
    {
        Entry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == (handle >> 16))
            current = entry.entity;
        else
            current = nullptr;
    }
    else
        current = nullptr;
    if (current != value)
    {
        int index = *reinterpret_cast<u16*>(self + 0x58);
        if ((short)index != -1)
            _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
        if (value)
        {
            *field = value->handle;
            return;
        }
        *field = 0xffffffff;
    }
}
}

// @decomp va=0x141038200 symbol=SetCombatHandle_141038200 status=cleaned name=SetCombatHandle_1038200 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetCombatHandle_141038200(u8* self, Entity* value)
{
    Assign<0x6664>(self, value);
}

// @decomp va=0x14101f280 symbol=SetCombatHandle_14101F280 status=cleaned name=SetCombatHandle_101F280 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetCombatHandle_14101F280(u8* self, Entity* value)
{
    Assign<0x1588>(self, value);
}
} // namespace src_m0

// --- Merged from zqwc_show_data.cpp ---
namespace src_m1 {
// Shared UI: FullscreenViewport panel display helper with KeyValues data.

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
} // namespace src_m1
