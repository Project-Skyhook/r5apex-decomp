// Source Engine rendering: Initializes dynamic vertex/index/constant buffer pools and ring buffers.

#include "tier0/platform.h"
#include <string.h>

namespace RenderBuffers
{
struct BufferDesc
{
    u32 byteWidth;
    u32 usage;
    u32 bindFlags;
    u32 cpuAccessFlags;
    u32 miscFlags;
    u32 structureByteStride;
};

struct MappedSubresource
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};

struct ID3D11Buffer;

struct ID3D11Device
{
    struct VTable
    {
        void* pad00[0x18 / 8];
        int (*CreateBuffer)(ID3D11Device*, const BufferDesc*, const void*, ID3D11Buffer**);
    }* vtbl;
};

struct ID3D11DeviceContext
{
    struct VTable
    {
        void* pad00[0x70 / 8];
        int (*Map)(ID3D11DeviceContext*, ID3D11Buffer*, u32, u32, u32, MappedSubresource*);
    }* vtbl;
};

struct BufferPoolState
{
    u8 pad00[0x9c0];
    u64 freeMaskA;          // 0x9c0
    u8 pad9c8[0x20];
    u64 freeMaskB;          // 0x9e8
};
static_assert(sizeof(BufferPoolState) == 0x9f0, "BufferPoolState size");

struct DynamicSlot
{
    ID3D11Buffer* vb[3];    // 0x00
    ID3D11Buffer* ib[3];    // 0x18
    u32 cbHandle[3];        // 0x30
    u8 pad3c[0x18];         // 0x3c
    u32 f54;                // 0x54
    void* vbData;           // 0x58
    u32 vbCursor;           // 0x60
    u32 vbCount;            // 0x64
    void* cbData;           // 0x68
    u32 cbCursor;           // 0x70
    u32 cbCount;            // 0x74
    void* ibData;           // 0x78
    u32 ibCursor;           // 0x80
    u32 ibCount;            // 0x84
};
static_assert(sizeof(DynamicSlot) == 0x88, "DynamicSlot size");

struct SlotEntry
{
    u64 handle;             // 0x00
    u64 pad08;              // 0x08
    u32 index;              // 0x10
    u32 pad14;              // 0x14
};
static_assert(sizeof(SlotEntry) == 0x18, "SlotEntry size");

struct DrawSlotsState
{
    u8 pad00[0xe8];
    u32 numSlots;           // 0xe8 (0x14d3fc5b8)
    u8 padec[0x3c];
    u64 activeHandle;       // 0x128 (0x14d3fc5f8)
    SlotEntry entries[13];  // 0x130 (0x14d3fc600..0x14d3fc738)
};
static_assert(sizeof(DrawSlotsState) == 0x268, "DrawSlotsState size");

struct CBEntry
{
    ID3D11Buffer* buffer;
    u8 pad08[0x18];
};
static_assert(sizeof(CBEntry) == 0x20, "CBEntry size");

extern "C"
{
    extern u8 g_BufferCS_163F0F380[];
    extern u32 g_NumGPUs_163F0F328;
    extern ID3D11Device* g_pD3DDevice_14D3F7F08;
    extern ID3D11DeviceContext* g_pD3DContext_14D3F7F10;

    extern BufferPoolState g_PoolA_1671FD000;
    extern BufferPoolState g_PoolB_1671FD9F0;
    extern DrawSlotsState g_DrawSlots_14D3FC4D0;

    extern ID3D11Buffer* g_TempVB_1671FC880[2];
    extern ID3D11Buffer* g_TempIB_1671FC890[2];
    extern ID3D11Buffer* g_RingIB_1671FC8A0[3];
    extern void* g_RingIBData_1671FC8B8;
    extern u64 g_RingIBCursor_1671FC8C0;
    extern DynamicSlot g_Slots_1671FC8C8[13];
    extern u32 g_ClearCounts_1671FCFB4[19];

    extern u32 g_VBCounts_14130AA10[13];
    extern u32 g_IBCounts_14130AA50[13];
    extern u32 g_CBCounts_14130AA90[13];
    extern CBEntry g_CBTable_167198980[];

    extern u32 g_MapIBNullCount_1696A9FEC;
    extern u32 g_MapIBFailCount_1696A9FE4;
    extern u32 g_MapVBNullCount_1696A9FE8;
    extern u32 g_MapVBFailCount_1696A9FF0;

    __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

    u32 AllocConstantBuffer_1403F0640(u32 size, u32 count, u32 flags, u32 usage, u16 tag);
}

static FORCEINLINE ID3D11Buffer* CreateDynamicBuffer(u32 byteWidth, u32 bindFlags)
{
    BufferDesc desc;
    desc.byteWidth = byteWidth;
    desc.usage = 2;
    desc.bindFlags = bindFlags;
    desc.cpuAccessFlags = 0x10000;
    desc.miscFlags = 0;
    desc.structureByteStride = 0;
    ID3D11Buffer* buf;
    if (g_pD3DDevice_14D3F7F08->vtbl->CreateBuffer(g_pD3DDevice_14D3F7F08, &desc, nullptr, &buf) >= 0)
        return buf;
    return nullptr;
}

static FORCEINLINE void* MapDynamicIB(ID3D11Buffer* buf, u32 mapType)
{
    MappedSubresource mapped;
    int hr = g_pD3DContext_14D3F7F10->vtbl->Map(g_pD3DContext_14D3F7F10, buf, 0, mapType, 0, &mapped);
    if (hr >= 0)
    {
        if (mapped.pData)
            return mapped.pData;
        if (g_MapIBNullCount_1696A9FEC < 0x3c)
            ++g_MapIBNullCount_1696A9FEC;
    }
    else
    {
        if (g_MapIBFailCount_1696A9FE4 < 0x3c)
            ++g_MapIBFailCount_1696A9FE4;
    }
    return nullptr;
}

static FORCEINLINE void* MapDynamicVB(ID3D11Buffer* buf, u32 mapType)
{
    MappedSubresource mapped;
    int hr = g_pD3DContext_14D3F7F10->vtbl->Map(g_pD3DContext_14D3F7F10, buf, 0, mapType, 0, &mapped);
    if (hr >= 0)
    {
        if (mapped.pData)
            return mapped.pData;
        if (g_MapVBNullCount_1696A9FE8 < 0x3c)
            ++g_MapVBNullCount_1696A9FE8;
    }
    else
    {
        if (g_MapVBFailCount_1696A9FF0 < 0x3c)
            ++g_MapVBFailCount_1696A9FF0;
    }
    return nullptr;
}
} // namespace RenderBuffers

// @decomp va=0x1404084e0 symbol=InitRenderBuffers_1404084E0 status=cleaned name=InitRenderBuffers subsys=rendering
extern "C" DECOMP_NOINLINE void InitRenderBuffers_1404084E0()
{
    using namespace RenderBuffers;

    EnterCriticalSection(g_BufferCS_163F0F380);
    memset(&g_PoolA_1671FD000, 0, sizeof(g_PoolA_1671FD000));
    g_PoolA_1671FD000.freeMaskA = 0xffffffff00000000ULL;
    g_PoolA_1671FD000.freeMaskB |= 0xfe00000000000000ULL;
    memset(&g_PoolB_1671FD9F0, 0, sizeof(g_PoolB_1671FD9F0));
    g_PoolB_1671FD9F0.freeMaskA = 0xffffffff00000000ULL;
    g_PoolB_1671FD9F0.freeMaskB |= 0xfe00000000000000ULL;
    LeaveCriticalSection(g_BufferCS_163F0F380);

    memset(&g_DrawSlots_14D3FC4D0, 0, sizeof(g_DrawSlots_14D3FC4D0));

    for (u64 i = 0; i < 2; ++i)
        g_TempVB_1671FC880[i] = CreateDynamicBuffer(0x210000, 1);

    for (u64 i = 0; i < 2; ++i)
        g_TempIB_1671FC890[i] = CreateDynamicBuffer(0x410000, 2);

    memset(g_ClearCounts_1671FCFB4, 0, sizeof(g_ClearCounts_1671FCFB4));
    bool multiGpu = g_NumGPUs_163F0F328 > 1;

    for (u64 i = 0; i < 3; ++i)
        g_RingIB_1671FC8A0[i] = CreateDynamicBuffer(0x1200000, 2);

    u32 mapType = multiGpu ? 4u : 5u;
    g_RingIBData_1671FC8B8 = MapDynamicIB(g_RingIB_1671FC8A0[0], mapType);
    g_RingIBCursor_1671FC8C0 = 0;
    g_DrawSlots_14D3FC4D0.activeHandle = 0;

    for (u64 slot = 0; slot < 13; ++slot)
    {
        DynamicSlot& s = g_Slots_1671FC8C8[slot];
        for (u64 i = 0; i < 3; ++i)
            s.vb[i] = CreateDynamicBuffer(g_VBCounts_14130AA10[slot] * 0x38, 1);
        s.vbData = MapDynamicVB(s.vb[0], mapType);
        s.vbCursor = 0;
        s.vbCount = g_VBCounts_14130AA10[slot];

        for (u64 i = 0; i < 3; ++i)
            s.ib[i] = CreateDynamicBuffer(g_IBCounts_14130AA50[slot] * 2, 2);
        s.ibData = MapDynamicIB(s.ib[0], mapType);
        s.ibCursor = 0;
        s.ibCount = g_IBCounts_14130AA50[slot];

        for (u64 i = 0; i < 3; ++i)
            s.cbHandle[i] = AllocConstantBuffer_1403F0640(0xa0, g_CBCounts_14130AA90[slot], 0, 2, 0x90);

        MappedSubresource mapped;
        g_pD3DContext_14D3F7F10->vtbl->Map(
            g_pD3DContext_14D3F7F10,
            g_CBTable_167198980[s.cbHandle[0] & 0x7ff].buffer,
            0, 4, 0, &mapped);
        s.cbData = mapped.pData;
        s.cbCount = g_CBCounts_14130AA90[slot];
        s.cbCursor = 0;
        s.f54 = 0;

        g_DrawSlots_14D3FC4D0.entries[slot].handle = 0;
        g_DrawSlots_14D3FC4D0.entries[slot].index = 0xffffffffu;
    }

    g_DrawSlots_14D3FC4D0.numSlots = 0x17;
}
