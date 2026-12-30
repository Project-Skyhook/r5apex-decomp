#include "tier0/platform.h"

namespace
{
struct RuiState
{
    u32 handle;
};

struct RuiInstance;
struct RuiSlot
{
    RuiInstance* instance;
    byte reserved[0x20];
};

struct RuiLookup
{
    RuiInstance* instance;
    u64 flags;
};

extern "C" bool EnsureRui_140937EF0(RuiState*, void*);
extern "C" RuiSlot g_RuiSlots_1646E4688[];
extern "C" void* (*g_RuiFindField_14D4109F0)(RuiLookup*, const char*, void*, byte);
extern "C" const char* g_RuiFieldNames_14131A9D0[];
}

// @decomp va=0x1409388b0 symbol=RuiSetNamedBool_1409388B0 status=cleaned name=RuiSetNamedBool subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiSetNamedBool_1409388B0(RuiState* state, void* panel, int index, bool value)
{
    if (!g_RuiFieldNames_14131A9D0[index] || !EnsureRui_140937EF0(state, panel))
        return;
    const u32 handle = state->handle;
    if (handle == 0xffffffff)
        return;
    RuiInstance* instance = g_RuiSlots_1646E4688[handle & 0xfff].instance;
    if (!instance)
        return;
    RuiLookup lookup = {instance};
    void* field = g_RuiFindField_14D4109F0(&lookup, g_RuiFieldNames_14131A9D0[index], nullptr, 3);
    if (field)
        *static_cast<int*>(field) = value;
}
