#include "tier0/platform.h"

class CStudioHdr;
class CPlayer;

extern "C" CStudioHdr* GetModelPtr_140B38A40(CPlayer* self);
extern "C" s32 GetSequenceActivity_140B41C30(CStudioHdr* studio, s32 sequence, s32 a3);

static FORCEINLINE s32 ResolveActivity(CPlayer* self, s32 sequence)
{
    if (sequence == -1)
        return -1;
    if (!GetModelPtr_140B38A40(self))
        return -1;
    return GetSequenceActivity_140B41C30(GetModelPtr_140B38A40(self), sequence, 0);
}

// @decomp va=0x140bfa270 symbol=CPlayer_IsPlayingSlotActivity_140BFA270 status=cleaned name=CPlayer::vfunc_324 subsys=particles
extern "C" DECOMP_NOINLINE bool CPlayer_IsPlayingSlotActivity_140BFA270(CPlayer* self, s32 index)
{
    u8* base = reinterpret_cast<u8*>(self);
    s64 slot = index;
    s32 sequence = *reinterpret_cast<s32*>(base + 4 * slot + 0x13E8);
    s32 activity = ResolveActivity(self, sequence);

    switch (activity)
    {
    case 802:
    case 803:
    case 804:
    case 806:
    case 807:
    case 809:
    case 810:
        if (!base[slot + 0x13B6])
            return false;
        return *reinterpret_cast<float*>(base + 4 * slot + 0x140C) < 1.0f;
    default:
        return false;
    }
}
