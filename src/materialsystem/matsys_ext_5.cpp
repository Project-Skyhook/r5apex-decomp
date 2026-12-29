// Source Engine materialsystem: TexAlloc implementation.
#include "tier0/platform.h"
#include <cstring>
#include <emmintrin.h>
#include <intrin.h>

namespace
{
struct Texture
{
    u8 reserved00[0x14];
    u32 flags;
    u32 stateFlags;
    u8 reserved1C[8];
    int format;
    u16 width;
    u16 height;
    u16 depth;
    u16 mipCount;
    u32 actualExtent;
    u32 actualDepth;
    u16 handleCount;
    u8 reserved3A[0x0a];
    u16 pendingIndex;
    u8 reserved46[2];
    u16* handles;
};

struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 offset;
};

struct ReleaseCommand
{
    void (*execute)(Texture*, bool);
    Texture* texture;
    bool release;
};

struct Allocator
{
    void** methods;
};

struct TextureHandleAllocation {};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" int g_ThreadMode_14171a9b4;
extern "C" void Play_1403CB500(CommandBuffer*);
extern "C" void Exec_1403D6EC0(Texture*, bool);
extern "C" void TexRelease_1403D6FF0(Texture*, bool);
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Commit_1403DF1B0(u32);
extern "C" void Flush_1403DF090();

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    return allocator;
}
}

FORCEINLINE void* operator new[](size_t bytes, TextureHandleAllocation) noexcept
{
    auto* allocator = GetAllocator();
    return reinterpret_cast<void* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, bytes);
}

// @decomp va=0x1403d5a10 symbol=TexAlloc_1403D5A10 status=cleaned name=TexAlloc subsys=rendering
extern "C" DECOMP_NOINLINE void TexAlloc_1403D5A10(Texture* texture, int width, int height, int depth, int mips,
    int format, u32 flags, u32 handleCount)
{
    u32 stateFlags = texture->stateFlags;
    const u32 currentHandleCount = static_cast<const volatile u16&>(texture->handleCount);
    stateFlags &= ~1u;
    texture->stateFlags = stateFlags;
    if (currentHandleCount != handleCount)
    {
        TexRelease_1403D6FF0(texture, true);
        auto* handles = texture->handles;
        if (handles)
        {
            auto* allocator = GetAllocator();
            reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, handles);
            texture->handles = nullptr;
        }
        texture->handleCount = static_cast<u16>(handleCount);
        texture->handles = new (TextureHandleAllocation{}) u16[texture->handleCount];
        const u32 cleared = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
        u32 index = cleared;
        if (texture->handleCount != static_cast<u16>(cleared))
        {
            u64 offset = 0;
            do
            {
                auto* handles = texture->handles;
                ++index;
                ++offset;
                handles[offset - 1] = 0;
            } while (index != texture->handleCount);
        }
    }
    else
    {
        u32 nextState = _mm_cvtsi128_si32(_mm_cvtsi32_si128(stateFlags));
        const auto textureAddress = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(texture)));
        const auto releaseFlags = static_cast<u32>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(stateFlags)));
        const auto* target = reinterpret_cast<const Texture*>(textureAddress);
        if (target->handles && (static_cast<u8>(releaseFlags >> 1) & 1) && g_ThreadMode_14171a9b4 < 2)
        {
            auto* buffer = Reserve_1403DE660(Play_1403CB500, sizeof(ReleaseCommand), alignof(ReleaseCommand) - 1);
            auto* command = reinterpret_cast<ReleaseCommand*>(buffer->data + buffer->offset);
            std::memset(&command->release, 0, sizeof(u64));
            command->execute = Exec_1403D6EC0;
            command->texture = texture;
            command->release = false;
            Commit_1403DF1B0(sizeof(ReleaseCommand));
            Flush_1403DF090();
            nextState = texture->stateFlags;
        }
        texture->stateFlags = (nextState & ~2u) | 4u;
    }
    texture->format = format;
    texture->mipCount = static_cast<u16>(mips);
    texture->depth = static_cast<u16>(depth);
    texture->flags = flags;
    texture->width = static_cast<u16>(width);
    texture->height = static_cast<u16>(height);
    texture->actualExtent = 0;
    texture->actualDepth = 1;
    texture->pendingIndex = 0;
}
