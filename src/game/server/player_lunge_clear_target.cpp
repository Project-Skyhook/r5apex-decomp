// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct CEntInfo
{
    void* m_pEntity;
    u32 m_SerialNumber;
    u8 pad_0C[0x30 - 0x0C];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x78];
    volatile short* m_pEdictFlags;
};

struct CPlayer;

extern "C" CEntInfo g_Entities_14241F1A8[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" Vector g_zero_167215060;

struct CPlayer
{
    u8 pad_00[0x58];
    s16 m_NetworkStateIndex; // +0x58
    u8 pad_5A[0x6EF8 - 0x5A];
    u32 m_lungeTargetEntity;                         // +0x6EF8
    bool m_isLungingToPosition;                      // +0x6EFC
    u8 pad_6EFD[3];
    Vector m_lungeTargetPosition;                    // +0x6F00
    Vector m_lungeStartPositionOffset;               // +0x6F0C
    Vector m_lungeStartPositionOffsetNotLagComp;     // +0x6F18
    Vector m_lungeEndPositionOffset;                 // +0x6F24
    float m_lungeStartTime;                          // +0x6F30
    float m_lungeEndTime;                            // +0x6F34
    bool m_lungeCanFly;                              // +0x6F38
    bool m_lungeLockPitch;                           // +0x6F39
    u8 pad_6F3A[2];
    float m_lungeStartPitch;                         // +0x6F3C
    float m_lungeSmoothTime;                         // +0x6F40
    float m_lungeMaxTime;                            // +0x6F44
    float m_lungeMaxEndSpeed;                        // +0x6F48

    FORCEINLINE void NetworkStateChanged()
    {
        s16 idx = m_NetworkStateIndex;
        if (idx != -1)
            _InterlockedOr16(gpGlobals_14D4EC368->m_pEdictFlags + idx + 0x20, 0x200);
    }

    FORCEINLINE void SetBool(bool& dst, bool val)
    {
        if (dst != val)
        {
            NetworkStateChanged();
            dst = val;
        }
    }

    FORCEINLINE void SetFloat(float& dst, float val)
    {
        if (dst != val)
        {
            NetworkStateChanged();
            dst = val;
        }
    }

    FORCEINLINE void SetVector(Vector& dst, const Vector& val)
    {
        float x = val.x;
        float z = val.z;
        float y = val.y;
        if (x != dst.x || y != dst.y || z != dst.z)
        {
            NetworkStateChanged();
            dst.x = x;
            dst.y = y;
            dst.z = z;
        }
    }
};

static FORCEINLINE void* ResolveHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CEntInfo& info = g_Entities_14241F1A8[static_cast<u16>(handle)];
    if (info.m_SerialNumber != (handle >> 16))
        return nullptr;
    return info.m_pEntity;
}

} // namespace

// @decomp va=0x140bf3f80 symbol=CPlayer__Lunge_ClearTarget_140BF3F80 status=cleaned name=CPlayer::Lunge_ClearTarget subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer__Lunge_ClearTarget_140BF3F80(CPlayer* self)
{
    if (ResolveHandle(self->m_lungeTargetEntity) != nullptr)
    {
        self->NetworkStateChanged();
        self->m_lungeTargetEntity = 0xFFFFFFFFu;
    }

    self->SetBool(self->m_isLungingToPosition, false);
    float tx = g_zero_167215060.x, ty = g_zero_167215060.y, tz = g_zero_167215060.z;
    if (tx != self->m_lungeTargetPosition.x || ty != self->m_lungeTargetPosition.y || tz != self->m_lungeTargetPosition.z)
    {
        self->NetworkStateChanged();
        self->m_lungeTargetPosition.x = tx;
        self->m_lungeTargetPosition.y = ty;
        self->m_lungeTargetPosition.z = tz;
    }
    self->SetVector(self->m_lungeStartPositionOffset, g_zero_167215060);

    // Keep the local offset in sync without marking another network field dirty.
    self->m_lungeStartPositionOffsetNotLagComp.x = g_zero_167215060.x;
    self->m_lungeStartPositionOffsetNotLagComp.y = g_zero_167215060.y;
    _mm_store_ss(&self->m_lungeStartPositionOffsetNotLagComp.z, _mm_load_ss(&g_zero_167215060.z));

    Vector& end = self->m_lungeEndPositionOffset;
    const float x = g_zero_167215060.x;
    const float y = _mm_cvtss_f32(_mm_load_ss(&g_zero_167215060.y));
    const float z = g_zero_167215060.z;
    if (x != end.x || y != end.y || z != end.z)
    {
        self->NetworkStateChanged();
        end.x = x;
        end.y = y;
        end.z = z;
    }
    self->SetFloat(self->m_lungeStartTime, 0.0f);
    self->SetFloat(self->m_lungeEndTime, -1.0f);
    self->SetBool(self->m_lungeCanFly, false);
    self->SetBool(self->m_lungeLockPitch, false);
    self->SetFloat(self->m_lungeStartPitch, 0.0f);
    self->SetFloat(self->m_lungeSmoothTime, 0.5f);
    self->SetFloat(self->m_lungeMaxTime, -1.0f);
    self->SetFloat(self->m_lungeMaxEndSpeed, 0.0f);
}
