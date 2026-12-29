// @decomp-flags /fp:precise
// Source Engine: Weapon custom activity progress lookup.
#include "tier0/platform.h"

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x28];
    float curtime;
};

struct StudioModelHeader
{
    uint8_t pad_0000[0xc0];
    int32_t m_numSeq; // 0xc0
};

struct StudioSeqData
{
    uint8_t pad_0000[0x20];
    int32_t m_numSeq; // 0x20
};

struct StudioHdr
{
    uint8_t pad_0000[0x8];
    StudioModelHeader* m_pStudioHdr; // 0x08
    StudioSeqData* m_pSeqData;       // 0x10
};

struct ModelProvider
{
    void** vtable;
};

struct ClientWeaponAnim
{
    uint8_t pad_0000[0x10];
    ModelProvider m_provider;    // 0x10
    uint8_t pad_0018[0xf1c];
    uint8_t m_poseParams[0x1ac]; // 0xf34
    StudioHdr* m_pStudioHdr;     // 0x10e0
    uint8_t pad_10e8[0x26c];
    int32_t m_customAct;         // 0x1354
    int32_t m_customActSeq;      // 0x1358
    uint8_t pad_135c[0x4];
    float m_customActEndTime;    // 0x1360
};
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" void Msg_Warn_1408DDB70(const char* fmt, ...);
extern "C" void CBaseAnimating_LockStudioHdr_1407CA870(ClientWeaponAnim* self);
extern "C" float Studio_GetSequenceDuration_1401D6100(StudioHdr* hdr, int32_t seq, const void* poseParams);

static FORCEINLINE StudioHdr* GetModelPtr(ClientWeaponAnim* self)
{
    if (!self->m_pStudioHdr)
    {
        if (reinterpret_cast<void*(*)(ModelProvider*)>(self->m_provider.vtable[0x58 / 8])(&self->m_provider))
            CBaseAnimating_LockStudioHdr_1407CA870(self);
    }
    return self->m_pStudioHdr;
}

// @decomp va=0x140a3c320 symbol=Weapon_GetCustomActivityFraction_140A3C320 status=cleaned name=Weapon_GetCustomActivityFraction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetCustomActivityFraction_140A3C320(
    ClientWeaponAnim* self)
{
    if (self->m_customAct == -1)
    {
        Msg_Warn_1408DDB70("Weapon is not in a custom activity");
        return 0.0f;
    }

    float remaining = self->m_customActEndTime - gpGlobals_Client_14171F448->curtime;
    int32_t seq = self->m_customActSeq;
    StudioHdr* hdr = GetModelPtr(self);

    float duration;
    if (hdr && seq < (!hdr->m_pSeqData ? hdr->m_pStudioHdr->m_numSeq : hdr->m_pSeqData->m_numSeq) && seq >= 0)
        duration = Studio_GetSequenceDuration_1401D6100(hdr, seq, self->m_poseParams);
    else
        duration = 0.1f;

    return 1.0f - (remaining / duration);
}
