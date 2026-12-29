// Source Engine codecs/miles: recycles an audio channel slot back to the pool.
#include "tier0/platform.h"


namespace
{
struct Channel
{
    u8 reserved[16];
    void* owner;
    void* sound;
    u8 gap[48];
    Channel* next;
    Channel* prev;

    FORCEINLINE void Unlink()
    {
        prev->next = next;
        next->prev = prev;
        next = nullptr;
        prev = nullptr;
    }
};
struct Pool
{
    u8 reserved[8];
    Channel free;
};
struct Mixer
{
    u8 reserved[0x268];
    Pool* pool;
    u8 gap[0x148];
    u8 state[1];
};
extern "C" void Release_14104A3F0(void*, Mixer*, void*, void*);
}

// @decomp va=0x14104a5b0 symbol=Miles_RecycleChannel_14104A5B0 status=cleaned name=Miles_RecycleChannel subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_RecycleChannel_14104A5B0(void* context, Mixer* mixer, Channel* channel)
{
    if (channel->owner)
    {
        channel->Unlink();
        channel->owner = nullptr;
    }
    if (channel->sound)
    {
        Release_14104A3F0(context, mixer, channel->sound, mixer->state);
        channel->sound = nullptr;
        if (channel->prev)
            channel->Unlink();
    }
    Pool* pool = mixer->pool;
    channel->prev = &pool->free;
    channel->next = pool->free.next;
    pool->free.next = channel;
    channel->next->prev = channel;
}
