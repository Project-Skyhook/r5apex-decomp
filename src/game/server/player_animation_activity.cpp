#include "tier0/platform.h"

namespace ag_u5
{
struct EntitySmall;
extern "C" u8* CBaseEntity_EnsureObjFD8_140B38A40(EntitySmall* self);
}

extern "C" s32 CStudioHdr_GetSeqActivityInfo(u8* self, s32 sequence, s32* weight);

namespace
{
struct PlayerAnimation
{
    u8 prefix[0x13b6];
    u8 enabled[0x13e8 - 0x13b6];
    s32 sequences[(0x140c - 0x13e8) / sizeof(s32)];
    float times[(0x140c - 0x13e8) / sizeof(s32)];
};
}

// @decomp va=0x140bfa340 symbol=CPlayer_vfunc_325 status=cleaned name=CPlayer::vfunc_325 subsys=particles
extern "C" DECOMP_NOINLINE bool CPlayer_vfunc_325(PlayerAnimation* self, s32 slot)
{
    const s64 index = slot;
    const s32 sequence = self->sequences[index];
    auto* entity = reinterpret_cast<ag_u5::EntitySmall*>(self);
    if (sequence == -1)
        goto Reject;
    if (!ag_u5::CBaseEntity_EnsureObjFD8_140B38A40(entity))
        goto Reject;
    {
        const s32 activity = CStudioHdr_GetSeqActivityInfo(
            ag_u5::CBaseEntity_EnsureObjFD8_140B38A40(entity), sequence, nullptr);
        if (activity <= 0x20d)
        {
            if (activity >= 0x1f3)
                goto Match;
            if (static_cast<u32>(activity) - 0x8d <= 1u)
                goto Match;
            if (activity == 0xf1)
                goto Match;
            if (static_cast<u32>(activity) - 0x11a <= 1u)
                goto Match;
            goto Reject;
        }
        if (activity < 0x259)
            goto Reject;
        if (activity > 0x273 && static_cast<u32>(activity) - 0x315 > 1u)
            goto Reject;
    Match:
        if (!self->enabled[index])
            goto Reject;
        return self->times[index] < 1.0f;
    }
Reject:
    return false;
}
