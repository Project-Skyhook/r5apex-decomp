// @decomp-flags /GA
#include "tier0/platform.h"

namespace W8FreshP
{
struct DeviceVtbl
{
    void* pad00[3];
    s32 (__fastcall* CreateBuffer)(void* self, const void* desc, const void* initData, void** outBuf);
    void* pad20[3];
    s32 (__fastcall* CreateSRV)(void* self, void* res, const void* desc, void** outSrv);
    s32 (__fastcall* CreateUAV)(void* self, void* res, const void* desc, void** outUav);
};

struct DeviceObj
{
    DeviceVtbl* vtbl;
};

struct CtxVtbl
{
    void* pad00[14];
    s32  (__fastcall* Map)(void* self, void* res, u32 subres, u32 mapType, u32 flags, void* outMapped);
    void (__fastcall* Unmap)(void* self, void* res, u32 subres);
    void* pad80[25];
    void (__fastcall* Dispatch)(void* self, u32 x, u32 y, u32 z);
    void* pad150[6];
    void (__fastcall* UpdateSubres)(void* self, void* dst, u32 dstSub, const void* box, const void* data, u32 rowPitch, u32 depthPitch);
    void* pad188[18];
    void (__fastcall* SetSRV218)(void* self, u32 slot, u32 count, void** ptrs);
    void* pad220;
    void (__fastcall* SetCS228)(void* self, void* cs, void** ci, u32 numCi);
    void (__fastcall* SetUAV230)(void* self, u32 slot, u32 count, void** ptrs);
};

struct CtxObj
{
    CtxVtbl* vtbl;
};

struct BufferDesc
{
    u32 byteWidth;
    u32 usage;
    u32 bindFlags;
    u32 cpuAccessFlags;
    u32 miscFlags;
    u32 structureByteStride;
};

struct SubresData
{
    const void* pSysMem;
    u32 sysMemPitch;
    u32 sysMemSlicePitch;
};

struct SRVDesc
{
    u32 format;
    u32 viewDimension;
    u32 firstElement;
    u32 numElements;
    u32 pad10;
    u32 pad14;
};

struct UAVDesc
{
    u32 format;
    u32 viewDimension;
    u32 firstElement;
    u32 numElements;
    u32 flags;
};

struct BufSet3f1
{
    void* hdr;
    void* buf08;
    void* buf10;
    void* buf18;
    void* srv20;
    void* srv28;
    void* srv30;
    void* uav38;
    void* uav40;
    void* uav48;
};

struct SrcDesc3f1
{
    u8 pad00[0x48];
    void* srcData;
    u8 pad50[0x28];
    u32 count;
    u32 byteSize;
    u8 pad80[2];
    u8 strideB;
    u8 pad83;
    u8 strideC;
    u8 pad85[3];
    void* gpuBuf;
    void* staging;
    u16 gen;
    u8 uploaded;
};

struct Holder3f2
{
    SrcDesc3f1* src;
    u8 pad08[8];
    BufSet3f1* set;
    u8* dirtyObj;
    u8 pad20[4];
    u16 curGen;
    u16 lastGen;
};

struct PoolEntry3f0
{
    void* buf;
    void* srv;
    void* uav;
    u32 flags;
    u32 pad1c;
};

struct TexSlot58
{
    u8 pad00[0x18];
    void* srv18;
    void* uav20;
    u8 pad28[0x28];
    u16 flag50;
    u16 flag52;
    u8 pad54[0x04];
};

struct ShaderPackA
{
    u8 pad00[0xf8];
    u16 tF8;
    u16 tFA;
    u16 tFC;
    u16 tFE;
    u16 t100;
    u16 t102;
    u16 t104;
    u16 pad106;
    u8* cs108;
    u8* cs110;
};

struct ShaderPackB
{
    u16 t00;
    u16 t02;
    u8 pad04[0xdc];
    void* uavE0;
};

struct BoxDesc
{
    u32 left, top, front, right, bottom, back;
};

struct MappedSubres
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};

struct CsState
{
    u8 pad00[0x28];
    void* curCs;
};

struct BitMapInfoHeader
{
    u32 biSize;
    s32 biWidth;
    s32 biHeight;
    u16 biPlanes;
    u16 biBitCount;
    u32 biCompression;
    u32 biSizeImage;
    s32 biXPelsPerMeter;
    s32 biYPelsPerMeter;
    u32 biClrUsed;
    u32 biClrImportant;
    u32 bmiColors;
};

extern "C" DeviceObj* g_D3DDevice_14D3F7E98;
extern "C" CtxObj* g_Ctx_14D3F7EA0;
extern "C" void* AllocHlBuf_1403EF6E0(u32 sz, u32 z, u32 cnt);
extern "C" void* MemCpy_14119E100(void* dst, const void* src, size_t n);
extern "C" void FreeBufSet_1403F2140(BufSet3f1* set);
extern "C" void EnsureGlobalBufs_1403F1B30(void* global);
extern "C" u8* g_GlobalSys_1421DF470;

extern "C" void (__fastcall* g_LockCS_141296920)(void* cs);
extern "C" void (__fastcall* g_UnlockCS_141296928)(void* cs);
extern "C" u8 g_BufCs_167198920[];
extern "C" u8 g_BufPool_167198900[];
extern "C" s32 AllocSlot_1404363F0(void* pool);
extern "C" PoolEntry3f0 g_BufEntries_167198940[0x800];

extern "C" ShaderPackA* g_PackA_14D3F7E40;
extern "C" ShaderPackB* g_PackB_14D3F7DC0;
extern "C" s16 g_TexBase_141322F68;
extern "C" TexSlot58** g_TexPages_167200588;
extern "C" void* g_CurUav_14D403210;
extern "C" u32 g_CurCount_14D403258;
extern "C" void CommitCs_1403FDC70();
extern "C" CsState* g_CsState_14171ABA0;
extern "C" void FlushState_14040D520();
extern "C" u16 g_BoundTex5_141CFB058;
extern "C" void SetTexSlot_140413580(u32 slot, u32 tex, u32 a3);

extern "C" void* g_Hwnd_1671FC5B0;
extern "C" u32 g_CapW_1671FB878;
extern "C" u32 g_CapH_1671FB87C;
extern "C" u32 g_CapX_1671FB868;
extern "C" u32 g_CapY_1671FB86C;
extern "C" void* g_CapDstBuf_1671FB870;
extern "C" void* (__fastcall* g_GetDC_141296DB0)(void* hwnd);
extern "C" void* (__fastcall* g_CreateCompatDC_141295770)(void* hdc);
extern "C" void* (__fastcall* g_CreateCompatBmp_141295758)(void* hdc, s32 w, s32 h);
extern "C" void* (__fastcall* g_SelectObject_141295750)(void* hdc, void* obj);
extern "C" s32 (__fastcall* g_SetStretchBltMode_141295730)(void* hdc, s32 mode);
extern "C" s32 (__fastcall* g_StretchBlt_141295720)(void*, s32, s32, s32, s32, void*, s32, s32, s32, s32, u32);
extern "C" s32 (__fastcall* g_GetDIBits_141295728)(void*, void*, u32, u32, void*, void*, u32);
extern "C" s32 (__fastcall* g_ReleaseDC_141296C88)(void*, void*);
extern "C" s32 (__fastcall* g_DeleteDC_141295778)(void*);
extern "C" s32 (__fastcall* g_DeleteObject_141295790)(void*);
}
using namespace W8FreshP;

static FORCEINLINE void CreateStructBuf(u32 count, u32 stride, const void* initData, void** outBuf, void** outStaging, void** outSrv, void** outUav)
{
    BufferDesc bd;
    bd.byteWidth = count * stride;
    bd.usage = 0;
    bd.bindFlags = outUav ? 0x88u : 8u;
    bd.cpuAccessFlags = 0;
    bd.miscFlags = 0x40;
    bd.structureByteStride = stride;

    if (initData)
    {
        SubresData sub = { initData, 0, 0 };
        g_D3DDevice_14D3F7E98->vtbl->CreateBuffer(g_D3DDevice_14D3F7E98, &bd, &sub, outBuf);
    }
    else
    {
        g_D3DDevice_14D3F7E98->vtbl->CreateBuffer(g_D3DDevice_14D3F7E98, &bd, nullptr, outBuf);
    }
    if (outStaging)
    {
        bd.usage = 3;
        bd.bindFlags = 0;
        bd.cpuAccessFlags = 0x20000;
        g_D3DDevice_14D3F7E98->vtbl->CreateBuffer(g_D3DDevice_14D3F7E98, &bd, nullptr, outStaging);
    }
    if (outSrv)
    {
        SRVDesc srv;
        srv.format = 0;
        srv.viewDimension = 1;
        srv.firstElement = 0;
        srv.numElements = count;
        srv.pad10 = 0;
        g_D3DDevice_14D3F7E98->vtbl->CreateSRV(g_D3DDevice_14D3F7E98, *outBuf, &srv, outSrv);
    }
    if (outUav)
    {
        UAVDesc uav;
        uav.format = 0;
        uav.viewDimension = 1;
        uav.firstElement = 0;
        uav.numElements = count;
        uav.flags = 0;
        g_D3DDevice_14D3F7E98->vtbl->CreateUAV(g_D3DDevice_14D3F7E98, *outBuf, &uav, outUav);
    }
}

static FORCEINLINE void* GetTexSRV(u16 handle)
{
    s32 idx = (s16)handle - g_TexBase_141322F68;
    TexSlot58* slot = &g_TexPages_167200588[(u32)idx >> 7][idx & 0x7f];
    void* p = slot->srv18;
    if (slot->flag50)
        p = *(void**)p;
    return p;
}

static FORCEINLINE void* GetTexUAV(u16 handle)
{
    s32 idx = (s16)handle - g_TexBase_141322F68;
    TexSlot58* slot = &g_TexPages_167200588[(u32)idx >> 7][idx & 0x7f];
    void* p = slot->uav20;
    if (slot->flag52)
        p = *(void**)p;
    return p;
}

// Allocates a header buffer and three structured buffers with SRV/UAV views for BufSet3f1.
// @decomp va=0x1403f1eb0 symbol=InitBufSet3_1403F1EB0 status=cleaned name=InitStructuredBufferSet3 subsys=rendering
extern "C" DECOMP_NOINLINE void InitBufSet3_1403F1EB0(BufSet3f1* out, const SrcDesc3f1* src)
{
    out->hdr = AllocHlBuf_1403EF6E0(0x10, 0, 2);
    CreateStructBuf(src->count, 0xc, nullptr, &out->buf08, nullptr, &out->srv20, &out->uav38);
    CreateStructBuf(src->count, (u32)src->strideB << 2, nullptr, &out->buf10, nullptr, &out->srv28, &out->uav40);
    CreateStructBuf(src->count, (u32)src->strideC << 2, nullptr, &out->buf18, nullptr, &out->srv30, &out->uav48);
}

// Uploads dirty source data, rebuilds BufSet3f1 when generation advances, and updates GPU descriptor subresources.
// @decomp va=0x1403f21e0 symbol=UpdateHolder_1403F21E0 status=cleaned name=UpdateStructuredBufferHolder subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateHolder_1403F21E0(void* unused, Holder3f2* h, u16 slotIdx)
{
    void* glob = g_GlobalSys_1421DF470;
    if (!h->src->uploaded)
    {
        MappedSubres mapped;
        g_Ctx_14D3F7EA0->vtbl->Map(g_Ctx_14D3F7EA0, h->src->gpuBuf, 0, 4, 0, &mapped);
        MemCpy_14119E100(mapped.pData, h->src->srcData, h->src->byteSize);
        g_Ctx_14D3F7EA0->vtbl->Unmap(g_Ctx_14D3F7EA0, h->src->gpuBuf, 0);
        h->src->uploaded = 1;
    }
    if (!h->src->staging)
        EnsureGlobalBufs_1403F1B30(glob);
    if (h->curGen != h->src->gen)
    {
        FreeBufSet_1403F2140(h->set);
        InitBufSet3_1403F1EB0(h->set, h->src);
        h->curGen = h->src->gen;
    }
    if (h->lastGen < h->src->gen)
    {
        u32 idx = slotIdx;
        {
            u32 base = idx * 0x28;
            BoxDesc box = { base, 0, 0, base + 0x28, 1, 1 };
            u32 data[10] = {};
            data[0] = h->src->count;
            void** ptrs = *(void***)((u8*)glob + 8);
            g_Ctx_14D3F7EA0->vtbl->UpdateSubres(g_Ctx_14D3F7EA0, ptrs[0], 0, &box, data, 0, 0);
        }
        {
            u32 base = idx * 0x1c;
            BoxDesc box = { base, 0, 0, base + 0x1c, 1, 1 };
            struct Row28 { u32 a, b, c, pad0, d, pad1, pad2; } row = {};
            row.a = 1;
            row.b = 1;
            row.c = 1;
            row.d = 1;
            void** ptrs = *(void***)((u8*)glob + 8);
            g_Ctx_14D3F7EA0->vtbl->UpdateSubres(g_Ctx_14D3F7EA0, ptrs[1], 0, &box, &row, 0, 0);
        }
        *(u32*)(h->dirtyObj + 0x10) = 0;
        h->lastGen = h->src->gen;
    }
}

// Captures the game window via GDI StretchBlt + GetDIBits into g_CapDstBuf as 24-bit RGB.
// @decomp va=0x140404ed0 symbol=CaptureGdiScreen_140404ED0 status=cleaned name=CaptureGdiScreen subsys=rendering
extern "C" DECOMP_NOINLINE void CaptureGdiScreen_140404ED0()
{
    void* hdc = g_GetDC_141296DB0(g_Hwnd_1671FC5B0);
    s32 w = (s32)g_CapW_1671FB878;
    s32 h = (s32)g_CapH_1671FB87C;
    void* memDc = g_CreateCompatDC_141295770(hdc);
    void* bmp = g_CreateCompatBmp_141295758(hdc, w, h);
    g_SelectObject_141295750(memDc, bmp);
    g_SetStretchBltMode_141295730(memDc, 3);
    g_StretchBlt_141295720(memDc, 0, 0, w, h, hdc, 0, 0, (s32)g_CapX_1671FB868, (s32)g_CapY_1671FB86C, 0xcc0020u);

    BitMapInfoHeader bih = {};
    bih.biSize = 0x28;
    g_GetDIBits_141295728(memDc, bmp, 0, 0, nullptr, &bih, 0);
    if (bih.biBitCount != 0x18 || bih.biSizeImage <= 0)
    {
        bih.biSizeImage = (u32)(w * h * 3);
        bih.biBitCount = 0x18;
    }
    bih.biCompression = 0;
    g_GetDIBits_141295728(memDc, bmp, 0, (u32)bih.biHeight, g_CapDstBuf_1671FB870, &bih, 0);
    if (hdc)
        g_ReleaseDC_141296C88(nullptr, hdc);
    g_DeleteDC_141295778(memDc);
    g_DeleteObject_141295790(bmp);
}
