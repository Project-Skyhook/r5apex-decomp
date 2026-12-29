// Source Engine materialsystem: CreateTypedBuffer implementation.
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
};
extern "C" Device* g_Device_14D3F7F08;

struct TypedBuffer
{
    void* buffer;
    void* view;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" unsigned AllocateSlot_1404363F0(void*);
extern "C" void* g_Table_167198700[4];
extern "C" void* g_Lock_167198720;
extern "C" TypedBuffer g_TypedBuffers_167198740[32];
}

// @decomp va=0x1403efe80 symbol=CreateTypedBuffer_1403EFE80 status=cleaned name=CreateTypedBuffer subsys=rendering
extern "C" DECOMP_NOINLINE unsigned CreateTypedBuffer_1403EFE80(void*, unsigned count, const void* data)
{
    AcquireSRWLockExclusive(&g_Lock_167198720);
    unsigned handle = AllocateSlot_1404363F0(g_Table_167198700);
    ReleaseSRWLockExclusive(&g_Lock_167198720);

    TypedBuffer& slot = g_TypedBuffers_167198740[handle & 31];
    unsigned size = count * 4;
    BufferDesc desc = { size, 1, 8, 0, 0, 0 };
    InitialData initial = { data, size, size };
    g_Device_14D3F7F08->CreateBuffer(&desc, &initial, &slot.buffer);
    ViewDesc view;
    view.format = 42;
    view.dimension = 1;
    view.first = 0;
    view.count = count;
    g_Device_14D3F7F08->CreateView(slot.buffer, &view, &slot.view);
    return handle;
}
