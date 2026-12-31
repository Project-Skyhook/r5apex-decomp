#pragma once

#include "tier0/platform.h"

namespace RenderTexture
{
struct TextureDimensionsPage
{
    u8 bytes[128 * 0x58 + 2];
};

extern "C" u16 g_TexHandleBase_141322DF8;
extern "C" s16 g_TexPoolBase_141322F68;
extern "C" TextureDimensionsPage** g_TexPool_167200588;

struct Subresource
{
    const void* data;
    u32 rowPitch;
    u32 slicePitch;
};
extern "C" void CreateTexArray_140412EF0(
    u16* handles, int count, int width, int height, int depth, int format, int mipCount, int usage,
    int slices, u32 flags, const Subresource* data, int size, const char* name, int tag);
}
