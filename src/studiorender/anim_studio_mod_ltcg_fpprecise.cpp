// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>

// --- Merged from zqan_initial_time.cpp ---
namespace src_m0 {
namespace
{
struct Entity
{
    byte pad[0xc4];
    float cycle;
    byte gap[0x118-0xc8];
    u32 parent;
    byte pad11c[0x520-0x11c];
    byte client;
    byte pad521[0xa28-0x521];
    u32 flags;
    byte padA2C[2];
    byte enabled;
    byte padA2F[0xf18-0xa2f];
    float time;
    float lastCycle;
    float rate;
    byte padF24[8];
    int sequence;
    byte padF30[4];
    float pose[24];
};
struct Entry { void* ptr; u32 serial; byte pad[20]; };
struct Globals { byte pad[16]; float time; };
struct Vector { float x,y,z; };
extern "C" Entry g_EntityList_141F33F58[];
extern "C" Globals* g_Globals_14171F448;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void* GetModelWrap_1405A7500(Entity*);
extern "C" float GetDuration_1401D6100(void*, int, float*);
extern "C" void Changed_1407D7E40(Entity*, int);
extern "C" void GetTransform_1407C1AD0(Entity*, float, bool, float, Vector*, Vector*);
extern "C" void SetOrigin_14061E9A0(Entity*, Vector*);
extern "C" void SetAngles_14061ECA0(Entity*, Vector*);

static DECOMP_NOINLINE bool CheckEntityFlagsA28_7c3310(Entity* self)
{
    if (!self->enabled)
        return false;
    u32 f = self->flags;
    u32 m = f & 0x408u;
    if (m == 0x408u)
        return true;
    if (m == 0)
        return false;
    u32 h = self->parent;
    if (h != ~0u)
    {
        Entry& e = g_EntityList_141F33F58[u16(h)];
        if (e.serial == h >> 16 && e.ptr)
            return ((f >> 10) & 1u) != 0;
    }
    return ((f >> 3) & 1u) != 0;
}
}

// @decomp va=0x1407c3aa0 symbol=Anim_SetInitialTime_1407C3AA0 status=cleaned name=Anim_SetInitialTime subsys=animation
extern "C" DECOMP_NOINLINE void Anim_SetInitialTime_1407C3AA0(Entity* self, float value)
{
    if (value < 0.f)
        return Error_1408DDB70("Anim_SetInitialTime: Time given needs to be positive");
    if (!self->enabled)
        return Error_1408DDB70("Anim_SetInitialTime: Not playing a scripted animation");
    if (self->cycle != 0.f)
        return Error_1408DDB70("Anim_SetInitialTime: Can only be set when animation is at its initial point");
    if (!self->client)
        return Error_1408DDB70("Anim_SetInitialTime: not valid to call this on server entities");
    void* model = GetModelWrap_1405A7500(self);
    if (!model)
        return Error_1408DDB70("Anim_SetInitialTime: No model pointer on this entity");

    float rate = self->rate;
    float duration = GetDuration_1401D6100(model, self->sequence, self->pose) / float(fabs(double(rate)));
    __m128 t = _mm_set_ss(value / duration);
    float cycle = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(t, _mm_setzero_ps()), _mm_set_ss(1.f)));
    if (self->cycle != cycle)
    {
        self->cycle = cycle;
        Changed_1407D7E40(self, 8);
    }
    self->time = g_Globals_14171F448->time;
    self->lastCycle = self->cycle;
    if (CheckEntityFlagsA28_7c3310(self))
    {
        Vector origin, angles;
        GetTransform_1407C1AD0(self, cycle, true, g_Globals_14171F448->time, &origin, &angles);
        SetOrigin_14061E9A0(self, &origin);
        SetAngles_14061ECA0(self, &angles);
    }
}
} // namespace src_m0

// --- Merged from zqnt_layerreset.cpp ---
namespace src_m1 {
namespace
{
struct Animator;
struct Layer
{
    void* methods;
    Animator* owner;
    int index;
    int reserved;
};
struct Animator
{
    byte pad[0xa8];
    short model;
    byte pad2[0xee8 - 0xaa];
    bool suppress;
    byte pad3[0x1308 - 0xee9];
    Layer layers[9];
    byte pad4[0x1424 - 0x13e0];
    bool active[9];
    byte pad5[0x149c - 0x142d];
    int models[9], sequences[9];
    float weights[9];
    int order[9];
    float cycles[9], fadeIn[9], fadeOut[9], times[9];
};
extern "C" bool g_UpdatingLayers_14D413925;
extern "C" void Invalidate_1407D7E40(Animator*, int);
extern "C" void SetLayerFlag_1407C0F60(Animator*, int, bool);
extern "C" void SetWeight_1407BFCF0(Layer*, float);
extern "C" void SetRate_1407C1120(Animator*, int, float);

static FORCEINLINE void Changed(Animator* owner, int flags = 8)
{
    if (!owner->suppress)
        Invalidate_1407D7E40(owner, flags);
}
static FORCEINLINE void Reset(Layer& layer, Animator* owner)
{
    int slot = layer.index;
    if (owner->fadeIn[slot] != 0.0f)
    {
        owner->fadeIn[slot] = 0.0f;
        owner = layer.owner;
        if (!owner->suppress)
        {
            Invalidate_1407D7E40(owner, 8);
            owner = layer.owner;
        }
    }
    int outSlot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(layer.index));
    if (owner->fadeOut[outSlot] != 0.0f)
    {
        owner->fadeOut[outSlot] = 0.0f;
        owner = layer.owner;
        if (!owner->suppress)
        {
            Invalidate_1407D7E40(owner, 8);
            owner = layer.owner;
        }
    }
    int model = owner->model;
    if (owner->models[layer.index] != model || owner->sequences[layer.index] != 0)
    {
        owner->models[layer.index] = model;
        layer.owner->sequences[layer.index] = 0;
        owner = layer.owner;
        if (!owner->suppress)
        {
            Invalidate_1407D7E40(owner, 40);
            owner = layer.owner;
        }
    }
    owner->active[layer.index] = false;
    layer.owner->times[layer.index] = 0.0f;
    Changed(layer.owner);
    SetWeight_1407BFCF0(&layer, 0.0f);
    if (layer.owner->order[layer.index] != 9)
    {
        layer.owner->order[layer.index] = 9;
        Invalidate_1407D7E40(layer.owner, 16);
    }
}
}

// @decomp va=0x1407c0be0 symbol=ResetLayer_1407C0BE0 status=cleaned name=ResetLayer subsys=animation
extern "C" DECOMP_NOINLINE void ResetLayer_1407C0BE0(Animator* self, int i)
{
    bool saved = g_UpdatingLayers_14D413925;
    g_UpdatingLayers_14D413925 = true;
    if (self->active[i])
    {
        self->active[i] = false;
        Changed(self);
    }
    SetLayerFlag_1407C0F60(self, i, false);
    if (self->times[i] != 0.0f)
    {
        self->layers[i].owner->times[self->layers[i].index] = 0.0f;
        Changed(self->layers[i].owner);
    }
    Layer& layer = self->layers[i];
    if (layer.owner->weights[layer.index] != 0.0f)
        SetWeight_1407BFCF0(&layer, 0.0f);
    if (layer.owner->order[layer.index] != 9)
    {
        layer.owner->order[layer.index] = 9;
        Invalidate_1407D7E40(self->layers[i].owner, 16);
    }
    SetRate_1407C1120(self, i, 1.0f);
    if (layer.owner->cycles[layer.index] != 0.0f)
    {
        layer.owner->cycles[layer.index] = 0.0f;
        Changed(self->layers[i].owner);
    }
    if (layer.owner->fadeIn[layer.index] != 0.2f)
    {
        layer.owner->fadeIn[layer.index] = 0.2f;
        Changed(self->layers[i].owner);
    }
    Animator* owner = layer.owner;
    if (owner->fadeOut[layer.index] != 0.2f)
    {
        owner->fadeOut[layer.index] = 0.2f;
        owner = self->layers[i].owner;
        if (!owner->suppress)
        {
            Invalidate_1407D7E40(owner, 8);
            owner = layer.owner;
        }
    }
    Reset(layer, owner);
    g_UpdatingLayers_14D413925 = saved;
    Changed(self);
}
} // namespace src_m1

// --- Merged from zqsa_queued_anim_events.cpp ---
namespace src_m2 {
// Dispatch queued animation events when their source sequence is still active.

namespace
{
struct TrackState
{
    byte pad[0x1424];
    bool active[9];
    byte pad2[0x14c0 - 0x142d];
    int sequence[9];
};

struct Entity
{
    void** methods;
    byte pad[0xa8 - 8];
    short modelIndex;
    byte pad2[0x7fc - 0xaa];
    bool eventSourceActive;
    byte pad3[0xb30 - 0x7fd];
    float eventTimes[8];
    int eventIndices[8];
    int eventCount;
    unsigned source;
    int sourceSequence;
    int sourceModel;
    byte pad4[0xf2c - 0xb80];
    int sequence;
};

struct EntitySlot
{
    Entity* entity;
    unsigned serial;
    byte pad[0x20 - 0xc];
};

struct Event
{
    float cycle;
    int number;
    unsigned flags;
    char options[256];
    int nameOffset;
};

struct Sequence
{
    byte pad[0xc];
    unsigned flags;
    byte pad2[0x1c - 0x10];
    int eventOffset;
};

struct StudioHeader;

struct GlobalState
{
    byte pad[0x28];
    float animationTime;
};

extern "C" EntitySlot g_Entities_141F33F58[];
extern "C" GlobalState* g_State_14171F448;
extern "C" StudioHeader* GetStudioHeader_1405A7500(Entity*);
extern "C" Sequence* GetSequence_1401D1F80(StudioHeader*, int);
extern "C" void IndexEvents_1407BF310(Sequence*);

static DECOMP_NOINLINE bool IsSpecialEvent_140B4D4F0(int number)
{
    switch (number)
    {
    case 0x48:
    case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
    case 0x50: case 0x51: case 0x52: case 0x53: case 0x54:
    case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
    case 0x5a: case 0x5b: case 0x5c: case 0x5d: case 0x5e:
    case 0x5f: case 0x60: case 0x61: case 0x63: case 0x65:
    case 0x6b: case 0x6c: case 0x73:
        return true;
    default:
        return false;
    }
}
}

// @decomp va=0x1407c8f70 symbol=DispatchQueuedAnimEvents_1407C8F70 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void DispatchQueuedAnimEvents_1407C8F70(Entity* self)
{
    using Reset = void (*)(Entity*);
    using GetTracks = TrackState* (*)(Entity*);
    using Dispatch = void (*)(Entity*, int, const char*);
    if (!self->eventSourceActive)
        return;
    const unsigned handle = self->source;
    if (handle != ~0u)
    {
        const EntitySlot& entry = g_Entities_141F33F58[static_cast<unsigned short>(handle)];
        if (entry.serial == handle >> 16)
        {
            Entity* source = entry.entity;
            if (source && source->modelIndex == self->sourceModel)
            {
                const int sequence = self->sourceSequence;
                if (sequence != source->sequence)
                {
                    TrackState* tracks = reinterpret_cast<GetTracks>(source->methods[0x120 / 8])(source);
                    if (!tracks)
                        goto resetEvents;
                    ptrdiff_t i = 0;
                    for (const int* trackSequence = tracks->sequence; i < 9; ++i, ++trackSequence)
                    {
                        if (tracks->active[i] && *trackSequence == sequence)
                            goto dispatchEvents;
                    }
                    resetEvents:
                    reinterpret_cast<Reset>(self->methods[0x7d0 / 8])(self);
                    return;
                }

dispatchEvents:
                for (int i = 0; i < self->eventCount; ++i)
                {
                    if (sequence != self->sourceSequence)
                        break;
                    const float eventTime = self->eventTimes[i];
                    const auto index = static_cast<ptrdiff_t>(self->eventIndices[i]);
                    if (eventTime == 0.0f || eventTime > g_State_14171F448->animationTime)
                        continue;
                    StudioHeader* header = GetStudioHeader_1405A7500(source);
                    if (!header)
                        break;
                    Sequence* descriptor = GetSequence_1401D1F80(header, sequence);
                    if (!(descriptor->flags & 0x10000))
                        IndexEvents_1407BF310(descriptor);
                    const auto* bytes = reinterpret_cast<const byte*>(descriptor);
                    const auto offset = static_cast<ptrdiff_t>(descriptor->eventOffset);
                    const auto advance = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index * static_cast<ptrdiff_t>(sizeof(Event))));
                    const Event& event = *reinterpret_cast<const Event*>(bytes + advance + offset);
                    const int number = event.flags & 0x400 ? static_cast<unsigned short>(event.number) : event.number;
                    self->eventTimes[i] = 0.0f;
                    if (IsSpecialEvent_140B4D4F0(number))
                        reinterpret_cast<Dispatch>(self->methods[0x7d8 / 8])(self, number, event.options);
                }
                return;
            }
        }
    }
    reinterpret_cast<Reset>(self->methods[0x7d0 / 8])(self);
}
} // namespace src_m2
