#include <intrin.h>
#include "tier0/platform.h"
#include <xmmintrin.h>
#include "tier0/wide_bits.h"

namespace
{
struct Sequence
{
    byte reserved[12];
    int flags;
    byte reserved10[0x58];
    float fadeIn, fadeOut;
    byte reserved70[0x60];
};

struct Header { byte reserved[0xc0]; int count, sequenceOffset; };
struct SequenceRef { void* unknown; Sequence* sequence; void* group; };
struct VirtualModel { void* reserved; SequenceRef* sequences; byte reserved10[16]; int count; };
struct Studio { void* reserved; Header* header; VirtualModel* model; };

}

// @decomp va=0x140b42420 symbol=GetBlendDuration_140B42420 status=cleaned name=GetBlendDuration subsys=animation
extern "C" DECOMP_NOINLINE float GetBlendDuration_140B42420(Studio* studio, int previous, int next)
{
    s64 b = next;
    s64 a = previous;
    const Sequence* oldSeq;
    const Sequence* newSeq;
    auto* model = studio->model;
    if (!model)
    {
        auto* header = studio->header;
        const unsigned count = header->count;
        const s64 offsetInput = header->sequenceOffset;
        const s64 offset = WideOps::ThroughCarry(offsetInput);
        const auto* base = reinterpret_cast<const byte*>(header);
        const int i = static_cast<unsigned>(a) < count ? previous : 0;
        const int j = static_cast<unsigned>(b) < count ? next : 0;
        oldSeq = reinterpret_cast<const Sequence*>(base + (s64(i) * s64(sizeof(Sequence)) + offset));
        newSeq = reinterpret_cast<const Sequence*>(base + (s64(j) * s64(sizeof(Sequence)) + offset));
    }
    else
    {
        oldSeq = model->sequences[a].sequence;
        newSeq = model->sequences[b].sequence;
    }
    return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&oldSeq->fadeOut), _mm_load_ss(&newSeq->fadeIn)));
}
