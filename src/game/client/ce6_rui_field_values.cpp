#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RuiField_SetString, RuiField_SetFloat, RuiField_SetInt, and 1 more.
// ---------------------------------------------------------------------------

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
extern "C" void SetString_14071C3C0(void*, const char*);

template<class Value, byte Type>
static FORCEINLINE Value* FindField(RuiState* state, void* panel, const char* name)
{
    if (!EnsureRui_140937EF0(state, panel))
        return nullptr;
    const u32 handle = state->handle;
    if (handle == 0xffffffff)
        return nullptr;
    RuiInstance* instance = g_RuiSlots_1646E4688[handle & 0xfff].instance;
    if (!instance)
        return nullptr;

    RuiLookup lookup = {instance};
    return static_cast<Value*>(g_RuiFindField_14D4109F0(&lookup, name, nullptr, Type));
}
}

// @decomp va=0x1409386a0 symbol=RuiField_SetString status=cleaned name=RuiField_SetString subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiField_SetString(RuiState* state, void* panel, const char* name, const char* value)
{
    if (void* field = FindField<void, 1>(state, panel, name))
        SetString_14071C3C0(field, value);
}

// @decomp va=0x140938730 symbol=RuiField_SetFloat status=cleaned name=RuiField_SetFloat subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiField_SetFloat(RuiState* state, void* panel, const char* name, float value)
{
    if (float* field = FindField<float, 5>(state, panel, name))
        *field = value;
}

// @decomp va=0x1409387b0 symbol=RuiField_SetInt status=cleaned name=RuiField_SetInt subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiField_SetInt(RuiState* state, void* panel, const char* name, int value)
{
    if (int* field = FindField<int, 4>(state, panel, name))
        *field = value;
}

// @decomp va=0x140938830 symbol=RuiField_SetBool status=cleaned name=RuiField_SetBool subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiField_SetBool(RuiState* state, void* panel, const char* name, bool value)
{
    if (bool* field = FindField<bool, 3>(state, panel, name))
        *field = value;
}
