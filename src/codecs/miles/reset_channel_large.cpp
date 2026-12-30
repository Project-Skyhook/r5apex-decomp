// @decomp-flags /fp:precise
// Source Engine codecs/miles audio runtime: resets an active Miles audio channel state.
#include <intrin.h>

namespace
{
struct Channel
{
    char pad[0x58];
    short index;
    char reserved[0x6f50 - 0x5a];
    Channel* next;
    Channel* prev;
    float weights[4];
    unsigned targets[4];
    float duration;
};

struct Entry
{
    void* entity;
    unsigned serial;
    char pad[36];
};

struct ChangeList
{
    char pad[0x40];
    short flags[1];
};

struct Server
{
    char pad[0x78];
    ChangeList* changes;
};

extern "C" Server* g_pServer;
extern "C" Entry g_EntityList_14241F1A8[];
extern "C" Channel* g_pActiveChannels;

__forceinline bool Linked(Channel* self, Channel* next)
{
    return next || self->prev || g_pActiveChannels == self;
}

__forceinline void Unlink(Channel* self, Channel* next)
{
    if (next)
        next->prev = self->prev;
    if (self->prev)
        self->prev->next = self->next;
    if (g_pActiveChannels == self)
        g_pActiveChannels = self->next;
    self->next = nullptr;
    self->prev = nullptr;
}

__forceinline void Changed(Channel* self)
{
    if (self->index != -1)
        _InterlockedOr16(&g_pServer->changes->flags[self->index], 0x200);
}

__forceinline void ClearFloat(Channel* self, float& value)
{
    if (value != 0.0f)
    {
        Changed(self);
        value = 0.0f;
    }
}

__forceinline void ClearTarget(Channel* self, unsigned& target)
{
    if (target != ~0u)
    {
        const Entry& entry = g_EntityList_14241F1A8[target & 0xffff];
        if (entry.serial == target >> 16 && entry.entity)
        {
            Changed(self);
            target = ~0u;
        }
    }
}
}

// @decomp va=0x1410461a0 symbol=Miles_ResetChannel_1410461A0 status=cleaned name=Miles_ResetChannel subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_ResetChannel_1410461A0(Channel* self)
{
    Channel* next = self->next;
    if (Linked(self, next))
        Unlink(self, next);

    for (int i = 0; i < 4; ++i)
    {
        ClearFloat(self, self->weights[i]);
        ClearTarget(self, self->targets[i]);
    }
    ClearFloat(self, self->duration);
}
