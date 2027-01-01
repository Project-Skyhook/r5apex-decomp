// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace StudioLayers
{
enum LayerFlags
{
    Spline = 0x40,
    CrossFade = 0x80,
    NoBlend = 0x200,
    LocalLayer = 0x1000,
    Optional = 0x2000,
    PoseWeight = 0x4000,
    UseTime = 0x8000
};

struct Layer
{
    byte header[8];
    int pose;
    int flags;
    float start, peak, tail, end;
};

struct Sequence
{
    byte header[12];
    int flags;
    byte info[132];
    int count, offset;
    byte remaining[52];
};

struct LocalHeader
{
    byte header[192];
    unsigned count;
    int offset;
};

struct Mapping
{
    int group, index;
    Sequence* descriptor;
    int start, count;
};

struct Group
{
    byte header[144];
    int* poses;
    byte pad[88];
};

struct VirtualModel
{
    void* header;
    Mapping* map;
    byte state[24];
    int* layers;
    byte tables[56];
    Group* groups;

    FORCEINLINE int LayerIndex(int seq, int i) const
    {
        return layers[map[seq].start + i];
    }
};

struct Studio
{
    void* methods;
    LocalHeader* local;
    VirtualModel* model;

    FORCEINLINE Sequence* Get(int seq)
    {
        if (!model)
        {
            int index = unsigned(seq) < local->count ? seq : 0;
            return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(local) + local->offset) + index;
        }
        return model->map[seq].descriptor;
    }
};

struct Pose { int name, flags; float start, end, loop; };
struct Context
{
    Studio* studio;
    byte state[1552];
    float* poses;
    bool allowOptional;
};

extern "C" Pose* ModelData_ResolveEntry(Studio*, int);
extern "C" Sequence* GetSequence_1401D1F80(Studio*, int);
extern "C" float CycleRate_1401D6000(Studio*, Sequence*, int, float*);
extern "C" float CycleRemainder_141201D94(float, float);
extern "C" byte EvaluateSequence_1401DA7C0(Context*, void*, void*, void*, void*, int, float, float, float, void*);

static_assert(sizeof(Layer) == 32 && sizeof(Sequence) == 208, "studio layer and sequence strides");
static_assert(sizeof(Mapping) == 24 && sizeof(Group) == 240, "virtual model strides");

// Blend child sequences in the order specified by the virtual model.
template<bool Local>
static FORCEINLINE byte Evaluate(Context* ctx, void* pos, void* rot, void* scale,
    void* mask, Sequence* desc, int sequence, float cycle, float weight, float time, void* ik)
{
    if (Local && !(desc->flags & 0x200))
        return 0;
    byte result = 0;
    for (int i = 0; i < desc->count; ++i)
    {
        Layer* layer = reinterpret_cast<Layer*>(reinterpret_cast<byte*>(desc) + desc->offset) + i;
        int flags = layer->flags;
        if (Local && !(flags & LocalLayer))
            continue;
        if (!Local && (flags & LocalLayer))
            continue;
        if (!ctx->allowOptional && (flags & Optional))
            continue;

        float phase = cycle;
        float w = weight;
        int child = ctx->studio->model->LayerIndex(sequence, i);
        if (layer->start != layer->end)
        {
            float blend = 1.0f;
            if (cycle < layer->start || cycle > layer->end)
                continue;
            if (cycle < layer->peak && layer->start != layer->peak)
                blend = (cycle - layer->start) / (layer->peak - layer->start);
            else if (cycle > layer->tail && layer->end != layer->tail)
                blend = (layer->end - cycle) / (layer->end - layer->tail);
            if (flags & Spline)
                blend = (blend * blend) * (3.0f - 2.0f * blend);
            if ((flags & CrossFade) && cycle > layer->tail)
                w = (weight * blend) / (1.0f - weight + weight * blend);
            else if (flags & NoBlend)
                w = blend;
            else
                w = weight * blend;
            if (!(flags & UseTime))
                phase = (cycle - layer->start) / (layer->end - layer->start);
        }
        if (flags & PoseWeight)
        {
            auto model = ctx->studio->model;
            int id = layer->pose;
            if (model && id != -1)
                id = model->groups[model->map[child].group].poses[id];
            if (id == -1)
                continue;
            Pose* pose = ModelData_ResolveEntry(ctx->studio, id);
            float value = pose->start + (pose->end - pose->start) * ctx->poses[id];
            w *= _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(value), _mm_setzero_ps()), _mm_set_ss(1.0f)));
        }
        if (w == 0.0f)
            continue;
        if (layer->flags & UseTime)
        {
            Sequence* target = Local ? GetSequence_1401D1F80(ctx->studio, child) : ctx->studio->Get(child);
            Studio* studio = Local ? PointerOps::ThroughSimd(ctx->studio) : ctx->studio;
            phase = CycleRemainder_141201D94(time * CycleRate_1401D6000(studio, target, child, ctx->poses), 1.0f);
        }
        // Local layers resolve their child again after evaluating the pose and cycle.
        int index = Local ? ctx->studio->model->LayerIndex(sequence, i) : child;
        result |= EvaluateSequence_1401DA7C0(ctx, pos, rot, scale, mask, index, phase, w, time, ik);
    }
    return result;
}

// @decomp va=0x1401d9700 symbol=AddSequenceLayers_1401D9700 status=cleaned name=AddSequenceLayers subsys=engine_core
extern "C" DECOMP_NOINLINE byte AddSequenceLayers_1401D9700(Context* ctx, void* pos, void* rot, void* scale,
    void* mask, Sequence* desc, int sequence, float cycle, float weight, float time, void* ik)
{
    return Evaluate<false>(ctx, pos, rot, scale, mask, desc, sequence, cycle, weight, time, ik);
}

// @decomp va=0x1401d9ad0 symbol=AddLocalLayers_1401D9AD0 status=cleaned name=AddLocalLayers subsys=engine_core
extern "C" DECOMP_NOINLINE byte AddLocalLayers_1401D9AD0(Context* ctx, void* pos, void* rot, void* scale,
    void* mask, Sequence* desc, int sequence, float cycle, float weight, float time, void* ik)
{
    return Evaluate<true>(ctx, pos, rot, scale, mask, desc, sequence, cycle, weight, time, ik);
}
}
