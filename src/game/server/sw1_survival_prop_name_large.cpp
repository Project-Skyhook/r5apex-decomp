// Server set survival prop name.
#include "tier0/platform.h"
#include <intrin.h>

namespace SurvivalProps
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
extern "C" void Warn_1408DDB70(const char*, ...);

static FORCEINLINE bool NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
    {
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
        return true;
    }
    return false;
}

struct WeaponNames
{
    struct Methods
    {
        void* slots[3];
        int (*Count)(WeaponNames*);
        void* reserved[4];
        int (*Add)(WeaponNames*, bool, const char*, int, const void*);
        int (*Find)(WeaponNames*, const char*);
    }* methods;
};

extern "C" void Initialize_140C11040(u8*);
extern "C" const u16* WeaponInfo_140C72F60(const char*);
extern "C" WeaponNames* g_Names_14D4EC3A0;
extern "C" bool g_Precaching_14D4E6F1B;
extern "C" byte* g_Strict_14231B898;
}
using namespace SurvivalProps;

// @decomp va=0x140c0fc70 symbol=SetSurvivalPropName_140C0FC70 status=cleaned name=SetSurvivalPropName subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetSurvivalPropName_140C0FC70(u8* prop, const char* name)
{
    if (!name || !*name)
    {
        Warn_1408DDB70("Tried to set survival prop name to an empty string!");
        return;
    }

    Initialize_140C11040(prop);
    int index = g_Names_14D4EC3A0->methods->Find(g_Names_14D4EC3A0, name);
    if (index == 0xffff)
    {
        if (!g_Precaching_14D4E6F1B && *reinterpret_cast<int*>(g_Strict_14231B898 + 0x6c))
            Warn_1408DDB70("Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                           name, "PrecacheWeapon", name);
        if (g_Names_14D4EC3A0->methods->Count(g_Names_14D4EC3A0) >= 255)
        {
            Warn_1408DDB70("Too many weapon types trying to precache %s for prop survival. Current max types: %i\n", name, 255);
            return;
        }
        index = g_Names_14D4EC3A0->methods->Add(g_Names_14D4EC3A0, true, name, -1, nullptr);
        if (index == 0xffff)
        {
            Warn_1408DDB70("Add string for prop survival failed for %s. Max weapon types: %i", name, 255);
            return;
        }
    }
    int& current = *reinterpret_cast<int*>(prop + 0x11fc);
    if (current != index)
    {
        NetworkStateChanged(prop);
        current = index;
    }
    if (const u16* info = WeaponInfo_140C72F60(name))
        *reinterpret_cast<u16*>(prop + 0x1204) = *info;
}
