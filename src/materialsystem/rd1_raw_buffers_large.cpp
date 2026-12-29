// Source Engine materialsystem: CreateVertexBuffer and CreateIndexBuffer helpers.
#include "tier0/platform.h"
#include <malloc.h>
#include <string.h>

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
struct Device
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual int CreateBuffer(const BufferDesc*, const InitialData*, void**) = 0;
};
extern "C" Device* g_Device_14D3F7F08;

static FORCEINLINE void* CreateBuffer(unsigned size, unsigned bind)
{
    BufferDesc desc;
    desc.width = size;
    desc.usage = 0;
    desc.bind = bind;
    desc.cpu = 0;
    desc.misc = 32;
    desc.stride = 0;
    void* data = _alloca((size + 15) & ~15u);
    memset(data, 0, size);
    InitialData initial = { data, size, size };
    void* buffer;
    int result = g_Device_14D3F7F08->CreateBuffer(&desc, &initial, &buffer);
    void* out = nullptr;
    if (result >= 0)
        out = buffer;
    return out;
}
}

// @decomp va=0x1403efd20 symbol=CreateVertexBuffer_1403EFD20 status=cleaned name=CreateVertexBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void* CreateVertexBuffer_1403EFD20(unsigned size)
{
    return CreateBuffer(size, 0x81);
}

// @decomp va=0x1403efdd0 symbol=CreateIndexBuffer_1403EFDD0 status=cleaned name=CreateIndexBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void* CreateIndexBuffer_1403EFDD0(unsigned size)
{
    return CreateBuffer(size, 0x82);
}
