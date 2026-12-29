#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

struct CEntInfo
{
    class CBaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u8 pad_0C[0x24];
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];

struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;

struct CHandle
{
    u32 m_Index;

    FORCEINLINE CBaseEntity* Get() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        const CEntInfo& info = g_EntInfoList_14241F1A8[m_Index & 0xFFFFu];
        if (info.m_SerialNumber != (m_Index >> 16))
            return nullptr;
        return info.m_pEntity;
    }
};

class CBaseEntity
{
public:
    u8 pad_00[0x58];
    s16 m_nEdictIndex;            // 0x58
    u8 pad_5A[0x1D6];
    u32 m_iEFlags;                // 0x230
    u8 pad_234[0xC4];
    s32 m_field_2F8;              // 0x2F8
    s32 m_field_2FC;              // 0x2FC
    u8 pad_300[0x10];
    CHandle m_hMoveParent;        // 0x310
    u8 pad_314[0x13C];
    Vector m_vecAbsOrigin;        // 0x450

    FORCEINLINE bool IsPlayer()
    {
        using Fn = bool (*)(CBaseEntity*);
        return (*reinterpret_cast<Fn**>(this))[744 / 8](this);
    }

    FORCEINLINE void MarkNetworkDirty()
    {
        s16* pIdx = &m_nEdictIndex;
        if (*pIdx != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[*pIdx], 0x200);
    }

    template <typename T>
    FORCEINLINE void SetNetworked(T& field, T value)
    {
        T* pField = &field;
        MarkNetworkDirty();
        *pField = value;
    }
};

class CPlayer : public CBaseEntity
{
public:
    u8 pad_45C[0x7B60 - 0x45C];
    s32 m_freefallState;                // 0x7B60
    u8 pad_7B64[0x14];
    float m_skydiveDiveAngle;           // 0x7B78
    u8 pad_7B7C[0x04];
    float m_skydiveSpeed;               // 0x7B80
    float m_skydiveStrafeAngle;         // 0x7B84
    u8 pad_7B88[0x10];
    float m_skydivePlayerPitch;         // 0x7B98
    float m_skydivePlayerYaw;           // 0x7B9C
    bool m_skydiveFollowing;            // 0x7BA0
    u8 pad_7BA1[0x03];
    float m_skydiveUnfollowVelocity[3]; // 0x7BA4
};

extern "C" void AngleVectors_14042C150(const QAngle* angles, Vector* forward);
extern "C" void Sub_140B468C0(CPlayer* self);
extern "C" void Sub_140BE1E40(CPlayer* self);
extern "C" void CPlayer_DuckImmediate_140BFA0D0(CPlayer* self);
extern "C" void PutEntityInSafeSpot_140C6FF30(CPlayer* self, u32 a2, u32 a3, const Vector* start, const Vector* end);
extern "C" void SetParent_140CE6680(CPlayer* self, CBaseEntity* parent, s32 attachment, s32 a4);
extern "C" void CalcAbsolutePosition_140D00790(CBaseEntity* ent);

// @decomp va=0x140bfe3e0 symbol=CPlayer_Skydive_StopFollowing_140BFE3E0 status=cleaned name=CPlayer::Skydive_StopFollowing subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_Skydive_StopFollowing_140BFE3E0(CPlayer* self)
{
    if (!self->m_freefallState || !self->m_skydiveFollowing)
        return;

    Sub_140B468C0(self);

    CPlayer* parent = static_cast<CPlayer*>(self->m_hMoveParent.Get());
    if (!parent || !parent->IsPlayer())
        parent = nullptr;

    if (parent)
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);
        if (u8(parent->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(parent);

        CPlayer_DuckImmediate_140BFA0D0(self);
        Sub_140BE1E40(self);
        PutEntityInSafeSpot_140C6FF30(self, 0, 0, &parent->m_vecAbsOrigin, &self->m_vecAbsOrigin);

        self->MarkNetworkDirty();
        self->m_skydiveDiveAngle = parent->m_skydiveDiveAngle;

        self->MarkNetworkDirty();
        self->m_skydiveSpeed = parent->m_skydiveSpeed;

        self->MarkNetworkDirty();
        self->m_skydiveStrafeAngle = parent->m_skydiveStrafeAngle;

        self->MarkNetworkDirty();
        self->m_skydivePlayerPitch = parent->m_skydivePlayerPitch;

        self->MarkNetworkDirty();
        self->m_skydivePlayerYaw = parent->m_skydivePlayerYaw;
    }
    else
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);

        CPlayer_DuckImmediate_140BFA0D0(self);
        Sub_140BE1E40(self);
        PutEntityInSafeSpot_140C6FF30(self, 0, 0, &self->m_vecAbsOrigin, &self->m_vecAbsOrigin);
    }

    SetParent_140CE6680(self, nullptr, 0, self->m_field_2F8 ? 0 : self->m_field_2FC);

    self->SetNetworked(self->m_skydiveFollowing, false);

    Vector dir;
    QAngle angles;
    angles.x = self->m_skydivePlayerPitch;
    angles.y = self->m_skydivePlayerYaw;
    angles.z = 0.0f;

    AngleVectors_14042C150(&angles, &dir);

    float speed = self->m_skydiveSpeed;
    float vx = dir.x * speed;
    float vy = dir.y * speed;
    float vz = dir.z * speed;

    self->MarkNetworkDirty();
    self->m_skydiveUnfollowVelocity[0] = vx;
    self->m_skydiveUnfollowVelocity[1] = vy;
    self->m_skydiveUnfollowVelocity[2] = vz;
}
