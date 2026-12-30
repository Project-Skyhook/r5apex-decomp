// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Renderable
{
    struct Table
    {
        void* reserved[16];
        void (*Draw)(Renderable*, void*, int, int, float);
    }* table;
};
struct Entity
{
    struct Table
    {
        void* beforeInterpolate[0x360 / 8];
        void (*Interpolate)(Entity*, float, void*, float);
        void* beforeShouldSkip[(0x4b8 - 0x368) / 8];
        bool (*ShouldSkip)(Entity*);
    }* table;
    byte pad0[8];
    Renderable render;
    byte pad1[0xc4 - 0x18];
    float fraction;
    byte pad2[0xd8 - 0xc8];
    void* history;
    byte pad3[8];
    void* recentHistory;
    byte pad4[0x454 - 0xf0];
    float updateTime;
    byte pad5[0x7fc - 0x458];
    bool forceDraw;
    byte pad6[0xe94 - 0x7fd];
    int frame;
    byte pad7[0xff0 - 0xe98];
    bool adjust;
    byte pad8[0x1038 - 0xff1];
    float initialFraction;
    float initialTime;
};
struct Globals { byte pad[0x14]; float previous, split, current; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    extern int g_Frame_14D4138D4;
    void Invalidate_1407D7E40(Entity*, int);
}
}

// @decomp va=0x1405f6d50 symbol=DrawAtTime_1405F6D50 status=cleaned name=DrawAtTime subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawAtTime_1405F6D50(Entity* self, void* context, float time)
{
    self->frame = g_Frame_14D4138D4 - 1;
    auto interpolate = self->table->Interpolate;
    Globals* globals = g_Globals_14171F448;
    if (time >= globals->split)
        interpolate(self, time, self->recentHistory, globals->current);
    else
        interpolate(self, time, self->history, globals->previous);

    if (self->adjust && (self->forceDraw || !self->table->ShouldSkip(self)))
    {
        float start = self->initialFraction;
        float current = self->fraction;
        if (start > current)
            start -= 1.0f;
        float endTime = self->updateTime;
        float startTime = self->initialTime;
        float fraction = start;
        const float zero = 0.0f;
        if (startTime == endTime)
        {
            if (time - endTime >= zero)
                fraction = current;
        }
        else
        {
            time -= startTime;
            time *= current - start;
            time /= endTime - startTime;
            time += start;
            fraction = time;
        }
        __m128 positive = _mm_max_ss(_mm_set_ss(fraction), _mm_setzero_ps());
        fraction = _mm_cvtss_f32(_mm_min_ss(positive, _mm_set_ss(1.0f)));
        if (current != fraction)
        {
            self->fraction = fraction;
            Invalidate_1407D7E40(self, 8);
        }
        self->render.table->Draw(&self->render, context, 0x100, 0xffff00, zero);
        if (self->fraction != current)
        {
            self->fraction = current;
            Invalidate_1407D7E40(self, 8);
        }
        return;
    }
    self->render.table->Draw(&self->render, context, 0x100, 0xffff00, 0.0f);
}
