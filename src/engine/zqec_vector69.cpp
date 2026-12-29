// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"
struct Writer
{
    unsigned* data;
    int bytes, bits, pos;
    bool overflow, assertOverflow;
    const char* name;
};
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static FORCEINLINE void WriteUnsigned(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->pos + bits > writer->bits)
    {
        writer->pos = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->pos >> 5;
    unsigned offset = writer->pos & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->pos += bits;
}
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    WriteUnsigned(writer, value, bits);
}

__declspec(dllexport) DECOMP_NOINLINE void WriteVectorBits(Writer* writer, unsigned value, int bits)
{
    WriteCheckedBits_1401F9620(writer, value, bits);
}


#include <math.h>
extern "C" Writer* g_Writer_14D4ECAF0;
extern "C" __declspec(noalias) float Floor_141201848(float);

static FORCEINLINE u32 Quantize(float value)
{
    int code = int(Floor_141201848((value - (-0.7071068286895752f)) * 722.6630859375f + 0.5f));
    if (code < 0)
        return 0;
    return code > 1023 ? 1023 : code;
}

struct Vector
{
    float x, y, z;
};

// @decomp va=0x14046d9f0 symbol=WriteVector_14046D9F0 status=matched name=sub_14046d9f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void WriteVector_14046D9F0(void*, const Vector* vector)
{
    Writer* writer = g_Writer_14D4ECAF0;
    float x = vector->x;
    float y = vector->y;
    float ax = float(fabs(double(x)));
    float ay = float(fabs(double(y)));
    float z = _mm_cvtss_f32(_mm_load_ss(&vector->z));
    float az = float(fabs(double(z)));
    float first, second;
    if (ax > ay)
    {
        if (ax > az)
        {
            WriteCheckedBits_1401F9620(writer, !(x >= 0.f), 3);
            first = *reinterpret_cast<const volatile float*>(&vector->y);
            second = vector->z;
        }
        else
        {
            WriteCheckedBits_1401F9620(writer, 4 + !(z >= 0.f), 3);
            first = vector->x;
            second = *reinterpret_cast<const volatile float*>(&vector->y);
        }
    }
    else if (ay > az)
    {
        WriteCheckedBits_1401F9620(writer, 2 + !(y >= 0.f), 3);
        first = vector->x;
        second = vector->z;
    }
    else
    {
        WriteCheckedBits_1401F9620(writer, 4 + !(z >= 0.f), 3);
        first = vector->x;
        second = *reinterpret_cast<const volatile float*>(&vector->y);
    }
    WriteUnsigned(writer, Quantize(first), 10);
    WriteUnsigned(writer, Quantize(second), 10);
}
