// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Advances an animation cycle using sequence playback rate, clamping or wrapping as flagged.
#include "tier0/platform.h"
#include <cstddef>
#include <intrin.h>

namespace
{
struct Sequence
{
    byte prefix[12];
    int flags;
    byte padding[8];
    byte data[0xac];
    int activity;
    byte tail[8];
};
struct Header
{
    byte padding[0xc0];
    int count, sequenceOffset;
};
struct SequenceRef
{
    void* data;
    Sequence* sequence;
    void* group;
};
struct VirtualModel
{
    void* reserved;
    SequenceRef* sequences;
    byte data[16];
    int count;
};
struct StudioHdr
{
    void* reserved;
    Header* header;
    VirtualModel* model;

    int Count() const
    {
        if (!model)
            return header->count;
        return model->count;
    }

    FORCEINLINE Sequence* Get(int index) const
    {
        if (!model)
        {
            int local = unsigned(index) < unsigned(header->count) ? index : 0;
            return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(header) + header->sequenceOffset) + local;
        }
        return model->sequences[index].sequence;
    }
};
extern "C" float CycleRate_1401D6000(StudioHdr*, Sequence*, int, float*);
extern "C" bool ModelMesh_EnsureCached(StudioHdr*);
extern "C" Sequence* GetSequence_1401D1F80(StudioHdr*, int);
extern "C" float Mod_141201D94(float, float);
}

// @decomp va=0x140b42080 symbol=ComputeCycle_140B42080 status=cleaned name=ComputeCycle subsys=particles
extern "C" DECOMP_NOINLINE float ComputeCycle_140B42080(float time, float cycle, float previous, float playback,
    StudioHdr* hdr, int sequence, float* pose, bool* wrapped)
{
    float rate = CycleRate_1401D6000(hdr, hdr->Get(sequence), sequence, pose);
    float value = cycle + rate * ((time - previous) * playback);
    int flags;
    if (ModelMesh_EnsureCached(hdr) && sequence >= 0 && sequence < hdr->Count())
        flags = GetSequence_1401D1F80(hdr, sequence)->flags;
    else
        flags = 0;
    if (flags & 1)
    {
        if (playback >= 0.0f)
        {
            if (value >= 1.0f)
            {
                if (wrapped)
                    *wrapped = true;
                return Mod_141201D94(value, 1.0f);
            }
        }
        else if (value < 0.0f)
        {
            if (wrapped)
                *wrapped = true;
            return Mod_141201D94(value, 1.0f);
        }
    }
    __m128 clamped = _mm_max_ss(_mm_set_ss(value), _mm_setzero_ps());
    return _mm_cvtss_f32(_mm_min_ss(clamped, _mm_set_ss(1.0f)));
}
