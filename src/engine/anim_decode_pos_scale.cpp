#include "tier0/pointer_bits.h"

namespace
{
struct AnimHeader
{
    f32 pos[3];         // +0x00
    f32 scale;          // +0x0c
    s32 perChunk;       // +0x10
};
static_assert(sizeof(AnimHeader) == 0x14, "Animation offset table");

struct AnimSection { s16 offsets[4]; };

extern "C" void Anim_EvalChannel_1401C8E50(s32, const s16*, f32, f32*, f32*);

}

// @decomp va=0x1401cafb0 symbol=Anim_DecodePosAndScale status=cleaned name=Anim_DecodePosAndScale subsys=engine_core
extern "C" DECOMP_NOINLINE void Anim_DecodePosAndScale(const AnimHeader* hdr, s32 frame, f32* posOut, f32* scaleOut)
{
    const s32 quotient = frame / hdr->perChunk;
    u64 signedBits;
    _addcarry_u64(0, static_cast<u64>(static_cast<s64>(quotient)), 0, &signedBits);
    const s64 chunk = static_cast<s64>(signedBits);
    s32 localFrame = frame % hdr->perChunk;
    const u8* base = (const u8*)hdr;
    const auto* offsets = reinterpret_cast<const u32*>(hdr + 1);
    const auto* sec = reinterpret_cast<const AnimSection*>(base + offsets[chunk]);

    for (s32 i = 0; i < 3; ++i)
    {
        s16 off = sec->offsets[i];
        const s16* chan = (off > 0) ? (const s16*)((const u8*)sec + off) : 0;
        if (chan)
        {
            Anim_EvalChannel_1401C8E50(localFrame, chan, hdr->pos[i], &posOut[i], &posOut[i + 3]);
        }
        else
        {
            posOut[i + 3] = 0.0f;
            posOut[i] = 0.0f;
        }
    }

    s16 soff = sec->offsets[3];
    const s16* schan = (soff > 0) ? (const s16*)((const u8*)sec + soff) : 0;
    if (schan)
    {
        Anim_EvalChannel_1401C8E50(localFrame, schan, hdr->scale, &scaleOut[0], &scaleOut[1]);
    }
    else
    {
        scaleOut[1] = 0.0f;
        scaleOut[0] = 0.0f;
    }
}
