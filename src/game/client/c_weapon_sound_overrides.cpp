#include "tier0/platform.h"

#include <string.h>

namespace
{
struct Attribute { u16 offset; byte reserved[30]; };
struct Group { u16 id, first, count, reserved; };
struct Override { u16 id; u16 reserved; u16 name; byte gap[10]; };
struct Settings
{
    byte pad[0x6e4];
    char pool[0xc00];
    byte values[0x2438 - 0x12e4];
    Group groups[32];
    Override overrides[512];
    unsigned groupCount;
};
struct Weapon { byte pad[0x16b8]; Settings* settings; };
extern "C" Attribute g_Attributes_164C68DB4[];
extern "C" void ClientWeapon_SetSoundScoped_140A4DE10(void*, const char*);
}

// @decomp va=0x1408ea320 symbol=ApplyWeaponSoundOverrides_1408EA320 status=cleaned name=ApplyWeaponSoundOverrides subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyWeaponSoundOverrides_1408EA320(Weapon* weapon, u16 key)
{
    Settings* settings = weapon->settings;
    const char* sound;
    memcpy(&sound, reinterpret_cast<const byte*>(settings) + 0x12e8 + g_Attributes_164C68DB4[key].offset, sizeof(sound));
    if (sound && *sound)
        ClientWeapon_SetSoundScoped_140A4DE10(weapon, sound);
    for (size_t i = 0; i < settings->groupCount; ++i)
    {
        Group& group = settings->groups[i];
        for (size_t j = 0; j < group.count; ++j)
        {
            Override& entry = settings->overrides[group.first + j];
            if (entry.id == key)
            {
                const char* name = settings->pool + entry.name;
                if (name && *name)
                    ClientWeapon_SetSoundScoped_140A4DE10(weapon, name);
            }
        }
    }
}
