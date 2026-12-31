#include "tier0/pointer_bits.h"
#include "game/client/entity_handle_lookup.h"

namespace
{
struct WeaponSounds
{
    byte reserved[0x38b4];
    u32 current;
    const char* sound;
    u32 emitter;
};

extern "C" void FadeOutSound_1409A7700(void*, const char*);
extern "C" void Release_1406207F0(void*);
}

// @decomp va=0x140a4a370 size=148 status=cleaned symbol=Weapon_ClearSound_140A4A370 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ClearSound_140A4A370(WeaponSounds* weapon)
{
    const u32 handle = weapon->emitter;
    if (handle == ~0u)
    {
        weapon->current = ~0u;
        return;
    }

    const auto& entry = ClientHandles::g_ClientEntList_141F33F58[static_cast<u16>(handle)];
    if (entry.serial == handle >> 16)
    {
        void* entity = PointerOps::ThroughCarry(entry.entity);
        if (entity)
        {
            const char* sound = weapon->sound;
            if (sound && *sound)
            {
                FadeOutSound_1409A7700(entity, sound);
                weapon->sound = nullptr;
            }
            Release_1406207F0(entity);
            weapon->emitter = ~0u;
        }
    }
    weapon->current = ~0u;
}
