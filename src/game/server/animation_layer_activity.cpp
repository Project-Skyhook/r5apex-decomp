#include "tier0/pointer_bits.h"

namespace
{
struct SequenceSource
{
    u8 pad[0x14bc];
    int state[9];
};

struct AnimationLayer
{
    u8 pad[8];
    int index;
    u8 reserved[0x1c];
    SequenceSource* source;
};
static_assert(sizeof(AnimationLayer) == 0x30, "Animation layer stride");

struct Animating
{
    u8 pad[0x11f8];
    AnimationLayer layers[9];
    u8 reserved[0x0d];
    bool enabled[9];
    u8 gap[0x26];
    int sequences[9];
    float values[9];
};

struct AnimationContext
{
    u8 pad[0xe2];
    u8 modifiers[0x4a];
    int count;
    u8 reserved[0x24];
    struct { int activity; u8 pad[8]; } slots[9];
    Animating* owner;
};
}

extern "C" s32 CBaseAnimating_SelectWeightedSeq(u8*, s32, void*, s32);

// @decomp va=0x140f7b780 symbol=AnimationLayer_MatchesActivity_140F7B780 status=cleaned name=MatchesActivity subsys=particles
extern "C" DECOMP_NOINLINE bool AnimationLayer_MatchesActivity_140F7B780(AnimationContext* self, int index, int activity)
{
    const s64 position = index;
    Animating* owner = self->owner;
    if (!owner->enabled[position])
        return false;
    int slotInput = index != -1 ? index : 0;

    const unsigned slotBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(slotInput)));
    int slot = static_cast<int>(slotBits);
    AnimationLayer& layer = PointerOps::ThroughSimd(owner->layers)[slot];
    if (layer.source->state[layer.index] >= 9)
        return false;
    if (self->slots[position].activity != activity)
        return false;

    const int sequence = CBaseAnimating_SelectWeightedSeq(reinterpret_cast<u8*>(owner), activity, self->modifiers, self->count);
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(sequence)) > 0)
        return self->owner->sequences[position] == _mm_cvtsi128_si32(_mm_cvtsi32_si128(sequence));
    return false;
}

// @decomp va=0x140f7b830 symbol=GetSlotFloat_140F7B830 status=cleaned name=GetSlotFloat subsys=particles
extern "C" DECOMP_NOINLINE float GetSlotFloat_140F7B830(AnimationContext* self, int index)
{
    const s64 position = index;
    Animating* owner = self->owner;
    if (!owner->enabled[position])
        goto inactive;
    {
        const int slot = index != -1 ? index : 0;
        const AnimationLayer& layer = owner->layers[slot];
        if (layer.source->state[layer.index] >= 9)
            goto inactive;
    }
    if (self->slots[position].activity == -1)
        goto inactive;
    return owner->values[position];
inactive:
    return 0.0f;
}
