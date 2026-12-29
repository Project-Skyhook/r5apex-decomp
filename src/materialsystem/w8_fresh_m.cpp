// @decomp-flags /GA
#include "tier0/platform.h"

namespace W8FreshM
{
struct FreeList
{
    u32 head;       // +0x00
    u32 tail;       // +0x04
    u32 stride;     // +0x08
    u32 capacity;   // +0x0c
    void* base;     // +0x10
    u32 count;      // +0x18
    u32 pad1c;
};

struct Node38
{
    Node38* next;
    u64 data;
    u8 pad10[0x28];
};

struct ContextVtbl
{
    void* pad00[8];
    void (__fastcall* SetSRV40)(void* self, u32 slot, u32 count, void** srvs);
    void* pad48;
    void (__fastcall* SetSRV50)(void* self, u32 slot, u32 count, void** srvs);
    void* pad58[3];
    s32  (__fastcall* Map)(void* self, void* res, u32 subres, u32 mapType, u32 flags, void* outMapped);
    void (__fastcall* Unmap)(void* self, void* res, u32 subres);
    void* pad80[9];
    void (__fastcall* SetSRVc8)(void* self, u32 slot, u32 count, void** srvs);
    void (__fastcall* SetSRVd0)(void* self, u32 slot, u32 count, void** srvs);
    void* pad_d8[4];
    void (__fastcall* SetSRVf8)(void* self, u32 slot, u32 count, void** srvs);
    void (__fastcall* SetSRV100)(void* self, u32 slot, u32 count, void** srvs);
};

struct ContextObj
{
    ContextVtbl* vtbl;
};

struct ResObj
{
    void* (__fastcall** vtbl)(void* self);
};

struct ImgVtbl
{
    void* pad00[2];
    void (__fastcall* fn10)(void* self, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
    void* pad18[13];
    u32 (__fastcall* GetW)(void* self);
    u32 (__fastcall* GetH)(void* self);
    u32 (__fastcall* GetD)(void* self);
    void* pad98[3];
    u32 (__fastcall* GetFmt)(void* self);
    void* padb8;
    u32 (__fastcall* GetFlags)(void* self);
    u32 (__fastcall* GetMips)(void* self);
};

struct ImgObj
{
    ImgVtbl* vtbl;
};

struct TexObj
{
    u8 pad00[0x14];
    u32 flags;
    u32 state;
    u8 pad1c[0x14];
    u16 w;
    u16 h;
    u16 pad34;
    u16 d;
};

struct FileSlot
{
    u32 handle;
    u32 used;
    void* osHandle;
};

struct TlsRingEntry
{
    u8* base;
    u32 offset;
    u32 pad0c;
    u32 limit;
    u8 pad14[0x2c];
};

struct MatSysVtbl
{
    void* pad00[0xc2];
    void (__fastcall* Flush)(void* self);
};

struct MatSysObj
{
    MatSysVtbl* vtbl;
};

struct CmdBuf
{
    void* pad00;
    u8* base;
    u32 offset;
};

struct MappedSubres
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};

struct TexRegVtbl
{
    void* pad00;
    void (__fastcall* BindTex)(void* self, TexObj* tex, ImgObj* img, u32 a);
};

struct TexRegObj
{
    TexRegVtbl* vtbl;
};

struct Pool10 { u32 next; u8 pad[0x0c]; };
struct Pool40 { u32 next; u8 pad[0x3c]; };

// Globals for 0x140439d90
extern "C" void (__fastcall* g_InitCS_141296990)(void* cs);
extern "C" void (__fastcall* g_InitCS_1412969B0)(void* cs);
extern "C" void (__fastcall* g_InitEvt_1412969A8)(void* evt);
extern "C" void* (__fastcall* g_CreateSem_141296748)(void*, s32, s32, void*, u32, u32);
extern "C" void* (__fastcall* g_CreateThr_1412967D0)(void*, size_t, void*, void*, u32, u32*);
extern "C" u8 g_Cs1_16721D220[];
extern "C" u8 g_Cs2_16721D2D0[];
extern "C" u8 g_Cs3_16721D280[];
extern "C" u8 g_Cs4_16721D2C0[];
extern "C" u8 g_Evt1_16721D300[];
extern "C" FreeList g_Free1_16721D270;
extern "C" FreeList g_Free2_16721D2B8;
extern "C" Pool10 g_Pool1_1672151E0[0x400];
extern "C" Pool40 g_Pool2_1672191E0[0x100];
extern "C" u64 g_SemVal_16721D318;
extern "C" u64 g_SemPadA_16721D320;
extern "C" u64 g_SemPadB_16721D328;
extern "C" void* g_Sem_16721D310;
extern "C" void* g_Thr_16721D328;
extern "C" u64 g_InitFlags_16721D330[6];
extern "C" Node38 g_ListA_16721D360[19];
extern "C" Node38 g_ListB_16721D750[15];
extern "C" u8 g_ByteA_16721DA68;
extern "C" u8 g_ByteB_16721DA69;
extern "C" void Worker_140439B90();

// Globals for 0x140410bb0
extern "C" ContextObj* g_Ctx_14D3F7F08;
extern "C" void* g_NullSrvsA_14D403140[16];
extern "C" void* g_NullSrvsB_14D403120[16];
extern "C" u32 g_DirtySrvs_14D403268;

// Globals for 0x1403d98a0
extern "C" void TexAlloc_1403D5A10(TexObj* tex, u32 w, u32 h, u32 d, u32 a5, u32 fmt, u32 mips, u32 flags);
extern "C" void TexFinish_1403D8C80(TexObj* tex, ImgObj* img);
extern "C" TexRegObj* g_TexReg_141986CC0;

// Globals for 0x1403c2670
extern "C" __declspec(thread) MatSysObj* t_matSys;
extern "C" u32 g_SyncSeq_1635A70E4;
extern "C" u32 g_SyncRing_1635A70E8[64];
extern "C" u32 g_SyncVal_1635A70E0;
extern "C" u32 g_SyncFlag_1635A7248;
extern "C" void BitQueuePop_1403DF790(u32 id);
extern "C" void SyncFinish_1403DEE90();
extern "C" void MatSysReset_1403BEC80(void* self, u32 a);

// Globals for 0x140404640
extern "C" void* CaptureRT_140404470(u32 x, u32 y, u32 w, u32 h, u8 flag);
extern "C" void ConvertPixels_1401B7510(void* dst, s32 fmt, const void* outBuf, u32 outFmt, u32 w, u32 h, u32 srcPitch, u32 dstPitch);

// Globals for 0x1403fbba0
extern "C" void PreCmd_1403DF090();
extern "C" s32 g_CmdEnabled_14171AC60;
extern "C" CmdBuf* (__fastcall* g_CmdAlloc_1411DF288)(void* fn, u32 sz, u32 align);
extern "C" void (__fastcall* g_CmdSubmit_1411DF290)(u32 sz);
extern "C" void CmdTargetA_14026AA10();
extern "C" void CmdCbA_1403FBB00();
extern "C" void CmdCbB_1403FB500();

// Globals for 0x140439300
extern "C" void* (__fastcall* g_CreateFileA_1412967F8)(const char*, u32, u32, void*, u32, u32, void*);
extern "C" s32 (__fastcall* g_GetFileSizeEx_141296710)(void*, u64*);
extern "C" void (__fastcall* g_LockCS_1412969F8)(void*);
extern "C" void (__fastcall* g_UnlockCS_141296A18)(void*);
extern "C" u8 g_FileCs_16721D1E0[];
extern "C" u8 g_FilePool_16721D1A0[];
extern "C" s32 AllocSlot_1404363F0(void*);
extern "C" FileSlot g_Files_167215160[0x400];

// Globals for 0x1403de660
extern "C" __declspec(thread) s32 t_ringIdx;
extern "C" TlsRingEntry g_TlsRing_1635A7268[];
extern "C" void TlsRingGrow_1403DE3F0(s32 idx, u32 sz);
}
using namespace W8FreshM;

// Initializes async I/O free-lists (0x400 x 0x10B, 0x100 x 0x40B), critical sections, semaphore, event, and worker thread.
// @decomp va=0x140439d90 symbol=InitAsyncSystem_140439D90 status=cleaned name=InitAsyncIOSystem subsys=rendering
extern "C" DECOMP_NOINLINE void InitAsyncSystem_140439D90()
{
    g_InitCS_141296990(g_Cs1_16721D220);
    g_Free1_16721D270.tail = 0x3ff;
    Pool10* p1 = g_Pool1_1672151E0;
    g_Free1_16721D270.head = 0;
    g_Free1_16721D270.base = p1;
    g_Free1_16721D270.count = 0;
    g_Free1_16721D270.stride = 0x10;
    g_Free1_16721D270.capacity = 0x400;
    u32 i1 = 0;
    do
    {
        ++i1;
        p1->next = i1;
        ++p1;
    } while (i1 < 0x3ff);
    p1->next = 0x400;

    g_InitCS_141296990(g_Cs2_16721D2D0);
    Pool40* p2 = g_Pool2_1672191E0;
    g_Free2_16721D2B8.head = 0;
    g_Free2_16721D2B8.base = p2;
    g_Free2_16721D2B8.tail = 0xff;
    g_Free2_16721D2B8.stride = 0x40;
    g_Free2_16721D2B8.capacity = 0x100;
    g_Free2_16721D2B8.count = 0;
    u32 i2 = 0;
    do
    {
        ++i2;
        p2->next = i2;
        ++p2;
    } while (i2 < 0xff);
    p2->next = 0x100;

    g_SemVal_16721D318 = 2;
    g_SemPadA_16721D320 = 0;
    g_SemPadB_16721D328 = 0;
    g_Sem_16721D310 = g_CreateSem_141296748(nullptr, 0, 0x7fffffff, nullptr, 0, 0x1f0003);
    g_InitCS_141296990(g_Cs3_16721D280);
    g_InitCS_141296990(g_Cs4_16721D2C0);
    g_InitEvt_1412969A8(g_Evt1_16721D300);

    g_ByteA_16721DA68 = 0;
    for (int i = 1; i < 19; ++i)
        g_ListA_16721D360[i].next = &g_ListA_16721D360[i - 1];
    for (int i = 0; i < 6; ++i)
        g_InitFlags_16721D330[i] = ~0ULL;
    g_ListA_16721D360[0].next = nullptr;
    for (int i = 0; i < 19; ++i)
        g_ListA_16721D360[i].data = 0;
    for (int i = 1; i < 15; ++i)
        g_ListB_16721D750[i].next = &g_ListB_16721D750[i - 1];
    for (int i = 1; i < 14; ++i)
        g_ListB_16721D750[i].data = 0;

    g_Thr_16721D328 = g_CreateThr_1412967D0(nullptr, 0, (void*)Worker_140439B90, nullptr, 0, nullptr);
    g_ByteB_16721DA69 = 1;
}

// Unbinds all 16 SRV slots across VS/PS/CS/GS/DS/HS stages and clears g_DirtySrvs.
// @decomp va=0x140410bb0 symbol=ClearAllSRVs_140410BB0 status=cleaned name=ClearAllSRVs subsys=rendering
extern "C" DECOMP_NOINLINE void ClearAllSRVs_140410BB0()
{
    g_Ctx_14D3F7F08->vtbl->SetSRV40(g_Ctx_14D3F7F08, 0, 16, g_NullSrvsA_14D403140);
    g_Ctx_14D3F7F08->vtbl->SetSRV50(g_Ctx_14D3F7F08, 0, 16, g_NullSrvsB_14D403120);
    g_Ctx_14D3F7F08->vtbl->SetSRVc8(g_Ctx_14D3F7F08, 0, 16, g_NullSrvsA_14D403140);
    g_Ctx_14D3F7F08->vtbl->SetSRVd0(g_Ctx_14D3F7F08, 0, 16, g_NullSrvsB_14D403120);
    g_Ctx_14D3F7F08->vtbl->SetSRVf8(g_Ctx_14D3F7F08, 0, 16, g_NullSrvsA_14D403140);
    g_Ctx_14D3F7F08->vtbl->SetSRV100(g_Ctx_14D3F7F08, 0, 16, g_NullSrvsB_14D403120);
    g_DirtySrvs_14D403268 = 0;
}

// Initializes texture allocation/dimensions from an image object, binds it, and marks it loaded.
// @decomp va=0x1403d98a0 symbol=LoadTexFromImg_1403D98A0 status=cleaned name=LoadTextureFromImage subsys=rendering
extern "C" DECOMP_NOINLINE ImgObj* LoadTexFromImg_1403D98A0(TexObj* tex, ImgObj* img)
{
    img->vtbl->fn10(img, 0x20, 0x20, 1, 0xc, tex->flags, 1, ~0u);
    u32 flags = img->vtbl->GetFlags(img);
    u32 mips = img->vtbl->GetMips(img);
    u32 fmt = img->vtbl->GetFmt(img);
    u32 d = img->vtbl->GetD(img);
    u32 h = img->vtbl->GetH(img);
    u32 w = img->vtbl->GetW(img);
    TexAlloc_1403D5A10(tex, w, h, d, 0, fmt, mips, flags);
    tex->w = (u16)img->vtbl->GetW(img);
    tex->h = (u16)img->vtbl->GetH(img);
    tex->d = 1;
    g_TexReg_141986CC0->vtbl->BindTex(g_TexReg_141986CC0, tex, img, 0);
    TexFinish_1403D8C80(tex, img);
    tex->flags &= ~0x800u;
    tex->state |= 1u;
    return img;
}

// Captures a render-target rect, maps it, converts pixels into outBuf, and releases the temporary resource.
// @decomp va=0x140404640 symbol=ReadbackCapture_140404640 status=cleaned name=ReadbackRenderTargetCapture subsys=rendering
extern "C" DECOMP_NOINLINE void ReadbackCapture_140404640(u32 x, u32 y, u32 w, u32 h, void* outBuf, u32 outFmt, u32 dstPitch, u8 flag)
{
    ResObj* res = (ResObj*)CaptureRT_140404470(x, y, w, h, flag);
    if (res)
    {
        MappedSubres mapped;
        g_Ctx_14D3F7F08->vtbl->Map(g_Ctx_14D3F7F08, res, 0, 1, 0, &mapped);
        ConvertPixels_1401B7510(mapped.pData, flag ? 0x18 : 0, outBuf, outFmt, w, h, mapped.rowPitch, dstPitch);
        g_Ctx_14D3F7F08->vtbl->Unmap(g_Ctx_14D3F7F08, res, 0);
        ((void (__fastcall*)(void*))res->vtbl[2])(res);
    }
}

// Flushes pending work and enqueues the paired CmdCbA/CmdCbB callbacks when command submission is enabled.
// @decomp va=0x1403fbba0 symbol=QueueDoubleCmd_1403FBBA0 status=cleaned name=QueueDoubleRenderCommand subsys=rendering
extern "C" DECOMP_NOINLINE void QueueDoubleCmd_1403FBBA0()
{
    PreCmd_1403DF090();
    if (g_CmdEnabled_14171AC60 > 0)
    {
        CmdBuf* c1 = g_CmdAlloc_1411DF288((void*)CmdTargetA_14026AA10, 8, 7);
        *(void**)(c1->base + c1->offset) = (void*)CmdCbA_1403FBB00;
        g_CmdSubmit_1411DF290(8);
        CmdBuf* c2 = g_CmdAlloc_1411DF288((void*)CmdTargetA_14026AA10, 8, 7);
        *(void**)(c2->base + c2->offset) = (void*)CmdCbB_1403FB500;
        g_CmdSubmit_1411DF290(8);
    }
}

