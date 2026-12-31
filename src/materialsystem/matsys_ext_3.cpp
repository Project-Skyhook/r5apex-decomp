// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// --- Merged from rd1_create_render_buffer.cpp ---
namespace src_u0 {
// Source Engine materialsystem: CreateRenderBuffer implementation.

namespace
{
struct Descriptor
{
    u32 bytes;
    u32 usage;
    u32 bind;
    u32 cpuAccess;
    u32 misc;
    u32 stride;
};
struct InitialData
{
    const void* data;
    u32 pitch;
    u32 slicePitch;
};
struct BufferState
{
    u64 flags;
    u32 count;
    u16 stride;
    u16 slot;
    u32 status;
    void* buffer;
    u8 mapped;
    void* view;
};
struct Device
{
    void** methods;
};
struct CriticalSection;

extern "C" Device* g_Device_14D3F7F08;
extern "C" u32 g_BufferMemory_14D3FC4C8;
extern "C" CriticalSection g_BufferLock_163F0F380;
extern "C" u64 g_BufferSlots_1671FD000[313];
extern "C" u64 g_FullSlotGroups_1671FD9C8[5];
extern "C" u32 RenderImpl_140409230(u64);
extern "C" void sub_140407f90(void*, void**);
extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection*);

FORCEINLINE u32 AllocateBufferSlot(u64* group, u64* slots)
{
    u32 base = 0;
    u64 available = ~*group;
    while (!available)
    {
        base += 64;
        ++group;
        if (base >= 313)
            return ~0u;
        available = ~*group;
    }

    unsigned long groupBit;
    _BitScanForward64(&groupBit, available);
    const u32 word = base + groupBit;
    u64& used = slots[word];
    const u64 free = ~used;
    const u64 selected = free & (0 - free);
    used |= selected;
    if (selected == free)
        *group |= available & (0 - available);
    unsigned long bit;
    _BitScanForward64(&bit, selected);
    return word * 64 + bit;
}
}

namespace
{
struct IndexBuffer
{
    u32 count;
    u16 slot;
    u16 flags;
    void* buffer;
    u16 stride;
    void* view;
};
extern "C" u32 g_IndexMemory_14D3FC4C4;
extern "C" u64 g_IndexSlots_1671FD9F0[313];
extern "C" u64 g_FullIndexGroups_1671FE3B8[5];
}

// @decomp va=0x140408020 symbol=CreateRenderBuffer_140408020 status=cleaned name=CreateRenderBuffer subsys=rendering
extern "C" DECOMP_NOINLINE bool CreateRenderBuffer_140408020(
    int kind, u32 count, u32, u64 flags, void* input, void*, BufferState* state)
{
    u32 stride;
    if (kind == 1)
    {
        flags = 64;
        stride = 8;
    }
    else
    {
        flags &= ~u64(64);
        stride = RenderImpl_140409230(flags);
    }

    const u32 width = stride * count;
    InitialData data;
    data.data = input;
    Descriptor descriptor;
    descriptor.misc = 32;
    descriptor.stride = 0;
    descriptor.usage = 1;
    descriptor.bind = 9;
    descriptor.cpuAccess = 0;
    descriptor.bytes = width;
    data.pitch = width;
    data.slicePitch = width;
    auto* device = g_Device_14D3F7F08;
    const int result = reinterpret_cast<int (*)(Device*, Descriptor*, InitialData*, void**)>(device->methods[3])(
        device, &descriptor, &data, &input);
    void* buffer = result >= 0 ? input : nullptr;
    if (buffer)
    {
        sub_140407f90(buffer, &state->view);
        state->flags = flags;
        state->count = count;
        state->stride = static_cast<u16>(stride);
        EnterCriticalSection(&g_BufferLock_163F0F380);
        state->slot = static_cast<u16>(AllocateBufferSlot(g_FullSlotGroups_1671FD9C8, g_BufferSlots_1671FD000));
        LeaveCriticalSection(&g_BufferLock_163F0F380);
        state->buffer = buffer;
        state->status = ~0u;
        state->mapped = 0;
        g_BufferMemory_14D3FC4C8 += state->stride * state->count;
        return true;
    }
    std::memset(state, 0, sizeof(*state));
    return false;
}

// @decomp va=0x1404082b0 symbol=CreateIndexBuffer status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE bool CreateIndexBuffer(u32 count, void* input, void*, IndexBuffer* __restrict state)
{
    const u32 width = 2 * count;
    InitialData data;
    data.data = input;
    Descriptor descriptor;
    descriptor.misc = 32;
    descriptor.stride = 0;
    descriptor.bytes = width;
    descriptor.usage = 1;
    descriptor.bind = 10;
    descriptor.cpuAccess = 0;
    data.pitch = width;
    data.slicePitch = width;
    void* out;
    auto* device = g_Device_14D3F7F08;
    const int result = reinterpret_cast<int (*)(Device*, Descriptor*, InitialData*, void**)>(device->methods[3])(
        device, &descriptor, &data, &out);
    void* buffer = result >= 0 ? out : nullptr;
    if (buffer)
    {
        sub_140407f90(buffer, &state->view);
        state->count = count;
        state->stride = 2;
        state->flags = 0;
        EnterCriticalSection(&g_BufferLock_163F0F380);
        state->slot = static_cast<u16>(AllocateBufferSlot(g_FullIndexGroups_1671FE3B8, g_IndexSlots_1671FD9F0));
        LeaveCriticalSection(&g_BufferLock_163F0F380);
        u32 total = g_IndexMemory_14D3FC4C4 + 2 * state->count;
        state->buffer = buffer;
        g_IndexMemory_14D3FC4C4 = total;
        return true;
    }
    std::memset(state, 0, sizeof(*state));
    return false;
}
} // namespace src_u0

// --- Merged from rd1_create_rt.cpp ---
namespace src_u1 {
// Source Engine materialsystem: CreateRT implementation.

namespace
{
struct Texture
{
    void** methods;
};
struct Allocator
{
    void** methods;
};
struct MaterialTree;

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" MaterialTree g_MaterialTree_141986B60;
extern "C" byte g_ITextureInternalType_142885868[];
extern "C" byte g_CTextureType_142885890[];
extern "C" Texture* FindTex_1403E5990(const char*);
extern "C" Texture* ConstructTexture_1403D5890(void*);
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" Texture* DynamicCast_14119FA5C(Texture*, int, const void*, const void*, int);
extern "C" void InitRenderTarget_1403D6180(Texture*, const char*, int, int, int, u32, u32, u32, u32);
extern "C" void InsertTex_1403E6A30(MaterialTree*, const char*, Texture**);

FORCEINLINE void ActivateTexture(Texture* texture)
{
    reinterpret_cast<void (*)(Texture*, int, int, int)>(texture->methods[0x88 / 8])(texture, 0, 0, 0);
}

FORCEINLINE const char* TextureName(Texture* texture)
{
    return reinterpret_cast<const char* (*)(Texture*)>(texture->methods[0])(texture);
}
}

static FORCEINLINE Texture* AllocateTarget()
{
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    void* memory = reinterpret_cast<void* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, 0x90);
    return memory ? ConstructTexture_1403D5890(memory) : nullptr;
}

// @decomp va=0x1403e6240 symbol=CreateRT_1403E6240 status=cleaned name=CreateRT subsys=rendering
extern "C" DECOMP_NOINLINE Texture* CreateRT_1403E6240(
    const char* name, int width, int height, int sizeMode, u32 format, u32 depth, u32 flags, u32 mip)
{
    if (name)
    {
        Texture* existing = FindTex_1403E5990(name);
        if (existing)
        {
            reinterpret_cast<void (*)(Texture*)>(existing->methods[0x128 / 8])(existing);
            const char* existingName = TextureName(existing);
            InitRenderTarget_1403D6180(DynamicCast_14119FA5C(existing, 0, g_ITextureInternalType_142885868,
                g_CTextureType_142885890, 0), existingName, width, height, sizeMode, format, depth, flags, mip);
            ActivateTexture(existing);
            return existing;
        }
    }
    Texture* created = AllocateTarget();
    InitRenderTarget_1403D6180(created, name, width, height, sizeMode, format, depth, flags, mip);
    Texture* registered = created;
    if (!registered)
        return nullptr;
    const char* actualName = TextureName(registered);
    InsertTex_1403E6A30(&g_MaterialTree_141986B60, actualName, &registered);
    Texture* result = registered;
    ActivateTexture(result);
    return result;
}

extern "C" void InitTargetMips_1403D64A0(Texture*, const char*, int, int, int, int, int, int, int, int);

static FORCEINLINE Texture* FinishTarget(Texture* texture)
{
    reinterpret_cast<void (*)(Texture*, int)>(texture->methods[0x70 / 8])(texture, -1);
    return texture;
}

static FORCEINLINE Texture* AcquireTarget(const char* name, int width, int height, int mips, int sizeMode, int format, int depth, int flags, int options)
{
    if (name)
    {
        Texture* existing = FindTex_1403E5990(name);
        if (existing)
        {
            reinterpret_cast<void (*)(Texture*)>(existing->methods[0x128 / 8])(existing);
            const char* existingName = TextureName(existing);
            InitTargetMips_1403D64A0(DynamicCast_14119FA5C(existing, 0, g_ITextureInternalType_142885868,
                g_CTextureType_142885890, 0), existingName, width, height, mips, sizeMode, format, depth, flags, options);
            ActivateTexture(existing);
            return existing;
        }
    }
    Texture* created = AllocateTarget();
    InitTargetMips_1403D64A0(created, name, width, height, mips, sizeMode, format, depth, flags, options);
    Texture* registered = created;
    if (!registered)
        return nullptr;
    const char* actualName = TextureName(registered);
    InsertTex_1403E6A30(&g_MaterialTree_141986B60, actualName, &registered);
    Texture* result = registered;
    ActivateTexture(result);
    return result;
}

// @decomp va=0x1403c9ed0 symbol=CreateRTMips_1403C9ED0 status=cleaned name=CreateRTMips subsys=rendering
extern "C" DECOMP_NOINLINE Texture* CreateRTMips_1403C9ED0(
    void*, const char* name, int width, int height, int mips, int sizeMode,
    int format, int depthMode, int flags, int options)
{
    int depth;
    switch (depthMode)
    {
    case 1: depth = 3; break;
    case 2: depth = 2; break;
    case 3: depth = 5; break;
    case 4: depth = 4; break;
    default: depth = 1; break;
    }
    return FinishTarget(AcquireTarget(name, width, height, mips, sizeMode, format, depth, flags, options));
}
} // namespace src_u1
