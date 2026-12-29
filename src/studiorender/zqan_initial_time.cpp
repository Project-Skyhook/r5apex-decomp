// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>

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
