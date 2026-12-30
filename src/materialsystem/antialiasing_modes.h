#pragma once

#include "tier0/platform.h"

struct AntiAliasingMode
{
    u32 id;
    u32 vendorId;
    u32 sampleCount;
    u32 requiredQuality;
    char name[24];
};
static_assert(sizeof(AntiAliasingMode) == 0x28, "AntiAliasingMode");

extern "C" const AntiAliasingMode g_AntiAliasingModes_14171AC70[];
extern "C" bool SupportsAntiAliasingMode_140405E40(u8 mode);
