#include "tier0/pointer_bits.h"
#include "game/server/weapon_clip_network.h"

namespace
{
struct SettingsEntity
{
    byte pad00[0x58];
    s16 index;
    byte pad5a[0xb48 - 0x5a];
    void* settings;
};

extern "C" void* ResolveSettings_140FB3590(const char*);
extern "C" void DevWarning_8ddb70(const char*, ...);
}

// @decomp va=0x141035f90 symbol=SetPlayerSettingsAsset_141035F90 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetPlayerSettingsAsset_141035F90(SettingsEntity* self, const char* name)
{
    void* settings = ResolveSettings_140FB3590(name);
    void* current = self->settings;
    if (current != settings)
    {
        NetworkScript::MarkNetworkChange(reinterpret_cast<const u8*>(&self->index));
        self->settings = settings;
        current = settings;
    }
    _ReadWriteBarrier();
    if (!current)
    {
        DevWarning_8ddb70("\"%s\" is not a valid player settings asset", PointerOps::ThroughCarry(name));
    }
}
