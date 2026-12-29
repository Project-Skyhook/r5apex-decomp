// Source Engine materialsystem: CreateStructuredBuffer implementation.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct BufferDesc
{
    unsigned width, usage, bind, cpu, misc, stride;
};
struct InitialData
{
    const void* data;
    unsigned pitch, depthPitch;
};
struct ViewDesc
{
    unsigned format, dimension, first, count, extra[2];
};
struct Device
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual int CreateBuffer(const BufferDesc*, const InitialData*, void**) = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual int CreateView(void*, const ViewDesc*, void**) = 0;
    virtual int CreateWritableView(void*, const ViewDesc*, void**) = 0;
};
extern "C" Device* g_Device_14D3F7F08;

struct StructuredBuffer
{
    void* buffer;
    void* view;
    void* writable;
    unsigned flags;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" unsigned AllocateSlot_1404363F0(void*);
extern "C" void* g_Table_167198940[4];
extern "C" void* g_Lock_167198960;
extern "C" StructuredBuffer g_StructuredBuffers_167198980[2048];
}

// @decomp va=0x1403f0640 symbol=CreateStructuredBuffer_1403F0640 status=cleaned name=CreateStructuredBuffer subsys=rendering
extern "C" DECOMP_NOINLINE unsigned CreateStructuredBuffer_1403F0640(unsigned stride, unsigned count, const void* data, const char*, u16 flags)
{
    AcquireSRWLockExclusive(&g_Lock_167198960);
    unsigned handle = AllocateSlot_1404363F0(g_Table_167198940);
    ReleaseSRWLockExclusive(&g_Lock_167198960);
    StructuredBuffer& slot = g_StructuredBuffers_167198980[handle & 0x7ff];
    memset(&slot, 0, sizeof(slot));
    slot.flags = flags;

    bool dynamic = (flags & 128) != 0;
    bool read = (flags & 64) != 0;
    bool writable = (flags & 32) != 0;
    BufferDesc desc;
    desc.width = stride * count;
    desc.usage = dynamic ? 2 : !writable;
    desc.bind = 8 | (writable ? 128 : 0);
    desc.cpu = (read ? 0x20000 : 0) | (dynamic ? 0x10000 : 0);
    desc.misc = 64;
    desc.stride = stride;
    if (data)
    {
        InitialData initial = { data, 0, 0 };
        g_Device_14D3F7F08->CreateBuffer(&desc, &initial, &slot.buffer);
    }
    else
        g_Device_14D3F7F08->CreateBuffer(&desc, nullptr, &slot.buffer);
    {
        ViewDesc view;
        view.format = 0;
        view.dimension = 1;
        view.first = 0;
        view.count = count;
        g_Device_14D3F7F08->CreateView(slot.buffer, &view, &slot.view);
    }
    if (writable)
    {
        ViewDesc view;
        view.format = 0;
        view.dimension = 1;
        view.first = 0;
        view.count = count;
        view.extra[0] = 0;
        g_Device_14D3F7F08->CreateWritableView(slot.buffer, &view, &slot.writable);
    }
    return handle;
}
