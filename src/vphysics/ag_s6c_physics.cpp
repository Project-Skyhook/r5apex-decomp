// Source Engine: QHull error exit, UTF-8/wide conversion, VTF buffer binding,
// process execution helper, surface cursor update, and render target sizing.
#include "tier0/platform.h"

extern "C" {
    void QHull_PrintFunc(const char* msg);                                         // 0x14058a1c0
    __declspec(noreturn) void QHull_ErrorExit(s32 code, void* ctx, void* arg);     // 0x140588280
    __declspec(dllimport) s32 WideCharToMultiByte(
        u32 cp, u32 flags, const u16* src, s32 srcLen, char* dst, s32 dstLen,
        const char* defChar, s32* usedDef);                                        // 0x141296718
    __declspec(dllimport) s32 MultiByteToWideChar(
        u32 cp, u32 flags, const char* src, s32 srcLen, u16* dst, s32 dstLen);     // 0x141296900
}

// @decomp va=0x140581430 symbol=QHull_InfiniteLoop status=cleaned name=sub_140581430 subsys=physics
extern "C" DECOMP_NOINLINE void QHull_InfiniteLoop(void* ctx)
{
    QHull_PrintFunc("qhull internal error (qh_infiniteloop): potential infinite loop detected\n");
    QHull_ErrorExit(5, ctx, nullptr);
}

// @decomp va=0x1405a05c0 symbol=WideToUtf8 status=cleaned name=sub_1405a05c0 subsys=physics
extern "C" DECOMP_NOINLINE s64 WideToUtf8(const u16* src, char* dst, s64 dstSize)
{
    if (dstSize > 0)
        dst[0] = 0;
    s32 ret = WideCharToMultiByte(65001, 0, src, -1, dst, (s32)dstSize, nullptr, nullptr);
    if (dstSize > 0)
        dst[dstSize - 1] = 0;
    return (s64)ret;
}

// @decomp va=0x1405a0560 symbol=Utf8ToWide status=cleaned name=sub_1405a0560 subsys=physics
extern "C" DECOMP_NOINLINE s64 Utf8ToWide(const char* src, u16* dst, u64 dstBytes)
{
    u64 chars = dstBytes >> 1;
    dst[0] = 0;
    s32 res = MultiByteToWideChar(65001, 0, src, -1, dst, (s32)chars);
    dst[chars - 1] = 0;
    return (s64)res;
}

struct VTFTexture5a16f0
{
    void** vtbl;
    u8 pad08[0x24];
    s32 bufSize; // +0x2c
    u8 pad30[0x08];
    void* buf;   // +0x38
};

// @decomp va=0x1405a16f0 symbol=CVTFTexture_vfunc59 status=cleaned name=CVTFTexture::vfunc_59 subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_vfunc59(VTFTexture5a16f0* self, void* buf, u64 size)
{
    ((void (*)(VTFTexture5a16f0*, s32))(*(void***)self)[0x1d0 / 8])(self, 0);
    self->bufSize = (s32)size;
    self->buf = buf;
}

// @decomp va=0x14059faa0 symbol=CProcessUtils_SimpleRunProcess status=cleaned name=CProcessUtils::SimpleRunProcess subsys=physics
extern "C" DECOMP_NOINLINE s32 CProcessUtils_SimpleRunProcess(void* self, const char* cmd, const char* args, void* outBuf)
{
    void* proc = ((void* (*)(void*, const char*, u32, const char*))(*(void***)self)[0x48 / 8])(
        self, cmd, outBuf ? 1u : 0u, args);
    if (!proc)
        return -1;
    s32 exitCode = ((s32 (*)(void*))(*(void***)proc)[0x18 / 8])(proc);
    if (outBuf)
    {
        void* stream = ((void* (*)(void*))(*(void***)proc)[0x28 / 8])(proc);
        ((void (*)(void*, void*, u64))(*(void***)stream)[0x20 / 8])(stream, outBuf, 0x7fffffffffffffffull);
    }
    ((void (*)(void*))(*(void***)proc)[0x00 / 8])(proc);
    return exitCode;
}

struct SurfaceSlot
{
    void* obj;  // +0x00
    u8 pad08[0x10];
    s32 active; // +0x18
    u8 pad1c[0x14];
};
static_assert(sizeof(SurfaceSlot) == 0x30, "SurfaceSlot");

struct SurfaceObj
{
    u8 pad00[0x110];
    s32 slotIdx; // +0x110
};

extern SurfaceSlot* g_SurfaceSlots; // 0x1641e62c0

// @decomp va=0x140544b60 symbol=CMatSystemSurface_vfunc148 status=cleaned name=CMatSystemSurface::vfunc_148 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc148(SurfaceObj* self, float x, float y)
{
    SurfaceSlot* slot = &g_SurfaceSlots[self->slotIdx];
    if (!slot->active)
        return;
    u8* obj = *(u8**)((u8*)slot->obj + 8);
    u32 flags = obj ? ((u32 (*)(u8*))(*(void***)obj)[0x58 / 8])(obj) : 0;
    if (!(flags & (1u << 11)))
        return;
    u8* dst = *(u8**)((u8*)slot->obj + 8);
    *(float*)(dst + 0xc54) = x;
    *(float*)(dst + 0xc58) = y;
}

extern void* g_RTDevice_54cea0[]; // 0x141f0b080

struct RTObj_54cea0
{
    u64 pad00;
    u8 flag08;      // +0x08
    u8 initialized; // +0x09
    u8 pad0a[0x06];
    void* resource; // +0x10
    u8 pad18[0x0c];
    s32 width;      // +0x24
    s32 height;     // +0x28
    u32 handle;     // +0x2c
};

// @decomp va=0x14054cea0 symbol=RenderTarget_UpdateSize status=cleaned name=sub_14054cea0 subsys=physics
extern "C" DECOMP_NOINLINE void RenderTarget_UpdateSize(RTObj_54cea0* self, void* res, s32 w, s32 h)
{
    self->resource = res;
    bool changed = (self->width != w || self->height != h);
    self->width = w;
    self->height = h;
    if (!self->initialized || !w || !h)
        return;
    if (changed && self->handle != 0)
    {
        void** vtbl = *(void***)g_RTDevice_54cea0;
        ((void (*)(void*, u32))vtbl[0x08 / 8])(g_RTDevice_54cea0, self->handle);
        self->handle = 0;
    }
    if (self->handle == 0)
    {
        void** vtbl = *(void***)g_RTDevice_54cea0;
        self->handle = ((u32 (*)(void*, bool))vtbl[0x00 / 8])(g_RTDevice_54cea0, true);
    }
    void** vtbl = *(void***)g_RTDevice_54cea0;
    ((void (*)(void*, u32, void*, s32, s32, s32, s32))vtbl[0x58 / 8])(
        g_RTDevice_54cea0, self->handle, res, w, h, 0, 2);
    self->flag08 = 1;
    vtbl = *(void***)g_RTDevice_54cea0;
    self->initialized = ((u8 (*)(void*, u32))vtbl[0x18 / 8])(g_RTDevice_54cea0, self->handle);
}
