// Source Engine audio/filesystem helper: applies cascaded biquad filtering to 160-sample voice frames.
#include "tier0/platform.h"

namespace {
struct Biquad
{
    u64 reserved;
    double b0, b1, b2, a1, a2;
    double padding[3];
    double delay1, delay2;

    FORCEINLINE double Filter(float input)
    {
        double output = input * b0 + delay1;
        delay1 = input * b1 + delay2 - output * a1;
        delay2 = input * b2 - output * a2;
        return output;
    }
};
}
extern "C" Biquad* g_VoiceFilter_1635975F8;
extern "C" Biquad* g_VoiceFilter_1635A3A88;
extern "C" Biquad* g_VoiceFilter_1635A3A80;

// @decomp va=0x140365580 symbol=FilterVoiceSamples_365580 status=cleaned name=FilterVoiceSamples subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FilterVoiceSamples_365580(s16* samples)
{
    Biquad* first = g_VoiceFilter_1635975F8;
    Biquad* second = g_VoiceFilter_1635A3A88;
    Biquad* third = g_VoiceFilter_1635A3A80;
    for (int i = 0; i < 160; ++i)
    {
        float a = static_cast<float>(first->Filter(static_cast<float>(samples[i])));
        float b = static_cast<float>(second->Filter(a));
        samples[i] = static_cast<s16>(third->Filter(b));
    }
}
