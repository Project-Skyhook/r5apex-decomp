// @decomp-flags /GA
#include "tier0/platform.h"

namespace W8FreshQ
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

struct FileSysVtbl
{
    size_t (__fastcall* Read)(void* self, void* out, size_t sz, void* file);
    void* pad08;
    void*  (__fastcall* Open)(void* self, const char* path, const char* mode, const char* pathID, s32 flags);
    void   (__fastcall* Close)(void* self, void* file);
};

struct FileSysObj
{
    void* pad00;
    struct Inner
    {
        FileSysVtbl* vtbl;
    } inner;
};

struct UtlVec
{
    void* data;
    s32 allocCount;
    s32 growSize;
    u64 pad10;
    s32 count;
};

struct BinAsset
{
    u32 magic;
    u32 version;
    u32 pad08[4];
    u32 countA;
    u8 pad1c[0x64];
    UtlVec vecA;
    UtlVec vecB;
};

struct RectBox
{
    s32 x, y, w, h;
};

struct FmtEntry
{
    u8 pad00[0x10];
};

struct CtxVtbl
{
    void* pad00[14];
    s32  (__fastcall* Map)(void* self, void* res, u32 subres, u32 mapType, u32 flags, void* outMapped);
    void (__fastcall* Unmap)(void* self, void* res, u32 subres);
};

struct CtxObj
{
    CtxVtbl* vtbl;
};

struct ResObj
{
    void* (__fastcall** vtbl)(void* self);
};

struct MappedSubres
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};

struct JobEntry
{
    u64 arg0;
    void* fn;
    u8 b10;
    u8 b11;
    u16 w12;
    u32 n14;
    u32 n18;
    u32 n1c;
    u64 gen;
    u64 n28;
    u8 pad30[0x10];
};

struct CmdBuf
{
    void* pad00;
    u8* base;
    u32 offset;
};

struct ModeHolder
{
    u8 pad00[0x6c];
    s32 mode;
};

struct CommCtx
{
    u8 lockA[0x80];
    u8 lockB[0x80];
    void* thrA;
    void* thrB;
};

struct CommThrArg
{
    void* lockA;
    void* lockB;
    void* file;
};

struct CommTimeouts
{
    u32 readInterval;
    u32 readTotalMult;
    u32 readTotalConst;
    u32 writeTotalMult;
    u32 writeTotalConst;
};

// 0x140417300 globals
extern "C" FileSysObj* g_FileSys_14D40B390;
extern "C" MemAllocObj* g_pMemAlloc_14D40B538;
extern "C" MemAllocObj* GetMemAlloc_140462930();
extern "C" void VecEnsure_140226BF0(UtlVec* vec, s32 delta);
extern "C" void* MemCpy_14119E100(void* dst, const void* src, size_t n);

// 0x140405070 globals
extern "C" FmtEntry g_FmtTable_141316890[];
extern "C" void ReadbackCap_140404640(s32 x, s32 y, s32 w, s32 h, void* dst, s32 fmt, u32 pitch, u8 flag);
extern "C" ResObj* CaptureRT_140404470(s32 x, s32 y, s32 w, s32 h, u8 flag);
extern "C" CtxObj* g_Ctx_14D3F7EA0;
extern "C" void BlitConvert_140404780(void* src, u32 srcPitchDwords, s32 sw, s32 sh, void* dst, s32 dw, s32 dh);
extern "C" void ConvertPix_1401B7510(void* src, s32 srcFmt, void* dst, s32 dstFmt, s32 w, s32 h, u32 srcPitch, u32 dstPitch);

// 0x1403dee90 globals
extern "C" u8 g_SyncState_1635A7300[];
extern "C" void FlushRing_1403DEB90(void* state);
extern "C" void PostFlushA_1403DEE10();
extern "C" void PostFlushB_1403E6860();
extern "C" u32 g_FrameGen_1635A73F8;
extern "C" CmdBuf* (__fastcall* g_CmdAlloc_1411DF288)(void* fn, u32 sz, u32 align);
extern "C" void (__fastcall* g_CmdSubmit_1411DF290)(u32 sz);
extern "C" void CmdTarget_14026AA30();
extern "C" void CmdCb0_1403DE970();
extern "C" void CmdCb1_1403DE8D0();
extern "C" void CmdCb2_1403DE8A0();
extern "C" void CmdCb3_1403DE8B0();
extern "C" ModeHolder* g_SyncMode_141985BC0;
extern "C" u32 g_PendingJob_14171A9C0;
extern "C" void JT_Wait_14045BF20(u32 job, u32 a, s64 b);
extern "C" u32 AllocJob_14045CDF0();
extern "C" JobEntry g_Jobs_167EE3E00[];

// 0x14043aa30 globals
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* OpenPipe_14043A1F0(char* nameBuf);
extern "C" void* (__fastcall* g_CreateFileA_1412967C8)(const char*, u32, u32, void*, u32, u32, void*);
extern "C" void  (__fastcall* g_CloseHandle_1412968F8)(void*);
extern "C" s32   (__fastcall* g_SetCommTimeouts_141296600)(void*, CommTimeouts*);
extern "C" void  (__fastcall* g_InitCS_141296940)(void*);
extern "C" void* (__fastcall* g_CreateThr_1412967A0)(void*, size_t, void*, void*, u32, u32*);
extern "C" void  PipeThrA_14043A690();
extern "C" void  PipeThrB_14043A7A0();
}
using namespace W8FreshQ;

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

static FORCEINLINE CommThrArg* ZeroThrArg(CommThrArg* p)
{
    p->lockA = nullptr;
    p->lockB = nullptr;
    p->file = nullptr;
    return p;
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

// Copies/scales and pixel-converts a render-target rectangle into outBuf using the specified destination format.
// @decomp va=0x140405070 symbol=CopyConvertRT_140405070 status=cleaned name=CopyAndConvertRenderTarget subsys=rendering
extern "C" DECOMP_NOINLINE void CopyConvertRT_140405070(const RectBox* src, const RectBox* dst, u8* outBuf, s32 fmt, u32 dstPitch)
{
    if (src->w == dst->w && src->h == dst->h)
    {
        const u8* fe = (const u8*)&g_FmtTable_141316890[fmt];
        u32 bpp = (fe[0x1f] & 1) ? 0 : fe[0x18];
        u32 pitch = dstPitch;
        if (!pitch)
            pitch = (u32)src->w * bpp;
        u8* p = outBuf + (s64)(dst->y * (s32)pitch) + (s64)(dst->x * (s32)bpp);
        ReadbackCap_140404640(src->x, src->y, src->w, src->h, p, fmt, pitch, 0);
        return;
    }
    ResObj* tex = CaptureRT_140404470(src->x, src->y, src->w, src->h, 0);
    if (!tex)
        return;
    if (fmt == 0)
    {
        MappedSubres mapped;
        g_Ctx_14D3F7EA0->vtbl->Map(g_Ctx_14D3F7EA0, tex, 0, 1, 0, &mapped);
        BlitConvert_140404780(mapped.pData, mapped.rowPitch >> 2, src->w, src->h, outBuf, dst->w, dst->h);
        g_Ctx_14D3F7EA0->vtbl->Unmap(g_Ctx_14D3F7EA0, tex, 0);
    }
    else
    {
        u8* tmp = (u8*)MAlloc((size_t)(dst->w * dst->h * 4));
        MappedSubres mapped;
        g_Ctx_14D3F7EA0->vtbl->Map(g_Ctx_14D3F7EA0, tex, 0, 1, 0, &mapped);
        BlitConvert_140404780(mapped.pData, mapped.rowPitch >> 2, src->w, src->h, tmp, dst->w, dst->h);
        g_Ctx_14D3F7EA0->vtbl->Unmap(g_Ctx_14D3F7EA0, tex, 0);
        ConvertPix_1401B7510(tmp, 0, outBuf, fmt, dst->w, dst->h, (u32)(dst->w * 4), dstPitch);
        MFree(tmp);
    }
    ((void (__fastcall*)(void*))tex->vtbl[2])(tex);
}

// Flushes the render ring buffer, increments frame generation, and synchronizes according to sync mode (0..3).
// @decomp va=0x1403dee90 symbol=SyncFrame_1403DEE90 status=cleaned name=SyncRenderFrame subsys=rendering
extern "C" DECOMP_NOINLINE void SyncFrame_1403DEE90()
{
    FlushRing_1403DEB90(g_SyncState_1635A7300);
    PostFlushA_1403DEE10();
    PostFlushB_1403E6860();
    ++g_FrameGen_1635A73F8;
    CmdBuf* c = g_CmdAlloc_1411DF288((void*)CmdTarget_14026AA30, 8, 7);
    *(void**)(c->base + c->offset) = (void*)CmdCb0_1403DE970;
    g_CmdSubmit_1411DF290(8);

    switch (g_SyncMode_141985BC0->mode)
    {
    case 0:
    {
        JT_Wait_14045BF20(g_PendingJob_14171A9C0, 0, -1);
        g_PendingJob_14171A9C0 = 0x3000;
        CmdBuf* c2 = g_CmdAlloc_1411DF288((void*)CmdTarget_14026AA30, 8, 7);
        *(void**)(c2->base + c2->offset) = (void*)CmdCb1_1403DE8D0;
        g_CmdSubmit_1411DF290(8);
        break;
    }
    case 1:
    {
        JT_Wait_14045BF20(g_PendingJob_14171A9C0, 0, -1);
        g_PendingJob_14171A9C0 = 0x3000;
        break;
    }
    case 2:
    {
        JT_Wait_14045BF20(g_PendingJob_14171A9C0, 0, -1);
        u32 idx = AllocJob_14045CDF0();
        JobEntry* j = &g_Jobs_167EE3E00[idx];
        j->arg0 = 0;
        j->fn = nullptr;
        j->b10 = 0;
        j->b11 = 0;
        j->w12 = 0;
        j->n14 = 1;
        j->n18 = 0;
        j->n1c = 0;
        j->n28 = 0;
        g_PendingJob_14171A9C0 = (((u32)(j->gen >> 32)) & 0xfffff000u) | idx | 0x3000u;
        CmdBuf* c2 = g_CmdAlloc_1411DF288((void*)CmdTarget_14026AA30, 8, 7);
        *(void**)(c2->base + c2->offset) = (void*)CmdCb2_1403DE8A0;
        g_CmdSubmit_1411DF290(8);
        break;
    }
    case 3:
    {
        JT_Wait_14045BF20(g_PendingJob_14171A9C0, 0, -1);
        g_PendingJob_14171A9C0 = 0x3000;
        CmdBuf* c2 = g_CmdAlloc_1411DF288((void*)CmdTarget_14026AA30, 8, 7);
        *(void**)(c2->base + c2->offset) = (void*)CmdCb3_1403DE8B0;
        g_CmdSubmit_1411DF290(8);
        break;
    }
    }
}

