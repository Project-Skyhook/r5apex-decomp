// @decomp-flags /d2SSAOptimizerCFG-
#include "game/client/entity_handle_lookup.h"

namespace
{
union LocalPlayerHandle
{
    u32 value;
    struct { u16 index, serial; } fields;
};

struct LocalPlayer
{
    byte reserved[0x2f44];
    u32 promptEntity;
};

struct Rope
{
    byte reserved[0xb40];
    u32 flags;
};

struct ConVar
{
    byte reserved[0x6c];
    int value;
};

extern "C" LocalPlayerHandle g_LocalPlayer_14172E9CC;
extern "C" ConVar* g_pConVar_1422C95A8;
extern "C" bool CheckEntity_1407D1F50(u8*);

static FORCEINLINE u8* ResolveLocalPlayer()
{
    u32 handle;
    _addcarry_u32(0, g_LocalPlayer_14172E9CC.value, 0, &handle);
    if (handle == ~0u)
        return nullptr;

    const auto& entry = ClientHandles::g_ClientEntList_141F33F58[u16(handle)];
    return entry.serial == static_cast<const volatile LocalPlayerHandle&>(g_LocalPlayer_14172E9CC).fields.serial ? entry.entity : nullptr;
}
}

// @decomp va=0x1406c46c0 symbol=RopeShouldDraw_1406C46C0 status=cleaned name=C_RopeKeyframe::vfunc_4 subsys=client_entities
extern "C" DECOMP_NOINLINE bool RopeShouldDraw_1406C46C0(Rope* __restrict self)
{
    if (!g_pConVar_1422C95A8->value)
        return false;
    if (!(self->flags & 8))
        return false;
    const bool forceDraw = (self->flags >> 10) & 1;
    if (forceDraw)
        return true;

    u8* player = ResolveLocalPlayer();
    if (player && CheckEntity_1407D1F50(player))
        return false;
    return true;
}

// @decomp va=0x1406e0df0 symbol=IsVehicleDriverNonlocal_1406E0DF0 status=cleaned name=C_PlayerVehicle::vfunc_150 subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsVehicleDriverNonlocal_1406E0DF0(u8* __restrict self)
{
    u8* local = ResolveLocalPlayer();
    u8* driver = ClientHandles::ResolveByIndex(*reinterpret_cast<const u32*>(self + 0x1304));
    return local != driver;
}

// A non-null target requires an active local player.
// @decomp va=0x14071be90 symbol=IsPromptEntity_14071BE90 status=cleaned name=IsPromptEntity subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsPromptEntity_14071BE90(void* target)
{
    auto* player = reinterpret_cast<LocalPlayer*>(ResolveLocalPlayer());
    if (target && target == ClientHandles::ResolveByIndex(player->promptEntity))
        return true;
    return false;
}
