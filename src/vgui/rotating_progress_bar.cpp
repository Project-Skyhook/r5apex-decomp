// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast

#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct ProgressBar
{
    byte reserved[0x284];
    float progress;
    byte settings[0x28];
    float startAngle;
    float endAngle;
    float angle;
    float speed;
    float maxStep;
};
}

// @decomp va=0x1404e2490 size=121 status=cleaned symbol=RotatingProgressBar_Advance name=RotatingProgressBar::Advance subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotatingProgressBar_Advance(ProgressBar* bar)
{
    const float step = bar->maxStep;
    const float start = bar->startAngle;
    const float p = _mm_cvtss_f32(_mm_sub_ss(_mm_load_ss(&bar->progress), _mm_setzero_ps()));
    const float end = bar->endAngle;
    const float range = end - start;
    const float target = start + range * p;
    const float diff = target - bar->angle;
    if (diff > step)
        bar->angle += step;
    else if (diff < -step)
        bar->angle -= step;
    else
        bar->angle = target;
}
