// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

// --- Merged from zqnt_vec.cpp ---
namespace src_m0 {
// Source Engine networksystem: EncodeSnapshotVector implementation.

namespace
{
struct Encoding
{
    int type;
    int bits;
    byte reserved[8];
    float low;
    float high;
    byte pad[0x38];
    float scale;
    byte pad2[4];
    int flags;
};

struct SnapshotWords
{
    u32* words;
    int capacity;
    u32 count;
};

// The special encoder ignores the first argument slot.
extern "C" bool EncodeSpecialSnapshotFloat_140338B90(int, int, float, SnapshotWords*);
}


extern "C" void EncodeSnapshotFloat_140338D70(const void*, float, void*);
extern "C" __declspec(noalias) float Floor_141201848(float);

static FORCEINLINE void EncodeFirst(int zero, const Encoding* encoding, float value, SnapshotWords* output)
{
    if (EncodeSpecialSnapshotFloat_140338B90(zero, encoding->flags, value, output))
        return;

    u32 encoded;
    const float low = encoding->low;
    if (value < low)
        encoded = 0;
    else
    {
        const float high = encoding->high;
        if (value > high)
        {
            encoded = (1u << encoding->bits) - 1;
            if ((encoding->flags & 0x40008) == 0x40008 && (value - high) * encoding->scale > 0.5f)
                encoded = 0;
        }
        else
        {
            encoded = static_cast<u32>(_mm_cvtss_si64(_mm_set_ss((value - low) * encoding->scale)));
        }
    }

    output->words[output->count++] = encoded;
}

static FORCEINLINE u32 Quantize(float value)
{
    int code = int(Floor_141201848((value - (-0.7071068286895752f)) * 722.6630859375f + 0.5f));
    if (code < 0)
        return 0;
    return code > 1023 ? 1023 : code;
}

// @decomp va=0x140338ef0 symbol=EncodeSnapshotVector_140338EF0 status=cleaned name=EncodeSnapshotVector subsys=network
extern "C" DECOMP_NOINLINE void EncodeSnapshotVector_140338EF0(
    void*, const float* vector, const Encoding* encoding, SnapshotWords* output, void*, int* isZero)
{
    int zero = vector[0] == 0.0f && vector[1] == 0.0f && vector[2] == 0.0f;
    *isZero = zero;
    if (!(encoding->flags & 0x20))
    {
        EncodeFirst(zero, encoding, vector[0], output);
        EncodeSnapshotFloat_140338D70(encoding, vector[1], output);
        EncodeSnapshotFloat_140338D70(encoding, vector[2], output);
        return;
    }
    float x = vector[0];
    float y = vector[1], z = vector[2];
    float ax = float(fabs(double(x)));
    float ay = float(fabs(double(y)));
    float az = float(fabs(double(z)));
    unsigned axis;
    // Store the dominant axis and its sign, then quantize the other two components.
    if (ax > ay)
    {
        if (ax > az)
        {
            axis = !(x >= 0.f);
            x = y;
        }
        else
        {
            axis = 4 + !(z >= 0.f);
            z = y;
        }
    }
    else if (ay > az)
    {
        axis = 2 + !(y >= 0.f);
    }
    else
    {
        axis = 4 + !(z >= 0.f);
        z = y;
    }
    output->words[output->count++] = axis;
    u32 first = Quantize(x);
    _ReadBarrier();
    output->words[output->count++] = first;
    output->words[output->count++] = Quantize(z);
}
} // namespace src_m0

// --- Merged from zqsl_slot.cpp ---
namespace src_m1 {
namespace
{
struct Entry
{
    float startTime;
    byte reserved[0x10];
    float endTime;
    int flags;
    int key;
    byte data[0x30];
};
static_assert(sizeof(Entry) == 80, "Entry layout");

struct Setting
{
    byte reserved[0x6c];
    int enabled;
};

extern "C" Entry g_Entries_16073A2D0[32];
extern "C" Setting* g_AllowReplacement_141808808;
extern "C" bool g_UseOverlayTicks_141822D48;
extern "C" float g_OverlayTickInterval_141740D60;
extern "C" int g_OverlayTick_14180A1D4;
extern "C" float g_OverlayTime_14180A140;
}

// @decomp va=0x1402c0980 symbol=FindOverlaySlot_1402C0980 status=cleaned name=FindOverlaySlot subsys=network
extern "C" DECOMP_NOINLINE int FindOverlaySlot_1402C0980(void*, void*, int key)
{
    if (key)
    {
        for (int i = 0; i < 32; ++i)
        {
            if (g_Entries_16073A2D0[i].key == key)
                return i;
        }
    }

    const float now = g_UseOverlayTicks_141822D48
        ? g_OverlayTick_14180A1D4 * g_OverlayTickInterval_141740D60
        : g_OverlayTime_14180A140;
    for (int i = 0; i < 32; ++i)
    {
        if (g_Entries_16073A2D0[i].endTime < now)
            return i;
    }

    if (g_AllowReplacement_141808808->enabled && key < 0x64000000)
    {
        int oldest = -1;
        float time = 0;
        for (int i = 1; i < 32; ++i)
        {
            if (g_Entries_16073A2D0[i].key >= 0x64000000 && (time == 0 || g_Entries_16073A2D0[i].startTime < time))
            {
                time = g_Entries_16073A2D0[i].startTime;
                oldest = i;
            }
        }
        if (oldest != -1)
            return oldest;
    }
    return 0;
}
} // namespace src_m1
