// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace RenderEntries
{
struct BufferDesc
{
    unsigned width, usage, bind, cpu, misc, stride;
};
struct InitialData
{
    const void* data;
    u64 pitches; // Packed row and depth pitches.
};
struct ViewDesc
{
    unsigned format, dimension, first, count, flags;
};
struct ShaderViewDesc
{
    unsigned format, dimension, first, count, extra[2];
};
struct DeviceMethods
{
    void* reserved[3];
    int (*CreateBuffer)(void*, const BufferDesc*, const InitialData*, void**);
    void* reserved2[3];
    int (*CreateView)(void*, void*, const ShaderViewDesc*, void**);
    int (*CreateWritableView)(void*, void*, const ViewDesc*, void**);
};
struct Device
{
    DeviceMethods* methods;
};
extern "C" Device* g_Device_14D3F7F08;

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
static FORCEINLINE Allocator* Memory()
{
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    return Memory_14D40B538;
}

// Retain dynamic dimensions at the structured-buffer call site under LTCG.
static FORCEINLINE u32 Dimension(u32 value)
{
    _ReadWriteBarrier();
    return value;
}
static DECOMP_NOINLINE void InitTbl_1403F1A10(u32 count, u32 stride, u32, const void* data, void** out, void** staging, void** view, void** writable)
{
    BufferDesc bd = { count * stride, 0, writable ? 0x88u : 8u, 0, 0x40, stride };
    InitialData initial = { data, 0 };
    g_Device_14D3F7F08->methods->CreateBuffer(g_Device_14D3F7F08, &bd, data ? &initial : nullptr, out);
    if (staging)
    {
        bd.usage = 3;
        bd.bind = 0;
        bd.cpu = 0x20000;
        g_Device_14D3F7F08->methods->CreateBuffer(g_Device_14D3F7F08, &bd, nullptr, staging);
    }
    ShaderViewDesc desc = { 0, 1, 0, count, 0 };
    ViewDesc uav = { 0, 1, 0, count, 0 };
    if (view)
        g_Device_14D3F7F08->methods->CreateView(g_Device_14D3F7F08, *out, &desc, view);
    if (writable)
        g_Device_14D3F7F08->methods->CreateWritableView(g_Device_14D3F7F08, *out, &uav, writable);
}

struct Entry
{
    u32 x, y, z, offset, count, first, base;
};
struct Buffers
{
    void* data[2];
    void* staging[2];
    void* view[2];
    void* writable[2];
};
static FORCEINLINE void CreateEntries(Entry* entries, void** data, void** staging, void** view)
{
    Device* device = g_Device_14D3F7F08;
    BufferDesc desc;
    desc.width = 128 * sizeof(Entry);
    desc.usage = 0;
    desc.bind = 0x80;
    desc.cpu = 0;
    desc.misc = 0x10;
    desc.stride = 0;
    InitialData initial;
    initial.data = entries;
    static_cast<volatile InitialData&>(initial).pitches = 0;
    static_cast<volatile Device*>(device)->methods->CreateBuffer(device, &desc, &initial, data);
    if (staging)
    {
        desc.usage = 3;
        desc.bind = 0;
        desc.cpu = 0x20000;
        desc.misc = 0x40;
        desc.stride = sizeof(Entry);
        g_Device_14D3F7F08->methods->CreateBuffer(g_Device_14D3F7F08, &desc, nullptr, staging);
    }
    ViewDesc writable;
    writable.format = 42;
    writable.dimension = 1;
    writable.first = 0;
    writable.count = 128 * sizeof(Entry) / 4;
    writable.flags = 0;
    g_Device_14D3F7F08->methods->CreateWritableView(g_Device_14D3F7F08, *data, &writable, view);
}
}
using namespace RenderEntries;

// @decomp va=0x1403f2400 symbol=InitRenderEntries status=cleaned name=sub_1403f2400 subsys=rendering
extern "C" DECOMP_NOINLINE void InitRenderEntries(Buffers* self)
{
    void* data = Memory()->Alloc(128 * 40);
    Clear_14119FFD0(data, 0, 128 * 40);
    auto* entries = static_cast<Entry*>(Memory()->Alloc(128 * sizeof(Entry)));
    Clear_14119FFD0(entries, 0, 128 * sizeof(Entry));
    for (int i = 0; i < 128; ++i)
    {
        entries[i].x = 1;
        entries[i].y = 1;
        entries[i].z = 1;
        entries[i].count = 1;
    }
    InitTbl_1403F1A10(Dimension(128), Dimension(40), 0, data, self->data, self->staging, self->view, self->writable);
    CreateEntries(entries, self->data + 1, self->staging + 1, self->writable + 1);
    Memory()->Free(data);
    Memory()->Free(entries);
}
