// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client player script bindings: player state tests, names, flags, and prediction view origin.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

namespace PlayerHandle
{
using Entity = u8;
struct Entry { Entity* entity; u32 serial; u8 reserved[20]; };
struct Handle { union { u32 raw; struct { u16 index, serial; }; }; };
extern Entry g_entries_141F33F58[];
extern Handle g_handle_141732B04;
extern void* g_state_14D4D9700;
extern void* g_state_14D4752A0;
extern const char* g_names_141319D50[];
extern const char g_empty_141324120[];
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);

struct Vector { float x, y, z; };
extern "C" void UpdateOrigin_14061F270(Entity*, const Vector*);

static FORCEINLINE Entity* CurrentPlayer()
{
    u32 raw = g_handle_141732B04.raw;
    if (raw != 0xffffffff)
    {
        Entry& slot = g_entries_141F33F58[u16(raw)];
        if (slot.serial == static_cast<volatile u16&>(g_handle_141732B04.serial))
            return slot.entity;
    }
    return nullptr;
}

}

using namespace PlayerHandle;

// @decomp va=0x1407a8430 symbol=Script_TestPlayerState_7A8430 status=cleaned name=Script_TestPlayerState_7A8430 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_TestPlayerState_7A8430(VM* vm)
{
    Entity* player = CurrentPlayer();
    int result = player ? *reinterpret_cast<int*>(player + 0x2600) == 1 : 0;
    SQ_PushBool_141061CD0(vm, result);
    return Finish(vm, 1);
}

// @decomp va=0x1407a84c0 symbol=Script_TestPlayerState_7A84C0 status=cleaned name=Script_TestPlayerState_7A84C0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_TestPlayerState_7A84C0(VM* vm)
{
    Entity* player = CurrentPlayer();
    int result = player ? *reinterpret_cast<int*>(player + 0x2600) != 0 : 0;
    SQ_PushBool_141061CD0(vm, result);
    return Finish(vm, 1);
}

// @decomp va=0x1407aa780 symbol=Script_GetPlayerStateName_7AA780 status=cleaned name=Script_GetPlayerStateName subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_GetPlayerStateName_7AA780(VM* vm)
{
    Entity* player = CurrentPlayer();
    const char* name = player ? g_names_141319D50[player[0x2219]] : g_empty_141324120;
    SQ_PushString_141061A50(vm, name, -1);
    return Finish(vm, 1);
}

// @decomp va=0x1407ab130 symbol=Script_GetPlayerFlag_7AB130 status=cleaned name=Script_GetPlayerFlag subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_GetPlayerFlag_7AB130(VM* vm)
{
    Entity* player = CurrentPlayer();
    bool flag = player ? *reinterpret_cast<bool*>(player + 0x21a0) : false;
    SQ_PushBool_141061CD0(vm, flag);
    return Finish(vm, 1);
}

// @decomp va=0x1407ac650 symbol=Script_HasPlayerContext_7AC650 status=cleaned name=Script_HasPlayerContext subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_HasPlayerContext_7AC650(VM* vm)
{
    SQ_PushBool_141061CD0(vm, g_state_14D4D9700 && g_state_14D4752A0 && CurrentPlayer());
    return Finish(vm, 1);
}

// @decomp va=0x14071b770 symbol=Prediction_SetViewOrigin_71B770 status=cleaned name=CPrediction::SetViewOrigin subsys=client_entities
extern "C" DECOMP_NOINLINE void Prediction_SetViewOrigin_71B770(void*, const Vector* origin)
{
    Entity* player = CurrentPlayer();
    if (!player)
        return;
    UpdateOrigin_14061F270(player, origin);
    // Each position sample starts with a four-byte header followed by XYZ.
    u8* nextSample = *reinterpret_cast<u8**>(player + 0xe8);
    Vector* next = reinterpret_cast<Vector*>(nextSample + 4);
    next->x = origin->x;
    next->y = origin->y;
    next->z = origin->z;
    u8* prevSample = *reinterpret_cast<u8**>(player + 0xe0);
    Vector* prev = reinterpret_cast<Vector*>(prevSample + 4);
    prev->x = origin->x;
    prev->y = origin->y;
    prev->z = origin->z;
}
