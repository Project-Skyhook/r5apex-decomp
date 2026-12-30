// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>
#include <math.h>

// --- Merged from nt1_get_channel_sample_large.cpp ---
namespace src_u0 {
// Source Engine networksystem: GetGlyphAdvance implementation.

namespace
{
struct Glyph
{
    float advance;
    u16 first;
    byte reserved[0x1a];
};

struct KerningPair
{
    u32 previousCodePoint;
    float delta;
};

struct FontAdvanceTable
{
    byte reserved[0x50];
    const Glyph* glyphs;
    const KerningPair* kerning;
};

extern "C" FontAdvanceTable* g_Fonts[];
extern "C" u32 FindFontGlyph_1402F4BC0(const void*, u32);

FORCEINLINE float FindKerningAdjustment(const FontAdvanceTable* font, const Glyph* glyph, u32 previousCodePoint)
{
    const u16 last = glyph[1].first;
    for (u16 i = glyph->first; i < last; ++i)
    {
        if (font->kerning[i].previousCodePoint == previousCodePoint)
            return font->kerning[i].delta;
    }
    return 0.0f;
}
}

// @decomp va=0x1402f5060 symbol=GetGlyphAdvance_1402F5060 status=cleaned name=GetGlyphAdvance subsys=network
extern "C" DECOMP_NOINLINE float GetGlyphAdvance_1402F5060(u32 previousCodePoint, u32 codePoint, u16 fontIndex)
{
    const auto* font = g_Fonts[fontIndex];
    const u32 glyphIndex = FindFontGlyph_1402F4BC0(font, codePoint);
    const auto* glyph = font->glyphs + glyphIndex;
    return FindKerningAdjustment(font, glyph, previousCodePoint) + glyph->advance;
}
} // namespace src_u0

// --- Merged from nt1_point_cone_large.cpp ---
namespace src_u1 {
// Source Engine networksystem: PointInCone implementation.

namespace
{
struct Vec3
{
    float x, y, z;
};
}

// @decomp va=0x1403190e0 symbol=PointInCone_1403190E0 status=cleaned name=PointInCone subsys=network
extern "C" DECOMP_NOINLINE bool PointInCone_1403190E0(
    const Vec3* point, const Vec3* origin, const Vec3* axis, float cosine, float height)
{
    float x = point->x - origin->x;
    float y = point->y - origin->y;
    float z = point->z - origin->z;
    float dot = x * axis->x + y * axis->y + z * axis->z;
    if (dot > height || dot <= 0.0f)
        return false;
    return dot * dot > (x * x + y * y + z * z) * (cosine * cosine);
}
} // namespace src_u1

// --- Merged from nt1_radial_intensity_large.cpp ---
namespace src_u2 {
// Source Engine networksystem: RadialIntensityLeft, RadialIntensityCenter, and RadialIntensityRight implementations.

extern "C" float Sqrt_141203A58(float);

template<int CenterX>
static FORCEINLINE float RadialIntensity(const float* point, float time)
{
    const float x = point[0] - CenterX;
    const float y = point[1] - 8.0f;
    const float distance = Sqrt_141203A58(y * y + x * x);
    const float intensity = time * 14.0f - distance;
    return _mm_cvtss_f32(_mm_min_ss(
        _mm_max_ss(_mm_set_ss(intensity), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}

// @decomp va=0x1402b9cb0 symbol=RadialIntensityLeft_1402B9CB0 status=cleaned name=RadialIntensityLeft subsys=network
extern "C" DECOMP_NOINLINE float RadialIntensityLeft_1402B9CB0(const float* point, float time)
{
    return RadialIntensity<3>(point, time);
}

// @decomp va=0x1402b9d20 symbol=RadialIntensityCenter_1402B9D20 status=cleaned name=RadialIntensityCenter subsys=network
extern "C" DECOMP_NOINLINE float RadialIntensityCenter_1402B9D20(const float* point, float time)
{
    return RadialIntensity<11>(point, time);
}

// @decomp va=0x1402b9d90 symbol=RadialIntensityRight_1402B9D90 status=cleaned name=RadialIntensityRight subsys=network
extern "C" DECOMP_NOINLINE float RadialIntensityRight_1402B9D90(const float* point, float time)
{
    return RadialIntensity<19>(point, time);
}
} // namespace src_u2

// --- Merged from nt1_ray_sphere_large.cpp ---
namespace src_u3 {
// Source Engine networksystem: IntersectRaySphere implementation.

namespace
{
struct Vec3
{
    float x, y, z;
};
}

// @decomp va=0x140318d10 symbol=IntersectRaySphere_140318D10 status=cleaned name=IntersectRaySphere subsys=network
extern "C" DECOMP_NOINLINE bool IntersectRaySphere_140318D10(
    const Vec3* start, const Vec3* delta, const Vec3* center, float radius, float tolerance)
{
    radius += tolerance;
    float t = (center->x - start->x) * delta->x + (center->y - start->y) * delta->y +
              (center->z - start->z) * delta->z;
    if (t <= 0.0f)
        t = 0.0f;
    else
    {
        float lengthSq = delta->x * delta->x + delta->y * delta->y + delta->z * delta->z;
        t = t > lengthSq ? 1.0f : t / lengthSq;
    }
    float x = start->x + delta->x * t - center->x;
    float y = start->y + delta->y * t - center->y;
    float z = start->z + delta->z * t - center->z;
    return x * x + y * y + z * z <= radius * radius;
}
} // namespace src_u3

// --- Merged from nt1_snapshot_encode_float_large.cpp ---
namespace src_u4 {
// Source Engine networksystem: EncodeSnapshotFloat implementation.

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

extern "C" bool EncodeSpecialSnapshotFloat_140338B90(const Encoding*, int, float, SnapshotWords*);
}

// @decomp va=0x140338d70 symbol=EncodeSnapshotFloat_140338D70 status=cleaned name=EncodeSnapshotFloat subsys=network
extern "C" DECOMP_NOINLINE void EncodeSnapshotFloat_140338D70(const void* info, float value, void* buffer)
{
    const auto* encoding = static_cast<const Encoding*>(info);
    auto* output = static_cast<SnapshotWords*>(buffer);
    if (EncodeSpecialSnapshotFloat_140338B90(encoding, encoding->flags, value, output))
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
} // namespace src_u4

// --- Merged from nt1_snapshot_vector2_large.cpp ---
namespace src_u5 {
// Source Engine networksystem: EncodeSnapshotVector2 implementation.

extern "C" void EncodeSnapshotFloat_140338D70(const void*, float, void*);

// @decomp va=0x140338e80 symbol=EncodeSnapshotVector2_140338E80 status=cleaned name=EncodeSnapshotVector2 subsys=network
extern "C" DECOMP_NOINLINE void EncodeSnapshotVector2_140338E80(
    void*, const float* vector, const void* encoding, void* output, void*, int* isZero)
{
    *isZero = vector[0] == 0.0f && vector[1] == 0.0f;
    EncodeSnapshotFloat_140338D70(encoding, vector[0], output);
    EncodeSnapshotFloat_140338D70(encoding, vector[1], output);
}
} // namespace src_u5

// --- Merged from nt1_start_media_capture_large.cpp ---
namespace src_u6 {
// Source Engine networksystem: StartMediaCapture implementation.

namespace
{
struct CaptureRate
{
    struct Methods
    {
        void* reserved[15];
        void (*Set)(CaptureRate*, float);
    }* methods;
    byte reserved[0x60];
    volatile float value;
};

struct CaptureSettings
{
    char file[256];
    char pathID[256];
    int rate;
    int rateScale;
    int width;
    int height;
    int sampleRate;
    int sampleBits;
    int channels;
    bool video;
};

struct CaptureSystem
{
    struct Methods
    {
        void* reserved[9];
        u16 (*Start)(CaptureSystem*, const CaptureSettings&);
    }* methods;
};

extern "C" CaptureRate* g_CaptureRate_14173D908;
extern "C" float g_PreviousCaptureRate_14B3CB768;
extern "C" char g_CaptureFile_141809670[256];
extern "C" unsigned g_CaptureFrame_141809770;
extern "C" unsigned g_CaptureFlags_141809774;
extern "C" unsigned g_CaptureQuality_141809778;
extern "C" CaptureSystem* g_CaptureSystem_14C119A60;
extern "C" u16 g_CaptureHandle_14171A088;
extern "C" char* CopyBoundedString_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x1402c0180 symbol=StartMediaCapture_1402C0180 status=cleaned name=StartMediaCapture subsys=network
extern "C" DECOMP_NOINLINE void StartMediaCapture_1402C0180(const char* file, unsigned flags, int width, int height, float rate, unsigned quality)
{
    auto* captureRate = g_CaptureRate_14173D908;
    const float oldRate = captureRate->value;
    auto* methods = captureRate->methods;
    g_PreviousCaptureRate_14B3CB768 = oldRate;
    methods->Set(captureRate, rate);

    g_CaptureFile_141809670[0] = 0;
    g_CaptureFrame_141809770 = 0;
    g_CaptureFlags_141809774 = 5;
    g_CaptureQuality_141809778 = 50;
    CopyBoundedString_1411BD6D0(g_CaptureFile_141809670, file, sizeof(g_CaptureFile_141809670));
    g_CaptureQuality_141809778 = quality;
    g_CaptureFile_141809670[255] = 0;
    g_CaptureFlags_141809774 = flags;

    if ((static_cast<u8>(flags >> 1) % 2) || (static_cast<u8>(flags >> 3) % 2))
    {
        CaptureSettings settings;
        settings.rate = 0;
        settings.rateScale = 1;
        settings.width = 0;
        settings.height = 0;
        settings.sampleRate = 0;
        settings.sampleBits = 0;
        settings.channels = 0;
        settings.video = true;
        settings.file[0] = 0;
        CopyBoundedString_1411BD6D0(settings.file, file, sizeof(settings.file));
        settings.file[255] = 0;
        CopyBoundedString_1411BD6D0(settings.pathID, "MOD", sizeof(settings.pathID));
        int rateValue = _mm_cvtss_si32(_mm_set_ss(rate));
        settings.pathID[255] = 0;
        settings.channels = 2;
        settings.sampleBits = 16;
        settings.sampleRate = 44100;
        settings.width = width;
        settings.height = height;

        if (static_cast<float>(fabs(static_cast<double>(static_cast<float>(rateValue) - rate))) < 0.001f)
            settings.rateScale = 1;
        else
        {
            const float scaledRate = rate * 1001.0f;
            const float adjustedRate = scaledRate / 1000.0f;
            const int integerRate = _mm_cvtss_si32(_mm_set_ss(adjustedRate));
            if (static_cast<float>(fabs(static_cast<double>(static_cast<float>(integerRate) - adjustedRate))) < 0.001f)
            {
                settings.rateScale = 1001;
                rateValue = _mm_cvtss_si32(_mm_set_ss(scaledRate));
            }
            else
            {
                settings.rateScale = 1000;
                rateValue = _mm_cvtss_si32(_mm_set_ss(rate * 1000.0f));
            }
        }
        settings.rate = rateValue;
        g_CaptureHandle_14171A088 = g_CaptureSystem_14C119A60->methods->Start(g_CaptureSystem_14C119A60, settings);
    }
}
} // namespace src_u6

extern "C" void EncodeSnapshotFloat_140338D70(const void*, float, void*);

struct NetField;
struct NetWriter
{
    u32* words;
    int capacity;
    u32 position;
};
struct EncodeStats
{
    int isZero;
    int bits;
};

// @decomp va=0x140338e10 symbol=Encode_140338E10 status=cleaned name=EncodeFloat subsys=network
extern "C" DECOMP_NOINLINE void Encode_140338E10(void*, const void* data, NetField* field, NetWriter* writer, int, EncodeStats* stats)
{
    const float* value = static_cast<const float*>(data);
    stats->isZero = *value == 0.0f;
    EncodeSnapshotFloat_140338D70(field, *value, writer);
}

// @decomp va=0x140338e40 symbol=Encode_140338E40 status=cleaned name=EncodeRawFloat subsys=network
extern "C" DECOMP_NOINLINE void Encode_140338E40(void*, const void* data, NetField*, NetWriter* writer, int, EncodeStats* stats)
{
    const float* value = static_cast<const float*>(data);
    writer->words[writer->position] = *static_cast<const u32*>(data);
    ++writer->position;
    stats->isZero = *value == 0.0f;
}
