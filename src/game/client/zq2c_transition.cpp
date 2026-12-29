// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Sequence
{
    byte reserved[12];
    int flags;
    byte reserved10[0x58];
    float fadeIn, fadeOut;
};

struct Header { byte reserved[0xc0]; int count, sequenceOffset; };
struct SequenceRef { void* unknown; Sequence* sequence; void* group; };
struct VirtualModel { void* reserved; SequenceRef* sequences; byte reserved10[16]; int count; };
struct Studio { void* reserved; Header* header; VirtualModel* model; };

struct Renderable
{
    struct Vtable
    {
        void* reserved[11];
        void* (*getModel)(Renderable*);
    } *vtable;
};

struct Entity
{
    byte reserved[16];
    Renderable renderable;
    byte reserved18[0x3ec - 0x18];
    unsigned flags;
    byte reserved3F0[0x10e0 - 0x3f0];
    Studio* studio;
};

struct Track
{
    bool active;
    byte reserved[3];
    int field4;
    int sequence;
    float cycle, playbackRate, time, duration;
    static constexpr size_t Stride = 0x38;
};

struct Transition
{
    byte reserved[8];
    Entity* entity;
    byte reserved10[0x20];
    Track current;
    byte reserved4C[0x1c];
    byte history[0x1a0 - 0x68];
    int count;
    int parity;
    Header* header;

    FORCEINLINE Track& HistorySlot(unsigned index)
    {
        return *reinterpret_cast<Track*>(history + index * Track::Stride);
    }
};

struct ConVar
{
    byte reserved[0x6c];
    int enabled;
};

extern "C"
{
    extern ConVar* g_Transitions_14231FEB8;

    void LoadStudio_1407CA870(Entity*);
    void ShiftHistory_140898FE0(Transition*);
    void ResetTransition_140898F30(Transition*);
}

static FORCEINLINE Sequence* FindSequence(Studio* studio, int index)
{
    auto* model = studio->model;
    if (!model)
    {
        auto* header = studio->header;
        int local = unsigned(index) < unsigned(header->count) ? index : 0;
        return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(header) + header->sequenceOffset + static_cast<s64>(local) * 0xd0);
    }
    return model->sequences[index].sequence;
}

static DECOMP_NOINLINE Sequence* GetSequence_1401D1F80(Studio* studio, int index)
{
    return FindSequence(studio, index);
}

static DECOMP_NOINLINE float GetBlendDuration_140B42420(Studio* studio, int previous, int next)
{
    auto* oldSequence = FindSequence(studio, previous);
    auto* newSequence = FindSequence(studio, next);
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(oldSequence->fadeOut), _mm_set_ss(newSequence->fadeIn)));
}
}

// @decomp va=0x140898d60 symbol=UpdateAnimationTransition_140898D60 status=cleaned name=UpdateAnimationTransition subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateAnimationTransition_140898D60(Transition* transition, int sequence, int parity)
{
    if (!g_Transitions_14231FEB8->enabled)
        return;
    auto* entity = transition->entity;
    if (!entity->studio && entity->renderable.vtable->getModel(&entity->renderable))
        LoadStudio_1407CA870(entity);

    Studio* studio = entity->studio;
    const bool allowBlend = !(transition->entity->flags & 8);
    if (!studio || studio->header != transition->header)
    {
        ResetTransition_140898F30(transition);
        return;
    }

    Track& current = transition->current;
    if (!current.active)
        return;
    const float currentTime = current.time;
    if (currentTime == 0.0f)
        return;
    const int oldSequence = current.sequence;
    if (oldSequence == sequence && parity == transition->parity)
        return;

    float duration;
    if (sequence >= 0)
    {
        int limit;
        if (!studio->model)
            limit = studio->header->count;
        else
            limit = studio->model->count;
        if (sequence < limit)
        {
            if (!(GetSequence_1401D1F80(studio, sequence)->flags & 2) && allowBlend)
                duration = current.duration = GetBlendDuration_140B42420(studio, oldSequence, sequence);
            else
            {
                transition->count = 0;
                current.duration = 0.0f;
                return;
            }
            goto blend;
        }
    }
    duration = current.duration;
    transition->count = 0;
blend:
    if (duration <= 0.0f)
        return;

    auto count = transition->count;
    if (count && reinterpret_cast<Track*>(reinterpret_cast<byte*>(&current) + static_cast<s64>(count) * Track::Stride)->time >= currentTime)
        return;
    if (count == 6)
    {
        ShiftHistory_140898FE0(transition);
        count = transition->count;
    }

    auto& next = transition->HistorySlot(static_cast<unsigned>(count));
    *reinterpret_cast<u64*>(&next.time) = 0;
    *reinterpret_cast<u64*>(&next.cycle) = 0;
    *reinterpret_cast<u64*>(&next.field4) = 0;
    next.active = false;
    const int sequenceToSave = current.sequence;
    next.active = true;
    next.sequence = sequenceToSave;
    next.duration = current.duration;
    next.time = current.time;
    next.cycle = current.cycle;
    next.playbackRate = current.playbackRate;
    next.field4 = current.field4;
    ++transition->count;
}
