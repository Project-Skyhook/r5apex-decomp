// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
#include <cstring>

namespace W8RenderingA
{

struct IRenderContext
{
    void** vtbl;
};

struct CMatSysObj
{
    u8 pad00[0x498];
    IRenderContext ctx;     // +0x498
    u8 pad4A0[0x458];
    int activeIdx;          // +0x8F8
    u8 pad8FC[0xF8];
    u8 flag9F4;             // +0x9F4
};

extern "C" u32 g_TLSIndex_14c1df2d8;
extern "C" int g_TlsOffset;

extern "C" float g_SmoothTargetA_14c1db0ac;
extern "C" float g_SmoothTargetB_14c1db0a4;
extern "C" float g_SmoothValA_14c1db0c0;
extern "C" float g_SmoothValB_14c1db0cc;

struct BigBlock548
{
    u8 data[0x224];
};

extern "C" BigBlock548 g_MatSysBlocks_163f0ea70[];

struct LightEntry
{
    u8 pad00[0x12CFD0];
    float pos[3];           // +0x12CFD0
    u32 pad12CFDC;
    float colA[3];          // +0x12CFE0
    u32 pad12CFEC;
    float colB[3];          // +0x12CFF0
    int nextFree;           // +0x12CFFC
};

extern "C" u8 g_RenderContextBase_141989be0[];
extern "C" u32 g_MaxLightSlot_141cfab80;
extern "C" int g_LightFreeHead_141ab6b78;
extern "C" int g_LightAllocCount_141ab6b74;

struct CacheNode
{
    u64 keyA;               // +0x00
    u64 keyB;               // +0x08
    u16 prev;               // +0x10
    u16 next;               // +0x12
    u32 pad14;
};

extern "C" CacheNode* g_CacheNodes_141cfaca0;
extern "C" u16 g_CacheCap_141cfaca8;
extern "C" u16 g_CacheHead_141cfacb8;
extern "C" u16 g_CacheTail_141cfacba;
extern "C" u16 g_CacheLruHead_141cfacbc;
extern "C" u16 g_CacheCount_141cfacbe;
extern "C" u16 g_CacheMaxIdx_141cfacc2;

struct DrawDesc
{
    void* p00;              // +0x00
    u64 p08;                // +0x08
    u64 p10;                // +0x10
    u64 p18;                // +0x18
    u64 p20;                // +0x20
    u64 p28;                // +0x28
    u64 p30;                // +0x30
    u64 p38;                // +0x38
    u8 z40[16];             // +0x40
    u64 p50;                // +0x50
    u64 p58;                // +0x58
    u64 p60;                // +0x60
    u64 p68;                // +0x68
    u64 p70;                // +0x70
    u64 p78;                // +0x78
    u64 p80;                // +0x80
    void* p88;              // +0x88
    u16 w90;                // +0x90
    u16 pad92;
    u32 d94;                // +0x94
    u32 d98;                // +0x98
    u32 d9C;                // +0x9C
    u32 dA0;                // +0xA0
    u32 dA4;                // +0xA4
};

struct RenderCtxBase
{
    u8 pad00[0x58];
    u8 sub58[0x18];         // +0x58
    int refCount70;         // +0x70
};

extern "C" void SubmitDraw_1403d4c30(void* sub, DrawDesc* desc);

struct RTEntry
{
    u8 pad00[0x10];
    u8 data[0x46];          // +0x10..0x55
    u16 width;              // +0x56
    u16 height;             // +0x58
};

struct RTEntryFull
{
    u8 pad00[0x10];
    u8 payload[0x50];       // +0x10..0x5F
};

extern "C" u16 g_RTBaseOffset_141322df8;
extern "C" s16 g_RTIndexBias_141322f68;
extern "C" RTEntry** g_RTTable_167200588;
extern "C" int g_RTEnabled_167200564;

struct ID3D11Context
{
    void** vtbl;
};

struct BufferRingState
{
    int avail[6];           // +0x00
    u8 pad18[0x14];
    int used[4][23];        // +0x2C
};

extern "C" BufferRingState g_Ring_14d3fc4d0;
extern "C" int g_RingSubIdx_14d3fc5b8;
extern "C" int g_RingStride_14d3fc5c8;
extern "C" int g_RingSlot_14d3fc5cc;
extern "C" int g_RingTotal_14d3fc5d0;
extern "C" int g_RingMapped_14d3fc5d4;
extern "C" void* g_RingBuffer_14d3fc5e8;
extern "C" ID3D11Context* g_pD3D11Ctx_14d3f7f10;

struct FixedArray
{
    int capacity;           // +0x00
    int freeHead;           // +0x04
    u32 elemSize;           // +0x08
    int maxUsed;            // +0x0C
    u8* data;               // +0x10
    int count;              // +0x18
};

} // namespace W8RenderingA
using namespace W8RenderingA;

// @decomp va=0x1403c9d80 symbol=CMaterialSystem_vfunc_31 status=cleaned name=CMaterialSystem::vfunc_31 subsys=rendering
extern "C" DECOMP_NOINLINE int CMaterialSystem_vfunc_31(CMatSysObj* self)
{
    BigBlock548 copy = g_MatSysBlocks_163f0ea70[self->activeIdx];
    return *reinterpret_cast<int*>(&copy.data[0x200]);
}

// Copies the 0x50-byte RT payload from srcHandle into dstSlot (or zeroes dstSlot if srcHandle == 0).
// @decomp va=0x140411680 symbol=CopyRTSlot status=cleaned name=CopyRenderTargetSlot subsys=rendering
extern "C" DECOMP_NOINLINE void CopyRTSlot(u16 dstSlot, u16 srcHandle)
{
    if (!g_RTEnabled_167200564)
        return;

    s16 dstIdx = static_cast<s16>(g_RTBaseOffset_141322df8 + dstSlot);
    u32 dstRel = static_cast<u32>(dstIdx - g_RTIndexBias_141322f68);
    RTEntryFull* dst = reinterpret_cast<RTEntryFull*>(
        reinterpret_cast<u8*>(g_RTTable_167200588[dstRel >> 7]) +
        static_cast<u64>(dstRel & 0x7F) * 0x58);

    if (srcHandle != 0)
    {
        u32 srcRel = static_cast<u32>(static_cast<s16>(srcHandle) - g_RTIndexBias_141322f68);
        RTEntryFull* src = reinterpret_cast<RTEntryFull*>(
            reinterpret_cast<u8*>(g_RTTable_167200588[srcRel >> 7]) +
            static_cast<u64>(srcRel & 0x7F) * 0x58);
        std::memcpy(dst->payload, src->payload, sizeof(dst->payload));
    }
    else
    {
        std::memset(dst->payload, 0, sizeof(dst->payload));
    }
}

