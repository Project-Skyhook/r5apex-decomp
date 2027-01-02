#include <cassert>
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <stddef.h>
namespace StudioMask
{
struct MaskRule
{
    float scale;
    int bone;
    float start, peak, tail, end;
    static FORCEINLINE float Blend(float cycle, float start, float peak, float tail, float end, float scale)
    {
        float t = 1.0f;
        if (cycle < peak)
            t = (cycle - start) / (peak - start);
        else if (cycle > tail)
            t = (cycle - end) / (tail - end);
        return t * scale + (1.f - t);
    }
};
struct Sequence
{
    byte pad0[12];
    int flags;
    byte pad10[0x9c - 16];
    int weights;
    byte padA0[0x28];
    int rules, count;
    FORCEINLINE float Weight(int bone) const
    {
        return reinterpret_cast<const float *>(reinterpret_cast<const byte *>(this) + weights)[bone];
    }
};
struct Mapping
{
    int group;
    byte pad[20];
};
struct Group
{
    byte pad[16];
    int *local;
    byte gap[24];
    int *master;
    byte tail[184];
};
struct Model
{
    void *header;
    Mapping *map;
    byte pad[88];
    Group *groups;
};
struct Header
{
    byte pad[0x198];
    int count, indices, reverse;
};
struct Studio
{
    void *methods;
    Header *local;
    Model *model;
};
static_assert(sizeof(MaskRule) == 24 && offsetof(Sequence, rules) == 0xc8, "Mask rule layout");
static_assert(sizeof(Group) == 0xf0 && offsetof(Model, groups) == 0x68, "Virtual group indices");
// @decomp va=0x1401d9f80 symbol=StudioMask_Accumulate_1401D9F80 status=cleaned name=AccumulateSequenceMask subsys=engine_core
extern "C" void StudioMask_Accumulate_1401D9F80(Studio *studio, Sequence *seq, int index, float *dest, float cycle,
                                                float weight)
{
    Header *hdr = studio->local;
    int count = hdr->count;
    const byte *indices = reinterpret_cast<byte *>(hdr) + hdr->indices;
    int numRules = seq->count;
    if (!numRules)
    {
        if (seq->flags & 4)
            return;
        if (studio->model)
        {
            int *map = studio->model->groups[studio->model->map[index].group].local;
            for (int i = 0; i < count; ++i)
            {
                int bone = map[indices[i]];
                if (bone < 0)
                    continue;
                float w = weight * seq->Weight(bone);
                dest[i] = (1.f - w) * dest[i] + w;
            }
        }
        else
        {
            for (int i = 0; i < count; ++i)
            {
                float w = weight * seq->Weight(indices[i]);
                dest[i] = (1.f - w) * dest[i] + w;
            }
        }
        return;
    }
    const s8 *reverse = reinterpret_cast<s8 *>(hdr) + hdr->reverse;
    // Rule-bearing sequences belong to a virtual model. Its byte indices
    // address at most 256 entries. A negative reverse index skips a bone.
    float factors[256];
    assert(unsigned(count) <= 256 && studio->model);
    for (int i = 0; i < count; ++i)
        factors[i] = 1.0f;
    Group &group = studio->model->groups[studio->model->map[index].group];
    int *master = group.master;
    int *map = group.local;
    float scale = 1.0f;
    for (ptrdiff_t i = 0; i < seq->count; ++i)
    {
        MaskRule *rule = reinterpret_cast<MaskRule *>(reinterpret_cast<byte *>(seq) + seq->rules) + i;

        const auto &start = rule->start;
        const auto &end = rule->end;
        const auto &tail = rule->tail;
        const auto &peak = rule->peak;
        if (start > cycle || cycle > end)
            continue;
        if (rule->bone >= 0)
        {
            int bone = master[rule->bone];
            if (bone < 0)
                continue;
            s8 id = reverse[bone];
            if (id < 0)
                continue;
            assert(id < count);
            factors[id] = MaskRule::Blend(cycle, start, peak, tail, end, rule->scale) * factors[id];
        }
        else
            scale *= MaskRule::Blend(cycle, start, peak, tail, end, rule->scale);
    }
    if (seq->flags & 4)
    {
        for (int i = 0; i < count; ++i)
        {
            int bone = map[indices[i]];
            if (bone < 0)
                continue;
            float w = weight * seq->Weight(bone);
            dest[i] = (scale * factors[i] * w + (1.f - w)) * dest[i];
        }
    }
    else
    {
        for (int i = 0; i < count; ++i)
        {
            int bone = map[indices[i]];
            if (bone < 0)
                continue;
            float w = weight * seq->Weight(bone);
            dest[i] = scale * factors[i] * w + (1.f - w) * dest[i];
        }
    }
}
} // namespace StudioMask
