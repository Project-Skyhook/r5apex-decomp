#include "tier0/platform.h"

namespace ServerWeaponVariants
{
struct KeyValues
{
    u8 reserved[0x28];
    s8 m_iDataType;
};
struct WeaponInfo
{
    u8 reserved[0x4578];
    KeyValues* m_pKeyValues;
};
struct Weapon
{
    u8 reserved[0x15a8];
    WeaponInfo* m_pWeaponInfo;
};

extern KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern int GetInt_1404748F0(KeyValues*, const char*, int);
extern float GetFloat_140474A20(KeyValues*, const char*, float);
extern void RaiseError_1408DDB70(const char*, ...);
}
using namespace ServerWeaponVariants;

// @decomp va=0x141013960 symbol=CWeaponX_GetWeaponInfoFileKeyFieldAsset_141013960 status=cleaned name=sub_141013960 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE const char** CWeaponX_GetWeaponInfoFileKeyFieldAsset_141013960(
    Weapon* self,
    const char** pOutAsset,
    const char* pszKeyName)
{
    WeaponInfo* info = self->m_pWeaponInfo;
    KeyValues* kv = FindKey_1404744E0(info->m_pKeyValues, pszKeyName, false);
    if (kv)
    {
        switch (kv->m_iDataType)
        {
        case 1:
            *pOutAsset = GetString_140474AE0(kv, NULL, "");
            return pOutAsset;
        case 2:
            GetInt_1404748F0(kv, NULL, 0);
            RaiseError_1408DDB70("%s called with \"%s\" which is not a string.\n", "CWeaponX::GetWeaponInfoFileKeyFieldAsset", pszKeyName);
            break;
        case 3:
            GetFloat_140474A20(kv, NULL, 0.0f);
            RaiseError_1408DDB70("%s called with \"%s\" which is not a string.\n", "CWeaponX::GetWeaponInfoFileKeyFieldAsset", pszKeyName);
            break;
        default:
            break;
        }
    }
    *pOutAsset = "";
    return pOutAsset;
}
