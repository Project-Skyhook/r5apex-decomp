// @decomp-flags /GA
#include "tier0/platform.h"

namespace W8FreshN
{
struct MemAllocVtbl
{
    void* pad00;
    void* (__fastcall* Alloc)(void* self, size_t size);
    void* pad10[3];
    void  (__fastcall* Free)(void* self, void* ptr);
};

struct MemAllocObj
{
    MemAllocVtbl* vtbl;
};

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

struct Item28
{
    u32 a;
    u32 b;
    u32 c;
    u32 pad0c;
    u32 d;
    u32 pad14;
    u32 pad18;
};

struct StateObj3f2
{
    void* f00;
    void* buf08;
    void* f10;
    void* buf18;
    void* f20;
    void* f28;
    void* f30;
    void* uav38;
};

struct HighlightMgr
{
    void* buf00;
    void* buf08;
    void* srv10;
    void* buf18;
    void* srv20;
    void* uav28;
    void* buf30;
    void* srv38;
    u16 texID;
    u16 texColor;
    u16 texZ;
    u16 texGatherH;
    u16 texGatherV;
    u16 w;
    u16 h;
    u16 gridW;
    u16 gridH;
};

struct TexSlot
{
    u8 pad00[0x4e];
    u16 flags;
    u8 pad50[0x08];
};

struct KeyValuesVtbl
{
    void* pad00;
    void* (__fastcall* Alloc)(void* self, size_t size);
    void* pad10[8];
    s32 (__fastcall* FindKey)(void* self, s32* outType, const char* name, u8 create);
};

struct KeyValuesObj
{
    KeyValuesVtbl* vtbl;
};

struct MatVtbl
{
    void* pad00[12];
    void (__fastcall* Refresh)(void* self);
    void* pad68[70];
    void (__fastcall* AddRef)(void* self);
};

struct MatObj
{
    MatVtbl* vtbl;
};

struct MatSysVtbl
{
    void* pad00[99];
    u16 (__fastcall* FindParam)(void* self, const char* name, u32 a, u32 b);
    void* pad320;
    MatObj* (__fastcall* CreateMaterial)(void* self, const char* name, u32 a, void* kv);
};

struct MatSysObj
{
    MatSysVtbl* vtbl;
};

extern "C" MemAllocObj* g_pMemAlloc_14D40B538;
extern "C" MemAllocObj* GetMemAlloc_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" DeviceObj* g_D3DDevice_14D3F7B08;

extern "C" u32 g_BaseW_14D3F7F90;
extern "C" u32 g_BaseH_14D3F7F94;
extern "C" u32 g_TexGen_14D4030B0;
extern "C" void* AllocHlBuf_1403EF6E0(u32 sz, u32 z, u32 cnt);
extern "C" void AllocTexHandles_140412D40(u16* out, s32 count);
extern "C" void CreateTex_1404126D0(u32 handle, u32 w, u32 h, u32 depth, u32 fmt, u32 mip, u32 a7, u32 a8, u32 flags, void* a10, s32 a11, const char* name, u8 a13);
extern "C" void SetupDepth_140411680(u32 idx, u32 tex);
extern "C" u16 g_TexBase_1413231A0;
extern "C" TexSlot** g_TexSlots_1672005C0;

extern "C" u16 g_VisTex_167208998;
extern "C" MatObj* g_VisMat_1672089A0;
extern "C" u16 g_VisParam_1672089A8;
extern "C" KeyValuesObj g_KeyValSys_141F105D0;
extern "C" MatSysObj* g_MatSys_14D40B2E8;
}
using namespace W8FreshN;

static FORCEINLINE void* MAlloc(size_t sz)
{
    MemAllocObj* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = GetMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = a;
    }
    return a->vtbl->Alloc(a, sz);
}

static FORCEINLINE void MFree(void* p)
{
    MemAllocObj* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = GetMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = a;
    }
    a->vtbl->Free(a, p);
}

static FORCEINLINE void CreateBufWithStaging(u32 byteWidth, u32 stride, const void* data, void** outBuf, void** outStaging)
{
    BufferDesc bd;
    bd.byteWidth = byteWidth;
    bd.usage = 0;
    bd.bindFlags = 0x80;
    bd.cpuAccessFlags = 0;
    bd.miscFlags = 0x10;
    bd.structureByteStride = 0;
    SubresData sub;
    sub.pSysMem = data;
    sub.sysMemPitch = 0;
    sub.sysMemSlicePitch = 0;
    g_D3DDevice_14D3F7B08->vtbl->CreateBuffer(g_D3DDevice_14D3F7B08, &bd, &sub, outBuf);
    if (outStaging)
    {
        bd.usage = 3;
        bd.bindFlags = 0;
        bd.cpuAccessFlags = 0x20000;
        bd.miscFlags = 0x40;
        bd.structureByteStride = stride;
        g_D3DDevice_14D3F7B08->vtbl->CreateBuffer(g_D3DDevice_14D3F7B08, &bd, nullptr, outStaging);
    }
}

// Creates a D3D11 structured buffer with optional initial data, staging buffer, SRV, and UAV.
// @decomp va=0x1403f1a10 symbol=InitTbl_1403F1A10 status=cleaned name=CreateD3D11StructuredBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void InitTbl_1403F1A10(u32 count, u32 stride, u32 unused, const void* initData, void** outBuf, void** outStaging, void** outSrv, void** outUav)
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
        SubresData sub;
        sub.pSysMem = initData;
        sub.sysMemPitch = 0;
        sub.sysMemSlicePitch = 0;
        g_D3DDevice_14D3F7B08->vtbl->CreateBuffer(g_D3DDevice_14D3F7B08, &bd, &sub, outBuf);
    }
    else
    {
        g_D3DDevice_14D3F7B08->vtbl->CreateBuffer(g_D3DDevice_14D3F7B08, &bd, nullptr, outBuf);
    }

    if (outStaging)
    {
        bd.usage = 3;
        bd.bindFlags = 0;
        bd.cpuAccessFlags = 0x20000;
        g_D3DDevice_14D3F7B08->vtbl->CreateBuffer(g_D3DDevice_14D3F7B08, &bd, nullptr, outStaging);
    }

    if (outSrv)
    {
        SRVDesc srv;
        srv.format = 0;
        srv.viewDimension = 1;
        srv.firstElement = 0;
        srv.numElements = count;
        srv.pad10 = 0;
        g_D3DDevice_14D3F7B08->vtbl->CreateSRV(g_D3DDevice_14D3F7B08, *outBuf, &srv, outSrv);
    }

    if (outUav)
    {
        UAVDesc uav;
        uav.format = 0;
        uav.viewDimension = 1;
        uav.firstElement = 0;
        uav.numElements = count;
        uav.flags = 0;
        g_D3DDevice_14D3F7B08->vtbl->CreateUAV(g_D3DDevice_14D3F7B08, *outBuf, &uav, outUav);
    }
}

static FORCEINLINE u16 CreateNamedTex(u32 w, u32 h, u32 fmt, u32 flags, const char* name, u8 a13)
{
    ++g_TexGen_14D4030B0;
    u16 tex;
    AllocTexHandles_140412D40(&tex, 1);
    CreateTex_1404126D0(tex, w, h, 1, fmt, 1, 0, 1, flags, nullptr, -1, name, a13);
    return tex;
}

