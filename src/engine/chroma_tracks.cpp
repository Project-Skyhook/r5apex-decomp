// Build the transition, loop and pulse frames for keyboard lighting.
// @decomp-flags /d2SSAOptimizerCFG- /d2SSAOptimizer-
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <string.h>

namespace
{
struct Point { float x, y; };
struct Layout { const float *x, *y, *width, *height; };
struct Frame
{
    u64 colors[30];

    byte* Values() { return reinterpret_cast<byte*>(colors); }
};
struct Track
{
    int count;
    float length;
    int rate;
    Frame* frames;
};
static FORCEINLINE void WriteKey(Frame* frames, int i, int key, byte value)
{
    auto* row = frames + i;
    row->Values()[key] = value;
}

using Curve = float (*)(const Point&, float);

extern "C" Track g_Transitions_16709DF20[];
extern "C" Track g_Loops_16709DDE0[];
extern "C" Track g_Waves_1670A23F0[];
extern "C" Layout g_Keys_1417195F0;
extern "C" Layout g_Grid_141719C10;
extern "C" Layout g_Alternate_141718D00;
extern "C" int g_KeyBase_141719984;
extern "C" void Chroma_AllocateFrames_1402B4E20(Track*, float, int);
extern "C" void Chroma_Sample_1402B4C50(float, byte*, const Layout*, int, Curve);
extern "C" float Curve_1402B3800(const Point&, float);
extern "C" float Curve_1402B3810(const Point&, float);
extern "C" float Curve_1402B38D0(const Point&, float);
extern "C" float Curve_1402B3940(const Point&, float);
extern "C" float Curve_1402B3970(const Point&, float);
extern "C" float Curve_1402B39C0(const Point&, float);
extern "C" float Curve_1402B3A10(const Point&, float);
extern "C" float Curve_1402B9CB0(const Point&, float);
extern "C" float Curve_1402B9D20(const Point&, float);
extern "C" float Curve_1402B9D90(const Point&, float);
extern "C" float Curve_1402B4010(const Point&, float);
extern "C" float Curve_1402B41D0(const Point&, float);
extern "C" float Curve_1402B4380(const Point&, float);
extern "C" float Curve_1402B43A0(const Point&, float);
extern "C" float Curve_1402B43C0(const Point&, float);
extern "C" float Curve_1402B9E00(const Point&, float);
extern "C" float Curve_1402B9F00(const Point&, float);
extern "C" float Curve_1402B9FF0(const Point&, float);
extern "C" float Curve_1402B44D0(const Point&, float);
extern "C" float Curve_1402B4540(const Point&, float);
extern "C" float Curve_1402B49C0(const Point&, float);
extern "C" float LoopRamp_1402B3800(const Point&, float);
extern "C" float Curve_1402B3FE0(const Point&, float);
extern "C" float Curve_1402B3A80(const Point&, float);
extern "C" float Curve_1402B3AC0(const Point&, float);
extern "C" float Curve_1402B3B20(const Point&, float);
extern "C" float Curve_1402B3B90(const Point&, float);
extern "C" float Curve_1402B3CB0(const Point&, float);
extern "C" float Curve_1402B3F50(const Point&, float);

static FORCEINLINE void SampleTrack(Track& track, float duration, int rate, Curve curve, Layout* grid)
{
    Chroma_AllocateFrames_1402B4E20(&track, duration, rate);
    for (int i = 0; i < track.count; ++i)
    {
        byte* frame = PointerOps::ThroughCarry(track.frames[i].Values());
        float t = (float(i) + 0.5f) / float(track.count);
        Chroma_Sample_1402B4C50(t, frame, &g_Keys_1417195F0, 132, curve);
        if (grid)
            Chroma_Sample_1402B4C50(t, frame + 132, grid, 108, curve);
        else
            memset(frame + 132, 0, 108);
    }
}

static FORCEINLINE unsigned KeySeed(unsigned key)
{
    unsigned h = _rotl(key * 0xcc9e2d51u, 15) * 0x1b873593u;
    h = _rotl(h, 13) * 5 + 0xe6546b64u;
    h ^= 4;
    h = (h ^ (h >> 16)) * 0x85ebca6bu;
    h = (h ^ (h >> 13)) * 0xc2b2ae35u;
    return h ^ (h >> 16);
}
}

// @decomp va=0x1402b4ec0 symbol=Chroma_InitTracks status=cleaned name=Chroma::InitTracks subsys=engine_core
extern "C" DECOMP_NOINLINE void Chroma_InitTracks()
{
    SampleTrack(g_Transitions_16709DF20[0], 1.0f, 60, Curve_1402B3800, &g_Grid_141719C10);
    SampleTrack(g_Transitions_16709DF20[1], 2.0f, 30, Curve_1402B3810, &g_Grid_141719C10);
    SampleTrack(g_Transitions_16709DF20[2], 1.0f, 60, Curve_1402B38D0, &g_Alternate_141718D00);
    SampleTrack(g_Transitions_16709DF20[3], 1.0f, 30, Curve_1402B3940, &g_Grid_141719C10);
    SampleTrack(g_Transitions_16709DF20[4], 1.0f, 30, Curve_1402B3970, &g_Grid_141719C10);
    SampleTrack(g_Transitions_16709DF20[5], 1.0f, 60, Curve_1402B39C0, &g_Alternate_141718D00);
    SampleTrack(g_Transitions_16709DF20[6], 1.0f, 30, Curve_1402B3A10, &g_Grid_141719C10);
    SampleTrack(g_Transitions_16709DF20[7], 1.0f, 30, Curve_1402B9CB0, &g_Grid_141719C10);
    SampleTrack(g_Transitions_16709DF20[8], 1.0f, 30, Curve_1402B9D20, &g_Grid_141719C10);
    SampleTrack(g_Transitions_16709DF20[9], 1.0f, 30, Curve_1402B9D90, &g_Grid_141719C10);

    SampleTrack(g_Loops_16709DDE0[0], 12.0f, 15, Curve_1402B4010, &g_Grid_141719C10);
    SampleTrack(g_Loops_16709DDE0[1], 8.0f, 30, Curve_1402B41D0, &g_Grid_141719C10);
    SampleTrack(g_Loops_16709DDE0[2], 1.0f, 1, Curve_1402B4380, &g_Alternate_141718D00);
    SampleTrack(g_Loops_16709DDE0[3], 1.0f, 1, Curve_1402B43A0, &g_Grid_141719C10);
    SampleTrack(g_Loops_16709DDE0[4], 8.0f, 30, Curve_1402B43C0, &g_Grid_141719C10);
    SampleTrack(g_Loops_16709DDE0[5], 0.8f, 30, Curve_1402B9E00, &g_Grid_141719C10);
    SampleTrack(g_Loops_16709DDE0[6], 0.8f, 30, Curve_1402B9F00, &g_Grid_141719C10);
    SampleTrack(g_Loops_16709DDE0[7], 0.8f, 30, Curve_1402B9FF0, &g_Grid_141719C10);
    SampleTrack(g_Loops_16709DDE0[9], 5.0f, 60, Curve_1402B44D0, &g_Alternate_141718D00);
    SampleTrack(g_Loops_16709DDE0[10], 3.0f, 30, Curve_1402B4540, nullptr);
    SampleTrack(g_Loops_16709DDE0[11], 5.0f, 30, Curve_1402B49C0, &g_Grid_141719C10);
    SampleTrack(g_Loops_16709DDE0[12], 1.0f, 30, LoopRamp_1402B3800, &g_Grid_141719C10);

    SampleTrack(g_Waves_1670A23F0[0], 1.0f, 30, Curve_1402B3FE0, &g_Grid_141719C10);
    SampleTrack(g_Waves_1670A23F0[1], 1.0f, 60, Curve_1402B3A80, &g_Grid_141719C10);
    SampleTrack(g_Waves_1670A23F0[2], 1.0f, 60, Curve_1402B3AC0, &g_Grid_141719C10);
    SampleTrack(g_Waves_1670A23F0[3], 1.0f, 60, Curve_1402B3B20, &g_Grid_141719C10);
    SampleTrack(g_Waves_1670A23F0[4], 1.0f, 60, Curve_1402B3B90, &g_Grid_141719C10);
    SampleTrack(g_Waves_1670A23F0[5], 2.0f, 60, Curve_1402B3CB0, &g_Grid_141719C10);
    SampleTrack(g_Waves_1670A23F0[7], 1.0f, 60, Curve_1402B3F50, &g_Grid_141719C10);

    Track& highlight = g_Loops_16709DDE0[8];
    Chroma_AllocateFrames_1402B4E20(&highlight, 1.0f, 1);
    Frame& frame = highlight.frames[0];
    for (int i = 0; i < 30; ++i)
        frame.colors[i] = 0;
    byte* keys = frame.Values();
    keys[g_KeyBase_141719984 + 94] = 255;
    keys[g_KeyBase_141719984 + 97] = 255;
    keys[g_KeyBase_141719984 + 71] = 255;
    keys[g_KeyBase_141719984 + 72] = 255;
    keys[g_KeyBase_141719984 + 74] = 255;
    keys[g_KeyBase_141719984 + 75] = 255;
    keys[ptrdiff_t(g_KeyBase_141719984) + 50] = 255;
    keys[ptrdiff_t(g_KeyBase_141719984) + 51] = 255;
    keys[ptrdiff_t(g_KeyBase_141719984) + 52] = 255;
    keys[ptrdiff_t(g_KeyBase_141719984) + 53] = 255;
    keys[g_KeyBase_141719984 + 29] = 255;
    keys[g_KeyBase_141719984 + 30] = 255;
    keys[g_KeyBase_141719984 + 31] = 255;
    keys[g_KeyBase_141719984 + 7] = 255;
    keys[g_KeyBase_141719984 + 8] = 255;

    Track& pulse = g_Waves_1670A23F0[6];
    Chroma_AllocateFrames_1402B4E20(&pulse, 1.0f, 60);
    for (int k = 0; k < 240; ++k)
    {
        float start = float(KeySeed(k) & 1023) * 0.85f / 1024.0f;
        for (int i = 0; i < pulse.count; ++i)
        {
            float t = (i + 0.5f) / pulse.count;
            if (t < start || t > start + 0.15f)
                WriteKey(pulse.frames, i, k, 0);
            else
            {
                float phase = (t - start) / 0.15f;
                float value = phase < 0.1f ? phase / 0.1f : phase < 0.4f ? 1.0f : (1.0f - phase) / 0.6f;
                WriteKey(pulse.frames, i, k, byte(int(value * 255 + 0.5f)));
            }
        }
    }
}
