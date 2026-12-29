// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <float.h>
#include <math.h>

// --- Merged from ce3_rumble_square_large.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BuildSquareWave.
// ---------------------------------------------------------------------------

namespace
{
struct WaveParams
{
    float frequency, amplitude;
    bool left;
    float high, low;
};
struct Samples
{
    float left[30], right[30];
};
}

// @decomp va=0x1406c60b0 symbol=BuildSquareWave_1406C60B0 status=cleaned name=BuildSquareWave subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildSquareWave_1406C60B0(Samples* output, const WaveParams* p)
{
    int halfPeriod = int(30.0f / (p->frequency * 2.0f));
    int i = 0;
    while (i < 30)
    {
        for (int j = 0; j < halfPeriod; ++j)
        {
            if (p->left)
                output->left[i++] = p->low;
            else
                output->right[i++] = p->low;
        }
        for (int j = 0; j < halfPeriod; ++j)
        {
            if (p->left)
                output->left[i++] = p->high;
            else
                output->right[i++] = p->high;
        }
    }
}
} // namespace src_u0

// --- Merged from ce3_rumble_start_large.cpp ---
namespace src_u1 {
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
} // namespace src_u1

// --- Merged from ce3_sine_proxy.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CSineProxy::vfunc_0 (InitSineProxy), CSineProxy::vfunc_1 (BindSineProxy).
// ---------------------------------------------------------------------------

namespace
{
struct Material;
struct KeyValues;
struct MaterialParam
{
    byte data[0x18];
};

struct SineProxy
{
    byte base[0x20];
    MaterialParam period;
    MaterialParam maximum;
    MaterialParam minimum;
    MaterialParam timeOffset;
};

struct ClientGlobals
{
    byte padding[0x10];
    float time;
};

extern "C" ClientGlobals* g_ClientGlobals_14171F448;
extern "C" float ReadMaterialParam_1406E76A0(MaterialParam*);
extern "C" void SetProxyValue_1406E7A50(void*, float);
extern "C" bool InitResultVar_1406E7910(void*, Material*, KeyValues*);
extern "C" unsigned char InitMaterialParam_1406E74C0(MaterialParam*, Material*, KeyValues*, const char*, bool, float);
}

// @decomp va=0x140707e30 symbol=InitSineProxy status=cleaned name=CSineProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitSineProxy(SineProxy* proxy, Material* material, KeyValues* config)
{
    if (!InitResultVar_1406E7910(proxy, material, config))
        return false;

    if (!InitMaterialParam_1406E74C0(&proxy->period, material, config, "sinePeriod", true, 1.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->maximum, material, config, "sineMax", true, 1.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->minimum, material, config, "sineMin", true, 0.0f))
        return false;
    return InitMaterialParam_1406E74C0(&proxy->timeOffset, material, config, "timeOffset", true, 0.0f) != 0;
}

// @decomp va=0x140707f20 symbol=BindSineProxy status=cleaned name=CSineProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindSineProxy(SineProxy* proxy)
{
    const float offset = ReadMaterialParam_1406E76A0(&proxy->timeOffset);
    const float maximum = ReadMaterialParam_1406E76A0(&proxy->maximum);
    const float minimum = ReadMaterialParam_1406E76A0(&proxy->minimum);
    float period = ReadMaterialParam_1406E76A0(&proxy->period);
    if (period == 0.0f)
        period = 1.0f;

    const double phase = (g_ClientGlobals_14171F448->time - offset) * 6.283185307179586 / period;
    const float wave = static_cast<float>(sin(phase) * 0.5 + 0.5);
    SetProxyValue_1406E7A50(proxy, wave * (maximum - minimum) + minimum);
}
} // namespace src_u2
