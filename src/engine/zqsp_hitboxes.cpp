#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Hit
{
    byte type;
    byte pad[19];
    int index;
    void* owner;
    byte gap[16];
    u16 box, group, surface;
};
struct Results
{
    byte pad[0xa0];
    Hit first, second;
};
struct Query
{
    byte pad[32];
    u32 flags;
    byte gap[0x2d8 - 36];
    Results* output;
};
struct Bone
{
    byte pad[0xa0];
    u16 surface;
    byte gap[6];
    u32 flags;
    byte tail[12];
};
struct Header
{
    byte pad[0xa4];
    int offset;
    Bone& Get(int i) { return reinterpret_cast<Bone*>(reinterpret_cast<byte*>(this) + offset)[i]; }
};
struct Model { void* pad; Header* header; };
struct Box
{
    int bone, group;
    float mins[3], maxs[3];
    byte tail[12];
};
struct Set
{
    int name, count, offset;
    Box& Get(int i) { return reinterpret_cast<Box*>(reinterpret_cast<byte*>(this) + offset)[i]; }
};
extern "C" const __m128 UnitW_141312C70;
static FORCEINLINE __m128 Point(float* v)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<__m128i*>(v)));
    return _mm_or_ps(_mm_movelh_ps(xy, _mm_load_ss(v + 2)), UnitW_141312C70);
}
using Visitor = void (*)(Query*, void*, const __m128&, const __m128&, Query*);

static FORCEINLINE void Tag(Hit& hit, void* owner, int i, Set* set, Bone& bone)
{
    hit.type = 4;
    hit.owner = owner;
    hit.index = 0;
    hit.box = static_cast<u16>(i);
    hit.group = static_cast<u16>(set->Get(i).group);
    hit.surface = bone.surface;
}
}

// @decomp va=0x1401d5a20 symbol=VisitHitboxes_1401D5A20 status=cleaned name=VisitHitboxes subsys=engine_core
extern "C" DECOMP_NOINLINE void VisitHitboxes_1401D5A20(Query* query, Model* model, Set* set,
                                                       void** matrices, void* owner, Visitor visit)
{
    u32 mask = query->flags & 0x8000 ? 0x1f0 : ~0u;
    for (int i = 0; i < set->count; ++i)
    {
        u64 off;
        _addcarry_u64(0, static_cast<s64>(set->offset), static_cast<s64>(i) * sizeof(Box), &off);
        Box& box = *reinterpret_cast<Box*>(reinterpret_cast<byte*>(set) + off);
        // Hit groups are indices into the 32-bit selection mask.
        if (!(mask & (1u << box.group)))
            continue;

        u64 boneOffset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(off));
        Bone& bone = model->header->Get(reinterpret_cast<Box*>(reinterpret_cast<byte*>(set) + boneOffset)->bone);
        if (!(query->flags & bone.flags))
            continue;
        visit(query, matrices[reinterpret_cast<Box*>(reinterpret_cast<byte*>(set) + boneOffset)->bone], Point(box.mins), Point(box.maxs), query);

        u64 out;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(query->output), &out);
        Results* output = reinterpret_cast<Results*>(out);
        if (output->second.owner == query)
            Tag(output->second, owner, i, set, bone);
        else if (output->first.owner == query)
            Tag(output->first, owner, i, set, bone);
    }
}
