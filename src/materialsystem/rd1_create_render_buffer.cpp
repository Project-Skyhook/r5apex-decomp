// Source Engine materialsystem: CreateRenderBuffer implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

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

FORCEINLINE u32 AllocateBufferSlot()
{
    u32 base = 0;
    u64* group = g_FullSlotGroups_1671FD9C8;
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
    u64& used = g_BufferSlots_1671FD000[word];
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
        state->slot = static_cast<u16>(AllocateBufferSlot());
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
