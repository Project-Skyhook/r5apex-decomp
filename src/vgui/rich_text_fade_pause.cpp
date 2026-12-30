#include "tier0/pointer_bits.h"
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Clock
{
    struct Methods
    {
        void* pad00[5];
        double (*GetTime)(Clock*);
    }* methods;
};

extern "C" Clock* g_Clock_14D40B370;

struct Color
{
    byte r, g, b, a;
};

struct Format
{
    Color color;
    int style;
    float end;
    float duration;
    float delay;
    int alpha;
    int index;
};
static_assert(sizeof(Format) == 28, "Text run size");
struct RichText
{
    byte pad00[0x288];
    bool paused;
    byte pad289[0x1f];
    int length;
    byte pad2AC[0x24];
    Format* runs;
    byte pad2D8[0x10];
    int count;
};
static FORCEINLINE double CurrentTime()
{
    return g_Clock_14D40B370->methods->GetTime(g_Clock_14D40B370);
}
}

// @decomp va=0x1404dc5e0 symbol=RichText_SetFadePaused status=cleaned name=RichText::SetFadePaused subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_SetFadePaused(RichText* self, bool pause, bool onlyExpired, float delay)
{
    self->paused = pause;
    if (pause)
        return;
    for (int i = 1; i < self->count; ++i)
    {
        Format* runs = self->runs;

        if (onlyExpired == true)
        {
            double finish = PointerOps::ThroughCarry(runs)[i].end;
            if (finish >= CurrentTime())
                continue;
        }
        if (delay == -1.0f)
            delay = self->runs[i].delay;
        auto& run = self->runs[i];
        run.end = float(CurrentTime() + delay);
    }
}
