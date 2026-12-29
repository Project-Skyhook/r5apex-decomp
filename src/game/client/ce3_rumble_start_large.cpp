// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <float.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: StartRumble.
// ---------------------------------------------------------------------------

namespace
{
struct Channel
{
    float start;
    int effect;
    int priority;
    bool active;
    byte flags;
    float scale;
};

struct Globals
{
    byte reserved[16];
    float time;
};

struct RandomStream
{
    virtual void SetSeed(int) = 0;
    virtual void Slot1() = 0;
    virtual float Uniform(float, float) = 0;
};

extern "C" Channel g_Channels_16447AE20[3];
extern "C" float g_Shake_16447CA00;
extern "C" Globals* g_Globals_14171F448;
extern "C" RandomStream* g_Random_14D415020;

enum Flags
{
    Stop = 1, Loop = 2, Restart = 4, UpdateScale = 8,
    OnlyOne = 16, RandomAmplitude = 32, InitialScale = 64
};

static FORCEINLINE Channel* FindExisting(int effect)
{
    for (int i = 0; i < 3; ++i)
    {
        Channel* c = &g_Channels_16447AE20[i];
        if (c->active && c->effect == effect)
            return c;
    }
    return nullptr;
}

static FORCEINLINE Channel* FindAvailable()
{
    for (int i = 0; i < 3; ++i)
    {
        Channel* c = &g_Channels_16447AE20[i];
        if (!c->active)
            return c;
    }
    int priority = 1;
    Channel* best = nullptr;
    float oldest = FLT_MAX;
    for (int i = 0; i < 3; ++i)
    {
        Channel* c = &g_Channels_16447AE20[i];
        if (c->flags & Loop)
            continue;
        if (c->priority < priority)
        {
            best = c;
            priority = c->priority;
        }
        else if (c->priority == priority)
        {
            if (best)
            {
                float age = g_Globals_14171F448->time - c->start;
                if (age > oldest)
                {
                    best = c;
                    oldest = age;
                }
            }
            else
            {
                best = c;
                oldest = g_Globals_14171F448->time - c->start;
            }
        }
    }
    return best;
}
}

// @decomp va=0x1406c6da0 symbol=StartRumble_1406C6DA0 status=cleaned name=StartRumble subsys=client_entities
extern "C" DECOMP_NOINLINE void StartRumble_1406C6DA0(void*, int, float time, int effect, byte data, byte flags)
{
    if (!effect)
    {
        g_Shake_16447CA00 = 0;
        for (int i = 0; i < 3; ++i)
            g_Channels_16447AE20[i].active = false;
        return;
    }
    if (flags & Stop)
    {
        for (int i = 0; i < 3; ++i)
        {
            Channel& c = g_Channels_16447AE20[i];
            if (c.active && c.effect == effect)
                c.active = false;
        }
        return;
    }

    Channel* channel = nullptr;
    if (flags & Restart)
        channel = FindExisting(effect);
    if (flags & OnlyOne)
    {
        channel = FindExisting(effect);
        if (channel)
            return;
    }
    if (flags & UpdateScale)
    {
        channel = FindExisting(effect);
        if (channel)
            channel->scale = data / 100.0f;
        return;
    }
    if (!channel)
        channel = FindAvailable();
    if (channel)
    {
        channel->effect = effect;
        channel->priority = 1;
        channel->start = time;
        channel->active = true;
        channel->flags = flags;
        if (flags & InitialScale)
            channel->scale = data / 100.0f;
        else
            channel->scale = 1.0f;
    }
    if (flags & RandomAmplitude)
        channel->scale = g_Random_14D415020->Uniform(0.1f, 1.0f);
}
