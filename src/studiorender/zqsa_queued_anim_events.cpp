// Dispatch queued animation events when their source sequence is still active.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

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
