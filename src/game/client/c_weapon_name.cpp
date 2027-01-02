#include "tier0/platform.h"

namespace
{
struct Entity
{
    byte pad00[0x12f8];
    u16 weaponName;
    u16 previousWeaponName;
    byte pad12fc[4];
    u16 weaponId;
};
struct StringTable
{
    struct Methods
    {
        void* reserved[10];
        const char* (*GetString)(StringTable*, int);
    }* methods;
};
extern "C" StringTable* g_NameTable_14D415010;
extern "C" u16 g_DefaultWeaponId_14286B4D8;
extern "C" void BaseWeaponEntityUpdate_1405F5FC0(Entity*, int updateType, float, float);
extern "C" void* FindWeaponInfo_1408E3B70(const char* name);

static FORCEINLINE const char* LookupWeaponName(u32 index)
{
    if (index == 0xffff || index == 0xff)
        return "";
    return g_NameTable_14D415010->methods->GetString(g_NameTable_14D415010, index);
}
}

// @decomp va=0x140693ca0 symbol=SyncWeaponName_140693CA0 status=cleaned name=SyncWeaponName subsys=client_entities
extern "C" void SyncWeaponName_140693CA0(Entity* self, int updateType, float oldTime, float newTime)
{
    BaseWeaponEntityUpdate_1405F5FC0(self, updateType, oldTime, newTime);
    const u16 name = self->weaponName;
    if (name == self->previousWeaponName)
        return;
    self->weaponId = g_DefaultWeaponId_14286B4D8;
    const u16 invalid = 0xff;
    if (name == invalid)
        return;
    const char* text = LookupWeaponName(name);
    auto* result = static_cast<const u16*>(FindWeaponInfo_1408E3B70(text));
    if (result)
        self->weaponId = *result;
}
