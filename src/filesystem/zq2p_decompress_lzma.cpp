#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* unused;
        void* (*Allocate)(Allocator*, size_t);
        void* reserved[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

#pragma pack(push, 1)
struct LzmaHeader
{
    u32 ident;
    u32 uncompressedSize;
    u32 compressedSize;
    byte properties[5];
    byte payload[1];
};
#pragma pack(pop)

struct DecoderState
{
    u32 literalBits;
    u32 positionBits;
    u32 positionStates;
    u32* probabilities;
};
}

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" int DecodeLzmaStream_14037D1A0(DecoderState*, const byte*, u32, u32*, byte*, u32, u32*);

namespace
{
FORCEINLINE Allocator* GetAllocator()
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc();
        g_Allocator_14D40B538 = allocator;
    }
    return allocator;
}

FORCEINLINE void* Allocate(size_t size)
{
    Allocator* allocator = GetAllocator();
    return allocator->methods->Allocate(allocator, size);
}

FORCEINLINE void Free(void* p)
{
    Allocator* allocator = GetAllocator();
    allocator->methods->Free(allocator, p);
}
}

// @decomp va=0x14037cfa0 symbol=DecompressLzma_14037CFA0 status=cleaned name=DecompressLzma subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool DecompressLzma_14037CFA0(const LzmaHeader* __restrict header, byte** __restrict output, u32* size, bool mode)
{
    u32 consumed;
    *output = nullptr;
    *size = 0;
    if (header->ident != 0x414d5a4c)
        return false;

    byte properties = header->properties[0];
    if (properties >= 225)
        return false;
    DecoderState state;
    // The Win64 argument home slot occupies eight bytes. The decoder
    // reuses the fourth slot for the output count after the mode is no longer needed.
    u32* written = reinterpret_cast<u32*>(&mode);
    state.positionStates = 0;
    while (properties >= 45)
    {
        properties -= 45;
        ++state.positionStates;
    }

    state.positionBits = 0;
    while (properties >= 9)
    {
        properties -= 9;
        ++state.positionBits;
    }
    state.literalBits = properties;
    const unsigned positionBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(state.positionBits));
    const unsigned literalBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(properties));
    const size_t allocationSize = sizeof(u32) * (0x736 + (0x300 << (positionBits + literalBits)));
    auto* probs = static_cast<u32*>(Allocate(allocationSize));
    state.probabilities = probs;
    if (!state.probabilities)
        return false;

    byte* buffer = static_cast<byte*>(Allocate(header->uncompressedSize));
    if (!buffer)
        return false;

    const int result = DecodeLzmaStream_14037D1A0(&state, header->payload, header->compressedSize,
        &consumed, buffer, header->uncompressedSize, written);
    Free(probs);
    if (result == 0 && header->uncompressedSize == *written)
    {
        *size = header->uncompressedSize;
        *output = buffer;
        return true;
    }
    Free(buffer);
    return false;
}
