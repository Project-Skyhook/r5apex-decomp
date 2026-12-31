#pragma once

#include "tier0/platform.h"

namespace ImageFormat
{
struct Descriptor
{
    const char* name;
    byte bytes;
    byte state[6];
    byte flags;
};
static_assert(sizeof(Descriptor) == 16, "Image format descriptor size");
extern "C" const Descriptor g_Formats_141716900[128];
}

extern "C" s32 MemoryRequired_1401BFCD0(s32 width, s32 height, s32 depth, s32 mipCount, s32 format, s32* outHeight);
