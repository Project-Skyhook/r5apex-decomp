// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

struct QuantizedTimeGlobals
{
    u8 prefix[0x10];
    float currentTime;
    u8 padding[0x78 - 0x14];
    short* dirtyFlags;
};

extern "C" QuantizedTimeGlobals* g_pGlobals_14d4ec368;
extern "C" float floorf_141201848(float value);

// @decomp va=0x140b4e700 symbol=Entity_UpdateQuantizedTime_140B4E700 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void Entity_UpdateQuantizedTime_140B4E700(u8* self)
{
    auto* globals = g_pGlobals_14d4ec368;
    auto& time = *reinterpret_cast<float*>(self + 0xfec);
    const float now = _mm_cvtss_f32(_mm_set_ss(globals->currentTime));
    const float previous = *reinterpret_cast<const float*>(self + 0xfec);
    const float fine = *reinterpret_cast<const float*>(self + 0xfe4);
    const short dirtyMask = 0x200;
    if (previous != now)
    {
        const short index = *reinterpret_cast<const short*>(self + 0x58);
        if (index != -1)
        {
            _InterlockedOr16(&globals->dirtyFlags[static_cast<s64>(index) + 0x20], dirtyMask);
            globals = g_pGlobals_14d4ec368;
        }
        time = now;
    }

    const float quantized = floorf_141201848(fine * 1023.0f + 0.5f) / 1023.0f;
    auto& field = *reinterpret_cast<float*>(self + 0xff0);
    if (field != quantized)
    {
        const short index = *reinterpret_cast<const short*>(self + 0x58);
        if (index != -1)
            _InterlockedOr16(&globals->dirtyFlags[static_cast<s64>(index) + 0x20], dirtyMask);
        field = quantized;
    }
}
