// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine networksystem: StartMediaCapture implementation.
#include "tier0/platform.h"
#include <emmintrin.h>
#include <math.h>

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

