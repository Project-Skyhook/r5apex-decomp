#pragma once

#include "tier0/platform.h"
#include <stddef.h>

namespace ImageFormat
{
struct Descriptor
{
    const char* name;
    byte bytes;
    byte reserved09[3];
    byte layout;
    byte reserved0D[2];
    byte flags;
};
static_assert(sizeof(Descriptor) == 16, "Image format descriptor size");
static_assert(offsetof(Descriptor, layout) == 0x0c, "Image layout offset");
static_assert(offsetof(Descriptor, flags) == 0x0f, "Image flags offset");
extern "C" const Descriptor g_Formats_141716900[128];
}

extern "C" s32 MemoryRequired_1401BFCD0(s32 width, s32 height, s32 depth, s32 mipCount, s32 format, s32* outHeight);

extern "C" int ImageLoader_GetNumMipMapLevels(int width, int height, int depth);
