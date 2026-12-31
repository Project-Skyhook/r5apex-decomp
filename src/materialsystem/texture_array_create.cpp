// @decomp-flags /d2SSAOptimizer-
#include "render_texture_array.h"

using namespace RenderTexture;

namespace
{
extern "C" u32 g_TextureArrayCount_14D403070;
extern "C" void AllocateHandles_140412D40(u16*, s64);
extern "C" void CreateTexture_1404126D0(u16, int, int, int, int, int, int, int, u32, const Subresource*, int, const char*, byte);
}

// @decomp va=0x140412ef0 symbol=CreateTexArray_140412EF0 status=cleaned name=CreateTexArray subsys=rendering
extern "C" DECOMP_NOINLINE void CreateTexArray_140412EF0(
    u16* handles, int count, int width, int height, int depth, int format, int mipCount, int usage,
    int slices, u32 flags, const Subresource* data, int size, const char* name, int inputTag)
{
    const byte tag = static_cast<byte>(inputTag);
    ++g_TextureArrayCount_14D403070;
    if (flags & 128)
        flags &= ~128u;
    else
        AllocateHandles_140412D40(handles, count);

    const int stride = (flags & 1 ? 6 : 1) * mipCount * slices;
    for (s64 i = 0; i < count; ++i)
    {
        u32 textureFlags = flags;
        const Subresource* source;
        if (data)
        {
            flags |= 0x2000;
            const size_t offset = static_cast<u32>(stride) * i;
            const auto* current = data + offset;
            if (i <= 0)
                flags = textureFlags;
            source = current;
        }
        else
            source = nullptr;
        CreateTexture_1404126D0(handles[i], width, height, depth, format, mipCount, usage, slices,
                               flags, source, size, name, tag);
    }
}
