// Client entities: sets the weapon name index on a C_PropSurvival prop.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct SurvivalProp
{
    byte pad[0x1310];
    u16 weaponName;
    int attachmentMask;
    u16 weaponIndex;
};

struct StringTable
{
    struct Methods
    {
        void* reserved[9];
        unsigned int (*FindStringIndex)(StringTable*, const char*);
    }* methods;
};

extern "C" const u16 g_InvalidWeaponIndex;
extern "C" StringTable* g_WeaponNameTable;
extern "C" const u16* FindWeapon_1408E3B70(const char*);
extern "C" void ClientScriptError_1408DDB70(const char*, ...);
}

// @decomp va=0x140883a40 symbol=SurvivalProp_SetWeaponName status=cleaned name=C_PropSurvival::SetWeaponName subsys=client_entities
extern "C" DECOMP_NOINLINE void SurvivalProp_SetWeaponName(SurvivalProp* prop, const char* name)
{
    if (!name || !*name)
    {
        ClientScriptError_1408DDB70("Tried to set survival prop name to an empty string!");
        return;
    }

    prop->attachmentMask = 0;
    prop->weaponName = 255;
    prop->weaponIndex = g_InvalidWeaponIndex;
    unsigned int index = g_WeaponNameTable->methods->FindStringIndex(g_WeaponNameTable, name);
    if (index == 0xffff)
    {
        ClientScriptError_1408DDB70("Client script tried to survival prop to weapon name %s, which was not precached on the server. Make sure it is precached (PrecacheWeapon()) on the server.", name);
        return;
    }
    prop->weaponName = static_cast<u16>(index);
    if (const u16* weaponIndex = FindWeapon_1408E3B70(name))
        prop->weaponIndex = *weaponIndex;
}
