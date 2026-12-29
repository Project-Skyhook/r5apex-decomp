// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine networksystem: EncodeSnapshotVector implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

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

// @decomp va=0x140338ef0 symbol=EncodeSnapshotVector_140338EF0 status=matched name=EncodeSnapshotVector subsys=network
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
