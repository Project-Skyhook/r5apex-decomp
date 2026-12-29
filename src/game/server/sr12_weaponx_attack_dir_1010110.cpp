// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

struct Vec3
{
    float x;
    float y;
    float z;
};

struct CEntInfo
{
    void* m_pEntity;
    s32 m_SerialNumber;
    s32 pad_0C;
    u8 pad_10[0x20];
};

struct CBaseHandle
{
    u32 m_Index;

    bool IsValid() const { return m_Index != 0xFFFFFFFFu; }
    u32 GetEntryIndex() const { return m_Index & 0xFFFFu; }
    s32 GetSerialNumber() const { return static_cast<s32>(m_Index >> 16); }

    void* Get() const;
};

extern "C" CEntInfo g_pEntityList_14241F1A8[];
extern "C" Vec3 g_VecZero_167215060;

extern "C" void sub_140BF4FC0(void* player, Vec3* outAngles);
extern "C" void sub_14042C150(const Vec3* angles, Vec3* outFwd);
extern "C" void sub_1408DDB70(const char* fmt, ...);

inline void* CBaseHandle::Get() const
{
    if (!IsValid())
        return nullptr;
    CEntInfo* info = &g_pEntityList_14241F1A8[GetEntryIndex()];
    if (info->m_SerialNumber != GetSerialNumber())
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x141010110 symbol=CWeaponX_GetAttackDirection_141010110 status=cleaned name=CWeaponX::GetAttackDirection subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3* CWeaponX_GetAttackDirection_141010110(u8* self, Vec3* out)
{
    using IsPlayerFn = bool (*)(u8*);
    u8* owner = static_cast<u8*>(reinterpret_cast<CBaseHandle*>(self + 0x11F0)->Get());
    if (owner && (*reinterpret_cast<IsPlayerFn**>(owner))[0x2E8 / 8](owner))
    {
        Vec3 ang, fwd;
        sub_140BF4FC0(owner, &ang);
        sub_14042C150(&ang, &fwd);
        *out = fwd;
    }
    else
    {
        sub_1408DDB70("This only works on player owned weapons");
        *out = g_VecZero_167215060;
    }
    return out;
}
