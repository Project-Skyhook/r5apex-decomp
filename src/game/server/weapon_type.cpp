#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct StringTable
{
    struct Methods
    {
        void* pad[3];
        int (*Count)(StringTable*);
        void* pad2[4];
        int (*AddString)(StringTable*, bool, const char*, int, const void*);
        int (*FindStringIndex)(StringTable*, const char*);
    }* methods;
};

struct NetworkState
{
    byte pad[0x78];
    short* flags;
};

struct Weapon
{
    byte pad[0x58];
    short index;
    byte pad2[0x1590 - 0x5a];
    int type;
    template<bool firstLookup> void SetType(int value);
};

extern "C" NetworkState* g_State_14D4EC368;
extern "C" StringTable* g_WeaponTable_14D4EC3A0;
extern "C" bool g_Precaching_14D4E6F1B;
extern "C" int* g_Settings_14231B898;
extern "C" void Error_1408DDB70(const char*, ...);

template<bool firstLookup>
FORCEINLINE void Weapon::SetType(int value)
{
    if (type != value)
    {

        if (firstLookup)
        {
            u32 id = _mm_cvtsi128_si32(_mm_cvtsi32_si128(u16(index)));

            if (s16(id) != -1)
            {
                short* flags = g_State_14D4EC368->flags;
                _InterlockedOr16(flags + 32 + s16(id), 0x200);
            }
        }
        else if (index != -1)
        {
            _InterlockedOr16(g_State_14D4EC368->flags + 32 + index, 0x200);
        }

        type = value;
    }
}

}

// @decomp va=0x140ffb010 size=321 symbol=SetWeaponType_140FFB010 status=cleaned name=SetWeaponType subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponType_140FFB010(Weapon* weapon, const char* name)
{
    weapon->SetType<true>(g_WeaponTable_14D4EC3A0->methods->FindStringIndex(g_WeaponTable_14D4EC3A0, name));
    if (weapon->type == 0xffff)
    {
        if (!g_Precaching_14D4E6F1B && g_Settings_14231B898[0x6c / 4])
            Error_1408DDB70("Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load", name, "PrecacheWeapon", name);
        if (g_WeaponTable_14D4EC3A0->methods->Count(g_WeaponTable_14D4EC3A0) >= 255)
            Error_1408DDB70("Too many weapon types trying to precache %s. Current max types: %i\n", name, 255);
        weapon->SetType<false>(g_WeaponTable_14D4EC3A0->methods->AddString(g_WeaponTable_14D4EC3A0, true, name, -1, nullptr));
        if (weapon->type == 0xffff)
            Error_1408DDB70("Add string failed for %s. Max weapon types: %i", name, 255);
    }
}
