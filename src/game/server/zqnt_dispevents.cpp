// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace AnimationEvents
{
struct Studio { void* data; void* header; };
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Sequence { byte pad[0x18]; int count; };
struct Animating
{
    byte pad[0x80];
    float animTime;
    byte gap[0xde - 0x84];
    short model;
    byte gap2[0xb18 - 0xe0];
    float lastCycle;
    byte gap3[0xcf4 - 0xb1c];
    bool finished;
    bool unused;
    bool looping;
    byte gap4[0xfd8 - 0xcf7];
    Studio* studio;
    int sequence;
    float cycle;
    byte gap5[12];
    float playbackRate;
};
struct Event
{
    byte pad[0x10];
    float cycle;
    float time;
    const char* options;
    Animating* source;
};
struct Handler
{
    void** methods;
    template<int offset, typename T, typename... Args>
    FORCEINLINE T Call(Args... args)
    {
        return reinterpret_cast<T (*)(Handler*, Args...)>(methods[offset / 8])(this, args...);
    }
};
struct Time { byte pad[16]; float now; byte gap[28]; float frame; };
extern ModelInfo* g_Models_14D4EC360;
extern Time* g_Globals_14D4EC368;
extern bool g_UseFrameTime_169582EEC;
extern void LockStudio_140B4F170(Animating*);
extern Studio* GetStudio_140B38A40(Animating*);
extern bool HasSequences_14033D9C0(Studio*);
extern Sequence* Sequence_1401D1F80(Studio*, int);
extern float CycleRate_140B4D060(Animating*);
extern int NextEvent_140B41750(Studio*, int, Event*, float, float, int);
extern void Update_140CDF590(Handler*);

static DECOMP_NOINLINE float Interval_140B4D220(Animating* self)
{
    if (g_UseFrameTime_169582EEC)
        return g_Globals_14D4EC368->frame;
    __m128 elapsed = _mm_set_ss(g_Globals_14D4EC368->now - self->animTime);
    __m128 positive = _mm_max_ss(elapsed, _mm_setzero_ps());
    return _mm_cvtss_f32(_mm_min_ps(positive, _mm_set_ss(0.2f)));
}

static FORCEINLINE Studio* Current(Animating* self)
{
    if (!self->studio && g_Models_14D4EC360->GetModel(self->model))
        LockStudio_140B4F170(self);
    Studio* studio = self->studio;
    return studio && studio->header ? studio : nullptr;
}

// @decomp va=0x140cc5b70 symbol=DispatchAnimEvents_140CC5B70 status=cleaned name=DispatchAnimEvents subsys=server_and_world
extern "C" void DispatchAnimEvents_140CC5B70(Animating* self, Handler* target)
{
    if (self->playbackRate == 0)
        return;
    Studio* studio = GetStudio_140B38A40(self);
    if (!studio || !HasSequences_14033D9C0(studio) || !Sequence_1401D1F80(studio, self->sequence)->count)
        return;

    float playback = self->playbackRate;
    float rate = CycleRate_140B4D060(self) * playback;
    float start = self->lastCycle;
    float end = self->cycle;
    if (!self->looping && self->finished)
        end = 1.01f;
    self->lastCycle = end;
    Event event;
    int index = 0;
    do
    {
        index = NextEvent_140B41750(studio, self->sequence, &event, start, end, index);
        if (!index)
            break;
        event.source = self;
        if (rate > 0)
        {
            float cycle = event.cycle;
            if (cycle > self->cycle)
                cycle -= 1.0;
            event.time = self->animTime + (cycle - self->cycle) / rate + Interval_140B4D220(self);
        }
        target->Call<0x900, void>(&event, self->sequence);
        Handler* actor = target->Call<0x240, Handler*>();
        if (actor && !actor->Call<0x2e8, bool>())
            Update_140CDF590(actor);
    } while (Current(self) == studio);
}
}
