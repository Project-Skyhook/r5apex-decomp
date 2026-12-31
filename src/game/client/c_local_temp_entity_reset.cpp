// @decomp-flags /fp:precise /d2SSAOptimizerCFG-
// C_LocalTempEntity reset and prediction field validation.
#include "tier0/pointer_bits.h"

namespace LocalTempEntReset
{
struct GlobalVars
{
    u8 m_pad00[0x10];
    float m_flCurTime; // +0x10
};

struct PredictionState
{
    u8 m_pad00[0x34];
    s32 m_nDepth; // +0x34
};

struct ShadowEntry
{
    u32 m_nFlags;
    u8 m_pad04[0x0C];
};

struct C_LocalTempEntity
{
    u8 m_pad00[0x38];
    s32 m_nField38;         // +0x38
    u8 m_pad3C[0x405];
    u8 m_bFlag441;          // +0x441
    u8 m_pad442[0x0F];
    u8 m_bFlag451;          // +0x451
    u8 m_pad452[0xCE];
    u8 m_bPredicted;        // +0x520
    u8 m_pad521[0x221];
    u16 m_hShadow;          // +0x742
    u8 m_pad744[0xB8];
    u8 m_bServerEnt;        // +0x7FC
    u8 m_pad7FD[0x64B];
    s32 m_nFieldE48;        // +0xE48
    u8 m_padE4C[0x04];
    s32 m_nFieldE50;        // +0xE50
    u8 m_padE54[0x4CC];
    s32 m_nField1320;       // +0x1320
    float m_flEndTime;      // +0x1324
    u8 m_pad1328[0x0C];
    float m_flField1334;    // +0x1334
    float m_flField1338;    // +0x1338
    s32 m_nField133C;       // +0x133C
    u8 m_pad1340[0x04];
    u16 m_nField1344;       // +0x1344
    u8 m_pad1346[0x2E];
    s32 m_nField1374;       // +0x1374
};

extern "C" ShadowEntry g_ShadowEntries_1643F2B60[];
extern "C" GlobalVars* g_pGlobals_14171F448;
extern "C" PredictionState* g_pPrediction_14D4D9700;
extern "C" u8 g_bInPrediction_1423312E8;

extern "C" void ResetClientEntityState_140616E80(C_LocalTempEntity* self);
extern "C" void Entity_SetParam_1407DBE00(C_LocalTempEntity* self, s32 mode);
extern "C" void UpdateRenderSlot_1405C5430(ShadowEntry* entry, s32 a, float curTime, float b);
extern "C" void UpdateRenderGroup_14061A4D0(C_LocalTempEntity* self);
extern "C" void Warning_1408DDB70(const char* msg, ...);
} // namespace LocalTempEntReset

using namespace LocalTempEntReset;

// @decomp va=0x1406d3ad0 symbol=LocalTempEntity_Reset_1406D3AD0 status=cleaned name=C_LocalTempEntity::Reset subsys=client_entities
extern "C" DECOMP_NOINLINE void LocalTempEntity_Reset_1406D3AD0(C_LocalTempEntity* self, s32 mode, float duration)
{
    const s32 invalid = -1;
    self->m_nField38 = invalid;
    ResetClientEntityState_140616E80(self);
    u32 zero;
    _addcarry_u32(0, 0, 0, &zero);
    const double converted = static_cast<double>(duration);
    self->m_nField1320 = zero;
    self->m_flEndTime = static_cast<float>(converted + 0.75);
    Entity_SetParam_1407DBE00(self, mode);

    auto* slots = PointerOps::ThroughCarry(g_ShadowEntries_1643F2B60);
    if (self->m_bFlag451)
    {
        self->m_bFlag451 = zero;
        slots[self->m_hShadow].m_nFlags &= ~0x1E0u;
    }

    if (self->m_bFlag441)
    {
        auto* globals = g_pGlobals_14171F448;
        const auto index = self->m_hShadow;
        auto* shadow = &slots[index];
        const float curTime = globals->m_flCurTime;
        self->m_bFlag441 = zero;
        UpdateRenderSlot_1405C5430(shadow, 0, curTime, 0.0f);
    }

    if (self->m_nFieldE50 != zero)
    {
        self->m_nFieldE50 = zero;
        UpdateRenderGroup_14061A4D0(self);
    }

    if (g_pPrediction_14D4D9700->m_nDepth > static_cast<int>(zero))
    {
        if (self->m_bServerEnt)
        {
            if (!g_bInPrediction_1423312E8)
            {
                Warning_1408DDB70("This field may be set on the client only in prediction.");
                goto done;
            }
        }
        else if (!self->m_bPredicted)
        {
            Warning_1408DDB70("This is a non-predicted server entity. This field may be set on the client only on predicted entities, in prediction.");
            goto done;
        }
    }

    if (self->m_nFieldE48 != zero)
    {
        self->m_nFieldE48 = zero;
        UpdateRenderGroup_14061A4D0(self);
    }

done:
    self->m_nField1344 = static_cast<u16>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(invalid)));
    self->m_nField1374 = zero;
    self->m_flField1334 = 0.5f;
    self->m_flField1338 = 1.0f;
    self->m_nField133C = zero;
}
