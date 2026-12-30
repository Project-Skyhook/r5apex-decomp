#include "game/server/weapon_callback.h"
#include "game/server/entity_handle_cast.h"
#include "game/server/entity_slot_handle.h"

namespace
{
struct Setting { u8 pad[0x6c]; int disabled; };
using WeaponCallback::RandomStream;
using WeaponCallback::g_Random_14241D000;
extern "C" Setting* g_SoundSetting_1427D1BD8;
extern "C" bool IsActive_140FFD790(u8*);
extern "C" void EmitForOwner_14103F000(u8*, u8*, const char*);
extern "C" void EmitSound_14103EAB0(u8*, const char*);

static FORCEINLINE bool IsPlayer(u8* entity)
{
    using Query = bool (*)(u8*);
    return entity && (*reinterpret_cast<Query**>(entity))[0x2e8 / 8](entity);
}

extern "C" void StopForOwner_14103F8F0(u8*, u8*, const char*);
extern "C" void StopSound_14103F630(u8*, const char*);

template<void (*ForOwner)(u8*, u8*, const char*), void (*ForAll)(u8*, const char*)>
static FORCEINLINE void DispatchWeaponSound(u8* self, const char* name)
{
    auto& handle = *reinterpret_cast<ServerHandles::SlotHandle*>(self + 0x11f0);
    u8* owner = ServerHandles::ResolveEntity<u8>(handle.index);
    bool personal = false;
    if (IsPlayer(owner))
    {
        u8* player = handle.Resolve();
        personal = IsPlayer(player) && player[0x6106];
    }
    if (personal)
        ForOwner(self, owner, name);
    else
        ForAll(self, name);
}
}

// @decomp va=0x1410101c0 size=328 symbol=PlayWeaponSound_1410101C0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayWeaponSound_1410101C0(u8* self, const char* name)
{
    if (IsActive_140FFD790(self) || !*name || g_SoundSetting_1427D1BD8->disabled)
        return;

    RandomStream& rng = g_Random_14241D000;
    int seed = rng.methods->GetSeed(&rng);
    DispatchWeaponSound<EmitForOwner_14103F000, EmitSound_14103EAB0>(self, name);
    rng.methods->Seed(&rng, seed);
    rng.methods->RandomInt(&rng, 0, 1);
}

// @decomp va=0x141010ba0 size=302 symbol=StopWeaponSound_141010BA0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StopWeaponSound_141010BA0(u8* self, const char* name, bool stop)
{
    if (!*name)
        return;
    RandomStream& rng = g_Random_14241D000;
    int seed = rng.methods->GetSeed(&rng);
    if (stop)
    {
        DispatchWeaponSound<StopForOwner_14103F8F0, StopSound_14103F630>(self, name);
    }
    rng.methods->Seed(&rng, seed);
    rng.methods->RandomInt(&rng, 0, 1);
}
