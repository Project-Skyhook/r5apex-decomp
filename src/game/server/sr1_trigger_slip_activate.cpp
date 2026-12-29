// CTriggerSlip::Activate implementation.
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

extern "C" u8* sub_140B62720(u32 linkHandle);
extern "C" void sub_140B72A90(void* colProp, u32 solidFlags);
extern "C" void sub_140CFA810(void* self);
extern "C" void sub_140D00790(void* ent);
extern "C" void sub_140D649B0(void* self);
extern "C" void sub_140E271F0(void* self);

extern "C" u8 g_Global_14D4EBF4D[];
extern "C" u8 g_Global_14D4EC368[];
extern "C" u8 g_Global_163FEA524[];

struct CDirtyTable_TS
{
    u8 _pad0[0x40];
    s16 flags[1];
};

struct CGlobalVars_TS
{
    u8 _pad0[0x78];
    CDirtyTable_TS* m_pDirty;
};

struct CCollisionProperty_TS
{
    u8 _pad0[0x28];
    u32 m_usSolidFlags; // 0x28 (40)
};

struct CTriggerSlip_Act
{
    u8 _pad0[0x58];
    s16 m_nEdictIndex;         // 0x58
    u8 _pad5A[0x6E];
    u32 m_fEffects;            // 0xC8
    u8 _padCC[0x164];
    u32 m_iEFlags;             // 0x230
    u8 _pad234[0xF4];
    CCollisionProperty_TS m_Collision; // 0x328 (808)
    u8 _pad354[0xFC];
    Vector m_vecAbsOrigin;     // 0x450
    u8 _pad45C[0x158];
    u32 m_spawnflags;          // 0x5B4
    u8 _pad5B8[0x508];
    u32 m_firstChildEntityLink;// 0xAC0
    u8 _padAC4[0x1E4];
    u8 m_bClientSidePredicted; // 0xCA8
    u8 _padCA9[0x37];
    Vector m_vecSlipDir;       // 0xCE0
};

static FORCEINLINE void MarkDirty_TS(CTriggerSlip_Act* self)
{
    s16 edictIdx = self->m_nEdictIndex;
    if (edictIdx != -1)
    {
        CGlobalVars_TS* gpGlobals = *reinterpret_cast<CGlobalVars_TS**>(g_Global_14D4EC368);
        _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[edictIdx]), 0x200);
    }
}

// @decomp va=0x140e313b0 symbol=CTriggerSlip_Activate status=cleaned name=CTriggerSlip::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerSlip_Activate(CTriggerSlip_Act* self)
{
    sub_140CFA810(self);
    sub_140E271F0(self);

    if (self->m_bClientSidePredicted != 1)
    {
        MarkDirty_TS(self);
        self->m_bClientSidePredicted = 1;
    }

    if (self->m_fEffects & 0x20)
    {
        u32 nextEffects = self->m_fEffects & ~0x20u;
        if (self->m_fEffects != nextEffects)
        {
            MarkDirty_TS(self);
            self->m_fEffects = nextEffects;
        }
    }

    CGlobalVars_TS* gpGlobals = *reinterpret_cast<CGlobalVars_TS**>(g_Global_14D4EC368);
    _InterlockedAnd16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[self->m_nEdictIndex]), static_cast<short>(0xFFBF));

    sub_140D649B0(self);
    CCollisionProperty_TS* col = &self->m_Collision;
    sub_140B72A90(col, col->m_usSolidFlags | 0x80000u);

    if (*g_Global_14D4EBF4D && self->m_spawnflags != 4097)
    {
        MarkDirty_TS(self);
        self->m_spawnflags = 4097;
    }

    u32 childLink = self->m_firstChildEntityLink;
    if (childLink != 0x3FFFu)
    {
        u8* target = sub_140B62720(childLink);
        if (target)
        {
            if (static_cast<u8>(self->m_iEFlags >> 11) & 1)
                sub_140D00790(self);
            if (static_cast<u8>(*reinterpret_cast<const u32*>(target + 560) >> 11) & 1)
                sub_140D00790(target);

            float dx = *reinterpret_cast<const float*>(target + 1104) - self->m_vecAbsOrigin.x;
            float dy = *reinterpret_cast<const float*>(target + 1108) - self->m_vecAbsOrigin.y;
            float dz = *reinterpret_cast<const float*>(target + 1112) - self->m_vecAbsOrigin.z;
            float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((dx * dx) + (dy * dy) + (dz * dz))))), _mm_set1_ps(*reinterpret_cast<const float*>(g_Global_163FEA524))));
            s16 edictIdx = self->m_nEdictIndex;
            dx *= inv;
            dy *= inv;
            dz *= inv;

            if (edictIdx != -1)
            {
                CGlobalVars_TS* gpGlobals = *reinterpret_cast<CGlobalVars_TS**>(g_Global_14D4EC368);
                _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[edictIdx]), 0x200);
            }
            self->m_vecSlipDir.x = dx;
            self->m_vecSlipDir.y = dy;
            self->m_vecSlipDir.z = dz;
        }
    }
}
