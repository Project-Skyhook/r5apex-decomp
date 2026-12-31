// D3D11 structured buffer lifecycle, async IO init, render target capture, and register dump.
// @decomp-flags /GA

#include "tier0/platform.h"
#include <intrin.h>
#include <stdarg.h>

extern "C" s32 AllocSlot_1404363F0(void* pool);
extern "C" void TlsRingGrow_1403DE3F0(s32 idx, u32 bytes);
extern "C" void* CaptureRT_140404470(u32 x, u32 y, u32 w, u32 h, u8 flag);

// --- fresh_l ---
namespace detail_fresh_l
{
namespace W8FreshL
{
struct RegDumpCtx
{
    u8 pad00[0x78];
    u64 rax, rcx, rdx, rbx, rsp, rbp, rsi, rdi;
    u64 r8, r9, r10, r11, r12, r13, r14, r15, rip;
    u8 pad100[0xa0];
    u8 xmm[16][16];
};

struct TexSlot
{
    u8 pad00[0x4e];
    u16 flags;
    u8 pad50[0x08];
};

struct DeviceVtbl
{
    void* pad00[3];
    s32 (__fastcall* CreateBuffer)(void* self, const void* desc, const void* initData, void** outBuf);
    void* pad20[3];
    s32 (__fastcall* CreateSRV)(void* self, void* res, const void* desc, void** outSrv);
};

struct DeviceObj
{
    DeviceVtbl* vtbl;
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

struct BufPair
{
    void* buf;
    void* srv;
};

struct StreamReader
{
    u8 pad00[0x2b0];
    u8* cur;
    u8 pad2b8[0x290];
    size_t skipRem;
    size_t dstRem;
    u8* dst;
    size_t totalRem;
};

struct PoolBlock
{
    PoolBlock* next;
    u32 size;
    u32 used;
};

struct AllocObj
{
    void* (__fastcall** vtbl)(void* self, u32 size, u32 align);
};

struct TlsBufState
{
    u8 pad00[0x24];
    s32 curOffset;
    u8 pad28[0x04];
    s32 savedOffset;
    u8 pad30[0x20];
    char buf[0x1000];
};

struct TlsCmdState
{
    u8 pad00[0x10];
    s32 cmdMode;
};

struct CmdBuf
{
    void* pad00;
    u8* base;
    u32 offset;
};

struct TlsRingEntry
{
    u8* base;
    s32 offset;
    u32 pad0c;
    s32 limit;
    u8 pad14[0x2c];
};

struct TlsRingIdx
{
    u8 pad00[0x28];
    s32 idx;
};

extern "C" void DumpU64_140447DC0(void* ctx, const char* name, u64 val);
extern "C" void DumpXmm_140447E60(void* ctx, const char* name, const void* val);

extern "C" void AllocTexHandles_140412D40(u16* out, s32 count);
extern "C" void CreateTex_1404126D0(u32 handle, u32 w, u32 h, u32 depth, u32 fmt, u32 mip, u32 a7, u32 a8, u32 flags, void* a10, s32 a11, const char* name, u8 a13);
extern "C" u32 g_ScreenW_14D3F7FF8;
extern "C" u32 g_ScreenH_14D3F8000;
extern "C" u32 g_TexGenCount_14D40301C;
extern "C" u16 g_TexBase_141323110;
extern "C" u16 g_SomeBase_1413230A0;
extern "C" u16 g_HalfResParticles_14D3F801C;
extern "C" u16 g_HalfResDepth_14D3F8020;
extern "C" u16 g_HalfResPrev_14D3F8024;
extern "C" u16 g_HalfResFlag_14D3F8028;
extern "C" u8  g_HalfResInited_14D3F802C;
extern "C" u16 g_VolLightSrc_14D3F821C;
extern "C" u16 g_VolLightPrev_14D3F838C;
extern "C" u16 g_VolLightA_14D3F8390;
extern "C" u16 g_VolLightB_14D3F8394;
extern "C" u16 g_VolLightC_14D3F8398;
extern "C" TexSlot** g_TexSlots_167200438;

extern "C" u64* GetPrintfOpts_1401B5A00();
extern "C" s32 __stdio_common_vsprintf_1411ABF48(u64 options, char* buf, size_t count, const char* fmt, void* locale, va_list args);

extern "C" void (__fastcall* g_LockCS_141296998)(void* cs);
extern "C" void (__fastcall* g_UnlockCS_1412969E0)(void* cs);
extern "C" u8 g_SrvCs_167198700[];
extern "C" u8 g_SrvPool_167198680[];
static FORCEINLINE s32 AllocSlot_1404363F0(void* pool) { return ::AllocSlot_1404363F0(pool); }
extern "C" DeviceObj* g_D3DDevice_14D3F7E88;
extern "C" BufPair g_SrvBufs_167198720[32];

extern "C" CmdBuf* (__fastcall* g_CmdAlloc_14C1DF318)(void* fn, u32 bytes, u32 align);
extern "C" void (__fastcall* g_CmdSubmit_14C1DF328)(u32 sz);
extern "C" void CmdTarget_140223EB0();
extern "C" void CmdTarget_14026AA10();
extern "C" s32 g_BitQHead_1635A70B8;
extern "C" u64 g_BitQMask_1635A70B0;
extern "C" s32 g_BitQRing_1635A70C8[64];
extern "C" s32 g_BitQCur_1635A70C0;
extern "C" s32 g_ModeA_1635A79FC;
extern "C" s32 g_ModeB_1635A7A00;
extern "C" void ModeFinish_1412951E1();

extern "C" void (__fastcall* g_PoolLock_1412969E8)(void* cs);
extern "C" void (__fastcall* g_PoolUnlock_141296A08)(void* cs);
extern "C" u8 g_PoolCs_1635A64B8[];
extern "C" PoolBlock* g_PoolCur_1635A6498;
extern "C" AllocObj* g_PoolAlloc_1635A6490;
extern "C" u32 g_PoolBlockSz_1635A649C;
extern "C" void PoolNodeCbA_140420C30();
extern "C" void PoolNodeCbB_1403B5140();

extern "C" void* MemCpy_14119E100(void* dst, const void* src, size_t n);

extern "C" __declspec(thread) s32 t_cmdMode;
extern "C" __declspec(thread) s32 t_tlsBufOff;
extern "C" __declspec(thread) s32 t_tlsBufSaved;
extern "C" __declspec(thread) s32 t_ringIdx;
extern "C" __declspec(thread) char t_tlsBuf[0x1000];
extern "C" TlsRingEntry g_TlsRing_1635A7298[];
static FORCEINLINE void TlsRingGrow_1403DE3F0(s32 idx, u32 bytes) { ::TlsRingGrow_1403DE3F0(idx, bytes); }
extern "C" void TlsRingSentinel_1403DE2E0();

extern "C" __declspec(thread) TlsBufState* g_tlsBuf;
static FORCEINLINE TlsBufState* GetTlsBuf()
{
    TlsBufState** p = (TlsBufState**)*(void**)__readgsqword(0x58);
    return *p;
}
}
using namespace W8FreshL;

// Dumps all x64 GPRs, RIP, and XMM0..XMM15 from an exception/register context.
// @decomp va=0x140447f60 symbol=DumpRegContext_140447F60 status=cleaned name=DumpRegisterContext subsys=rendering
extern "C" DECOMP_NOINLINE void DumpRegContext_140447F60(void* out, const RegDumpCtx* ctx)
{
    DumpU64_140447DC0(out, "rax", ctx->rax);
    DumpU64_140447DC0(out, "rbx", ctx->rbx);
    DumpU64_140447DC0(out, "rcx", ctx->rcx);
    DumpU64_140447DC0(out, "rdx", ctx->rdx);
    DumpU64_140447DC0(out, "rsp", ctx->rsp);
    DumpU64_140447DC0(out, "rbp", ctx->rbp);
    DumpU64_140447DC0(out, "rsi", ctx->rsi);
    DumpU64_140447DC0(out, "rdi", ctx->rdi);
    DumpU64_140447DC0(out, "r8 ", ctx->r8);
    DumpU64_140447DC0(out, "r9 ", ctx->r9);
    DumpU64_140447DC0(out, "r10", ctx->r10);
    DumpU64_140447DC0(out, "r11", ctx->r11);
    DumpU64_140447DC0(out, "r12", ctx->r12);
    DumpU64_140447DC0(out, "r13", ctx->r13);
    DumpU64_140447DC0(out, "r14", ctx->r14);
    DumpU64_140447DC0(out, "r15", ctx->r15);
    DumpU64_140447DC0(out, "rip", ctx->rip);
    DumpXmm_140447E60(out, "xmm0 ", ctx->xmm[0]);
    DumpXmm_140447E60(out, "xmm1 ", ctx->xmm[1]);
    DumpXmm_140447E60(out, "xmm2 ", ctx->xmm[2]);
    DumpXmm_140447E60(out, "xmm3 ", ctx->xmm[3]);
    DumpXmm_140447E60(out, "xmm4 ", ctx->xmm[4]);
    DumpXmm_140447E60(out, "xmm5 ", ctx->xmm[5]);
    DumpXmm_140447E60(out, "xmm6 ", ctx->xmm[6]);
    DumpXmm_140447E60(out, "xmm7 ", ctx->xmm[7]);
    DumpXmm_140447E60(out, "xmm8 ", ctx->xmm[8]);
    DumpXmm_140447E60(out, "xmm9 ", ctx->xmm[9]);
    DumpXmm_140447E60(out, "xmm10", ctx->xmm[10]);
    DumpXmm_140447E60(out, "xmm11", ctx->xmm[11]);
    DumpXmm_140447E60(out, "xmm12", ctx->xmm[12]);
    DumpXmm_140447E60(out, "xmm13", ctx->xmm[13]);
    DumpXmm_140447E60(out, "xmm14", ctx->xmm[14]);
    DumpXmm_140447E60(out, "xmm15", ctx->xmm[15]);
}

static FORCEINLINE u16 CreateNamedTexL(u32 w, u32 h, u32 fmt, u32 flags, const char* name, u8 a13)
{
    ++g_TexGenCount_14D40301C;
    u16 tex;
    AllocTexHandles_140412D40(&tex, 1);
    CreateTex_1404126D0(tex, w, h, 1, fmt, 1, 0, 1, flags, nullptr, -1, name, a13);
    return tex;
}
} // namespace detail_fresh_l

// --- fresh_m ---
namespace detail_fresh_m
{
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
extern "C" void (__fastcall* g_InitializeSRWLock_141296970)(void* cs);
extern "C" void (__fastcall* g_InitCS_1412969B0)(void* cs);
extern "C" void (__fastcall* g_InitializeConditionVariable_141296738)(void* evt);
extern "C" void* (__fastcall* g_CreateSemaphoreExW_1412966E8)(void*, s32, s32, void*, u32, u32);
extern "C" void* (__fastcall* g_CreateThr_1412967D0)(void*, size_t, void*, void*, u32, u32*);
extern "C" u8 g_Cs1_16721D220[];
extern "C" u8 g_Cs2_16721D260[];
extern "C" u8 g_Cs3_16721D280[];
extern "C" u8 g_Cs4_16721D2C0[];
extern "C" u8 g_Evt1_16721D300[];
extern "C" FreeList g_Free1_16721D200;
extern "C" FreeList g_Free2_16721D240;
extern "C" Pool10 g_Pool1_167215200[0x400];
extern "C" Pool40 g_Pool2_167219200[0x100];
extern "C" u64 g_SemVal_16721D318;
extern "C" u64 g_SemPadA_16721D320;
extern "C" u64 g_SemPadB_16721D328;
extern "C" void* g_Sem_16721D308;
extern "C" void* g_Thr_16721D310;
extern "C" u64 g_InitFlags_16721D330[6];
extern "C" Node38 g_ListA_16721D360[19];
extern "C" Node38 g_ListB_16721D750[15];
extern "C" u8 g_ByteA_16721DA68;
extern "C" u8 g_ByteB_16721DA69;
extern "C" void Worker_140439B90();

// Globals for 0x140410bb0
extern "C" ContextObj* g_Ctx_14D3F7F10;
extern "C" void* g_NullSrvsA_14D403150[16];
extern "C" void* g_NullSrvsB_14D4030D0[16];
extern "C" u32 g_DirtySrvs_14D403214;

// Globals for 0x1403d98a0
extern "C" void TexAlloc_1403D5A10(TexObj* tex, u32 w, u32 h, u32 d, u32 a5, u32 fmt, u32 mips, u32 flags);
extern "C" void TexFinish_1403D8C80(TexObj* tex, ImgObj* img);
extern "C" TexRegObj* g_TexReg_141986DC8;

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
static FORCEINLINE void* CaptureRT_140404470(u32 x, u32 y, u32 w, u32 h, u8 flag)
{
    return reinterpret_cast<void*>(::CaptureRT_140404470(static_cast<u32>(x), static_cast<u32>(y), static_cast<u32>(w), static_cast<u32>(h), flag));
}
extern "C" void ConvertPixels_1401B7510(void* dst, s32 fmt, const void* outBuf, u32 outFmt, u32 w, u32 h, u32 srcPitch, u32 dstPitch);

// Globals for 0x1403fbba0
extern "C" void PreCmd_1403DF090();
extern "C" s32 g_CmdEnabled_14171AC64;
extern "C" CmdBuf* (__fastcall* g_CmdAlloc_14C1DF318)(void* fn, u32 sz, u32 align);
extern "C" void (__fastcall* g_CmdSubmit_14C1DF328)(u32 sz);
extern "C" void CmdTargetA_14026AA50();
extern "C" void CmdCbA_1403FBB20();
extern "C" void CmdCbB_1403FB510();

// Globals for 0x140439300
extern "C" void* (__fastcall* g_CreateFileA_1412967F8)(const char*, u32, u32, void*, u32, u32, void*);
extern "C" s32 (__fastcall* g_GetFileSizeEx_141296710)(void*, u64*);
extern "C" void (__fastcall* g_LockCS_1412969F8)(void*);
extern "C" void (__fastcall* g_UnlockCS_141296A18)(void*);
extern "C" u8 g_FileCs_16721D1E0[];
extern "C" u8 g_FilePool_16721D1A0[];
static FORCEINLINE s32 AllocSlot_1404363F0(void* pool) { return ::AllocSlot_1404363F0(pool); }
extern "C" FileSlot g_Files_167215160[0x400];

// Globals for 0x1403de660
extern "C" __declspec(thread) s32 t_ringIdx;
extern "C" TlsRingEntry g_TlsRing_1635A7268[];
static FORCEINLINE void TlsRingGrow_1403DE3F0(s32 idx, u32 bytes) { ::TlsRingGrow_1403DE3F0(idx, bytes); }
}
using namespace W8FreshM;

// Initializes async I/O free-lists (0x400 x 0x10B, 0x100 x 0x40B), critical sections, semaphore, event, and worker thread.
// @decomp va=0x140439d90 symbol=InitAsyncSystem_140439D90 status=cleaned name=InitAsyncIOSystem subsys=rendering
extern "C" DECOMP_NOINLINE void InitAsyncSystem_140439D90()
{
    g_InitializeSRWLock_141296970(g_Cs1_16721D220);
    g_Free1_16721D200.tail = 0x3ff;
    Pool10* p1 = g_Pool1_167215200;
    g_Free1_16721D200.head = 0;
    g_Free1_16721D200.base = p1;
    g_Free1_16721D200.count = 0;
    g_Free1_16721D200.stride = 0x10;
    g_Free1_16721D200.capacity = 0x400;
    u32 i1 = 0;
    do
    {
        ++i1;
        p1->next = i1;
        ++p1;
    } while (i1 < 0x3ff);
    p1->next = 0x400;

    g_InitializeSRWLock_141296970(g_Cs2_16721D260);
    Pool40* p2 = g_Pool2_167219200;
    g_Free2_16721D240.head = 0;
    g_Free2_16721D240.base = p2;
    g_Free2_16721D240.tail = 0xff;
    g_Free2_16721D240.stride = 0x40;
    g_Free2_16721D240.capacity = 0x100;
    g_Free2_16721D240.count = 0;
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
    g_Sem_16721D308 = g_CreateSemaphoreExW_1412966E8(nullptr, 0, 0x7fffffff, nullptr, 0, 0x1f0003);
    g_InitializeSRWLock_141296970(g_Cs3_16721D280);
    g_InitializeSRWLock_141296970(g_Cs4_16721D2C0);
    g_InitializeConditionVariable_141296738(g_Evt1_16721D300);

    g_ByteA_16721DA68 = 0;
    for (int i = 1; i < 19; ++i)
        g_ListA_16721D360[i].next = &g_ListA_16721D360[i - 1];
    for (int i = 0; i < 6; ++i)
        g_InitFlags_16721D330[i] = ~0ULL;
    g_ListA_16721D360[0].data = 0;
    g_ListA_16721D360[0].next = nullptr;
    for (int i = 1; i < 19; ++i)
        g_ListA_16721D360[i].data = 0;
    for (int i = 1; i < 15; ++i)
        g_ListB_16721D750[i].next = &g_ListB_16721D750[i - 1];
    for (int i = 1; i < 14; ++i)
        g_ListB_16721D750[i].data = 0;

    g_Thr_16721D310 = g_CreateThr_1412967D0(nullptr, 0, (void*)Worker_140439B90, nullptr, 0, nullptr);
    g_ByteB_16721DA69 = 1;
}

// Unbinds all 16 SRV slots across VS/PS/CS/GS/DS/HS stages and clears g_DirtySrvs.
// @decomp va=0x140410bb0 symbol=ClearAllSRVs_140410BB0 status=cleaned name=ClearAllSRVs subsys=rendering
extern "C" DECOMP_NOINLINE void ClearAllSRVs_140410BB0()
{
    g_Ctx_14D3F7F10->vtbl->SetSRV40(g_Ctx_14D3F7F10, 0, 16, g_NullSrvsA_14D403150);
    g_Ctx_14D3F7F10->vtbl->SetSRV50(g_Ctx_14D3F7F10, 0, 16, g_NullSrvsB_14D4030D0);
    g_Ctx_14D3F7F10->vtbl->SetSRVc8(g_Ctx_14D3F7F10, 0, 16, g_NullSrvsA_14D403150);
    g_Ctx_14D3F7F10->vtbl->SetSRVd0(g_Ctx_14D3F7F10, 0, 16, g_NullSrvsB_14D4030D0);
    g_Ctx_14D3F7F10->vtbl->SetSRVf8(g_Ctx_14D3F7F10, 0, 16, g_NullSrvsA_14D403150);
    g_Ctx_14D3F7F10->vtbl->SetSRV100(g_Ctx_14D3F7F10, 0, 16, g_NullSrvsB_14D4030D0);
    g_DirtySrvs_14D403214 = 0;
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
    g_TexReg_141986DC8->vtbl->BindTex(g_TexReg_141986DC8, tex, img, 0);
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
        g_Ctx_14D3F7F10->vtbl->Map(g_Ctx_14D3F7F10, res, 0, 1, 0, &mapped);
        ConvertPixels_1401B7510(mapped.pData, flag ? 0x18 : 0, outBuf, outFmt, w, h, mapped.rowPitch, dstPitch);
        g_Ctx_14D3F7F10->vtbl->Unmap(g_Ctx_14D3F7F10, res, 0);
        ((void (__fastcall*)(void*))res->vtbl[2])(res);
    }
}

// Flushes pending work and enqueues the paired CmdCbA/CmdCbB callbacks when command submission is enabled.
// @decomp va=0x1403fbba0 symbol=QueueDoubleCmd_1403FBBA0 status=cleaned name=QueueDoubleRenderCommand subsys=rendering
extern "C" DECOMP_NOINLINE void QueueDoubleCmd_1403FBBA0()
{
    PreCmd_1403DF090();
    if (g_CmdEnabled_14171AC64 > 0)
    {
        CmdBuf* c1 = g_CmdAlloc_14C1DF318((void*)CmdTargetA_14026AA50, 8, 7);
        *(void**)(c1->base + c1->offset) = (void*)CmdCbA_1403FBB20;
        g_CmdSubmit_14C1DF328(8);
        CmdBuf* c2 = g_CmdAlloc_14C1DF318((void*)CmdTargetA_14026AA50, 8, 7);
        *(void**)(c2->base + c2->offset) = (void*)CmdCbB_1403FB510;
        g_CmdSubmit_14C1DF328(8);
    }
}
} // namespace detail_fresh_m

// --- fresh_n ---
namespace detail_fresh_n
{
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
extern "C" DeviceObj* g_D3DDevice_14D3F7F08;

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
struct alignas(16) RenderBlock
{
    __m128i data;
    u64 tail;
};
extern "C" RenderBlock g_RenderBlock_1672089A0;

// @decomp va=0x140418c80 symbol=Render_ClearZeroBuf status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Render_ClearZeroBuf()
{
    _mm_store_si128(&g_RenderBlock_1672089A0.data, _mm_setzero_si128());
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    g_RenderBlock_1672089A0.tail = zero;
}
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
    g_D3DDevice_14D3F7F08->vtbl->CreateBuffer(g_D3DDevice_14D3F7F08, &bd, &sub, outBuf);
    if (outStaging)
    {
        bd.usage = 3;
        bd.bindFlags = 0;
        bd.cpuAccessFlags = 0x20000;
        bd.miscFlags = 0x40;
        bd.structureByteStride = stride;
        g_D3DDevice_14D3F7F08->vtbl->CreateBuffer(g_D3DDevice_14D3F7F08, &bd, nullptr, outStaging);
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
        g_D3DDevice_14D3F7F08->vtbl->CreateBuffer(g_D3DDevice_14D3F7F08, &bd, &sub, outBuf);
    }
    else
    {
        g_D3DDevice_14D3F7F08->vtbl->CreateBuffer(g_D3DDevice_14D3F7F08, &bd, nullptr, outBuf);
    }

    if (outStaging)
    {
        bd.usage = 3;
        bd.bindFlags = 0;
        bd.cpuAccessFlags = 0x20000;
        g_D3DDevice_14D3F7F08->vtbl->CreateBuffer(g_D3DDevice_14D3F7F08, &bd, nullptr, outStaging);
    }

    if (outSrv)
    {
        SRVDesc srv;
        srv.format = 0;
        srv.viewDimension = 1;
        srv.firstElement = 0;
        srv.numElements = count;
        srv.pad10 = 0;
        g_D3DDevice_14D3F7F08->vtbl->CreateSRV(g_D3DDevice_14D3F7F08, *outBuf, &srv, outSrv);
    }

    if (outUav)
    {
        UAVDesc uav;
        uav.format = 0;
        uav.viewDimension = 1;
        uav.firstElement = 0;
        uav.numElements = count;
        uav.flags = 0;
        g_D3DDevice_14D3F7F08->vtbl->CreateUAV(g_D3DDevice_14D3F7F08, *outBuf, &uav, outUav);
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
} // namespace detail_fresh_n

// --- fresh_p ---
namespace detail_fresh_p
{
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

extern "C" DeviceObj* g_Device_14D3F7F08;
extern "C" CtxObj* g_DeviceContext_14D3F7F10;
extern "C" void* AllocHlBuf_1403EF6E0(u32 sz, u32 z, u32 cnt);
extern "C" void* MemCpy_14119E100(void* dst, const void* src, size_t n);
extern "C" void FreeBufSet_1403F2140(BufSet3f1* set);
extern "C" void EnsureGlobalBufs_1403F1B30(void* global);
extern "C" u8* g_GlobalSys_14C1DF458;

extern "C" void (__fastcall* g_LockCS_141296920)(void* cs);
extern "C" void (__fastcall* g_UnlockCS_141296928)(void* cs);
extern "C" u8 g_BufCs_167198920[];
extern "C" u8 g_BufPool_167198900[];
static FORCEINLINE s32 AllocSlot_1404363F0(void* pool) { return ::AllocSlot_1404363F0(pool); }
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

extern "C" void* g_Hwnd_1671FC580;
extern "C" u32 g_CapW_1671FB948;
extern "C" u32 g_CapH_1671FB94C;
extern "C" u32 g_CapX_1671FB938;
extern "C" u32 g_CapY_1671FB93C;
extern "C" void* g_CapDstBuf_1671FB940;
extern "C" void* (__fastcall* g_GetDC_141296C78)(void* hwnd);
extern "C" void* (__fastcall* g_CreateCompatDC_141296238)(void* hdc);
extern "C" void* (__fastcall* g_CreateCompatBmp_141296228)(void* hdc, s32 w, s32 h);
extern "C" void* (__fastcall* g_SelectObject_141296230)(void* hdc, void* obj);
extern "C" s32 (__fastcall* g_SetStretchBltMode_141296200)(void* hdc, s32 mode);
extern "C" s32 (__fastcall* g_StretchBlt_1412961E8)(void*, s32, s32, s32, s32, void*, s32, s32, s32, s32, u32);
extern "C" s32 (__fastcall* g_GetDIBits_1412961F8)(void*, void*, u32, u32, void*, void*, u32);
extern "C" s32 (__fastcall* g_ReleaseDC_141296AB8)(void*, void*);
extern "C" s32 (__fastcall* g_DeleteDC_141296248)(void*);
extern "C" s32 (__fastcall* g_DeleteObject_141296260)(void*);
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
        g_Device_14D3F7F08->vtbl->CreateBuffer(g_Device_14D3F7F08, &bd, &sub, outBuf);
    }
    else
    {
        g_Device_14D3F7F08->vtbl->CreateBuffer(g_Device_14D3F7F08, &bd, nullptr, outBuf);
    }
    if (outStaging)
    {
        bd.usage = 3;
        bd.bindFlags = 0;
        bd.cpuAccessFlags = 0x20000;
        g_Device_14D3F7F08->vtbl->CreateBuffer(g_Device_14D3F7F08, &bd, nullptr, outStaging);
    }
    if (outSrv)
    {
        SRVDesc srv;
        srv.format = 0;
        srv.viewDimension = 1;
        srv.firstElement = 0;
        srv.numElements = count;
        srv.pad10 = 0;
        g_Device_14D3F7F08->vtbl->CreateSRV(g_Device_14D3F7F08, *outBuf, &srv, outSrv);
    }
    if (outUav)
    {
        UAVDesc uav;
        uav.format = 0;
        uav.viewDimension = 1;
        uav.firstElement = 0;
        uav.numElements = count;
        uav.flags = 0;
        g_Device_14D3F7F08->vtbl->CreateUAV(g_Device_14D3F7F08, *outBuf, &uav, outUav);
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
    void* glob = g_GlobalSys_14C1DF458;
    if (!h->src->uploaded)
    {
        MappedSubres mapped;
        g_DeviceContext_14D3F7F10->vtbl->Map(g_DeviceContext_14D3F7F10, h->src->gpuBuf, 0, 4, 0, &mapped);
        MemCpy_14119E100(mapped.pData, h->src->srcData, h->src->byteSize);
        g_DeviceContext_14D3F7F10->vtbl->Unmap(g_DeviceContext_14D3F7F10, h->src->gpuBuf, 0);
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
            g_DeviceContext_14D3F7F10->vtbl->UpdateSubres(g_DeviceContext_14D3F7F10, ptrs[0], 0, &box, data, 0, 0);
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
            g_DeviceContext_14D3F7F10->vtbl->UpdateSubres(g_DeviceContext_14D3F7F10, ptrs[1], 0, &box, &row, 0, 0);
        }
        *(u32*)(h->dirtyObj + 0x10) = 0;
        h->lastGen = h->src->gen;
    }
}

// Captures the game window via GDI StretchBlt + GetDIBits into g_CapDstBuf as 24-bit RGB.
// @decomp va=0x140404ed0 symbol=CaptureGdiScreen_140404ED0 status=cleaned name=CaptureGdiScreen subsys=rendering
extern "C" DECOMP_NOINLINE void CaptureGdiScreen_140404ED0()
{
    void* hdc = g_GetDC_141296C78(g_Hwnd_1671FC580);
    s32 w = (s32)g_CapW_1671FB948;
    s32 h = (s32)g_CapH_1671FB94C;
    void* memDc = g_CreateCompatDC_141296238(hdc);
    void* bmp = g_CreateCompatBmp_141296228(hdc, w, h);
    g_SelectObject_141296230(memDc, bmp);
    g_SetStretchBltMode_141296200(memDc, 3);
    g_StretchBlt_1412961E8(memDc, 0, 0, w, h, hdc, 0, 0, (s32)g_CapX_1671FB938, (s32)g_CapY_1671FB93C, 0xcc0020u);

    BitMapInfoHeader bih = {};
    bih.biSize = 0x28;
    g_GetDIBits_1412961F8(memDc, bmp, 0, 0, nullptr, &bih, 0);
    if (bih.biBitCount != 0x18 || bih.biSizeImage <= 0)
    {
        bih.biSizeImage = (u32)(w * h * 3);
        bih.biBitCount = 0x18;
    }
    bih.biCompression = 0;
    g_GetDIBits_1412961F8(memDc, bmp, 0, (u32)bih.biHeight, g_CapDstBuf_1671FB940, &bih, 0);
    if (hdc)
        g_ReleaseDC_141296AB8(nullptr, hdc);
    g_DeleteDC_141296248(memDc);
    g_DeleteObject_141296260(bmp);
}
} // namespace detail_fresh_p

// --- fresh_q ---
namespace detail_fresh_q
{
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
extern "C" FmtEntry g_FmtTable_141716900[];
extern "C" void ReadbackCap_140404640(s32 x, s32 y, s32 w, s32 h, void* dst, s32 fmt, u32 pitch, u8 flag);
static FORCEINLINE ResObj* CaptureRT_140404470(s32 x, s32 y, s32 w, s32 h, u8 flag)
{
    return reinterpret_cast<ResObj*>(::CaptureRT_140404470(static_cast<u32>(x), static_cast<u32>(y), static_cast<u32>(w), static_cast<u32>(h), flag));
}
extern "C" CtxObj* g_DeviceContext_14D3F7F10;
extern "C" void BlitConvert_140404780(void* src, u32 srcPitchDwords, s32 sw, s32 sh, void* dst, s32 dw, s32 dh);
extern "C" void ConvertPix_1401B7510(void* src, s32 srcFmt, void* dst, s32 dstFmt, s32 w, s32 h, u32 srcPitch, u32 dstPitch);

// 0x1403dee90 globals
extern "C" u8 g_SyncState_1635A7300[];
extern "C" void FlushRing_1403DEB90(void* state);
extern "C" void PostFlushA_1403DEE10();
extern "C" void PostFlushB_1403E6860();
extern "C" u32 g_FrameGen_1635A7288;
extern "C" CmdBuf* (__fastcall* g_CmdAlloc_14C1DF318)(void* fn, u32 sz, u32 align);
extern "C" void (__fastcall* g_CmdSubmit_14C1DF328)(u32 sz);
extern "C" void CmdTarget_14026AA50();
extern "C" void CmdCb0_1403DE970();
extern "C" void CmdCb1_1403DE960();
extern "C" void CmdCb2_1403DE900();
extern "C" void CmdCb3_1403DE930();
extern "C" ModeHolder* g_SyncMode_141985BE8;
extern "C" u32 g_PendingJob_14171A9D8;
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
        const u8* fe = (const u8*)&g_FmtTable_141716900[fmt];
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
        g_DeviceContext_14D3F7F10->vtbl->Map(g_DeviceContext_14D3F7F10, tex, 0, 1, 0, &mapped);
        BlitConvert_140404780(mapped.pData, mapped.rowPitch >> 2, src->w, src->h, outBuf, dst->w, dst->h);
        g_DeviceContext_14D3F7F10->vtbl->Unmap(g_DeviceContext_14D3F7F10, tex, 0);
    }
    else
    {
        u8* tmp = (u8*)MAlloc((size_t)(dst->w * dst->h * 4));
        MappedSubres mapped;
        g_DeviceContext_14D3F7F10->vtbl->Map(g_DeviceContext_14D3F7F10, tex, 0, 1, 0, &mapped);
        BlitConvert_140404780(mapped.pData, mapped.rowPitch >> 2, src->w, src->h, tmp, dst->w, dst->h);
        g_DeviceContext_14D3F7F10->vtbl->Unmap(g_DeviceContext_14D3F7F10, tex, 0);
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
    ++g_FrameGen_1635A7288;
    CmdBuf* c = g_CmdAlloc_14C1DF318((void*)CmdTarget_14026AA50, 8, 7);
    *(void**)(c->base + c->offset) = (void*)CmdCb0_1403DE970;
    g_CmdSubmit_14C1DF328(8);

    switch (g_SyncMode_141985BE8->mode)
    {
    case 0:
    {
        JT_Wait_14045BF20(g_PendingJob_14171A9D8, 0, -1);
        g_PendingJob_14171A9D8 = 0x3000;
        CmdBuf* c2 = g_CmdAlloc_14C1DF318((void*)CmdTarget_14026AA50, 8, 7);
        *(void**)(c2->base + c2->offset) = (void*)CmdCb1_1403DE960;
        g_CmdSubmit_14C1DF328(8);
        break;
    }
    case 1:
    {
        JT_Wait_14045BF20(g_PendingJob_14171A9D8, 0, -1);
        g_PendingJob_14171A9D8 = 0x3000;
        break;
    }
    case 2:
    {
        JT_Wait_14045BF20(g_PendingJob_14171A9D8, 0, -1);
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
        g_PendingJob_14171A9D8 = (((u32)(j->gen >> 32)) & 0xfffff000u) | idx | 0x3000u;
        CmdBuf* c2 = g_CmdAlloc_14C1DF318((void*)CmdTarget_14026AA50, 8, 7);
        *(void**)(c2->base + c2->offset) = (void*)CmdCb2_1403DE900;
        g_CmdSubmit_14C1DF328(8);
        break;
    }
    case 3:
    {
        JT_Wait_14045BF20(g_PendingJob_14171A9D8, 0, -1);
        g_PendingJob_14171A9D8 = 0x3000;
        CmdBuf* c2 = g_CmdAlloc_14C1DF318((void*)CmdTarget_14026AA50, 8, 7);
        *(void**)(c2->base + c2->offset) = (void*)CmdCb3_1403DE930;
        g_CmdSubmit_14C1DF328(8);
        break;
    }
    }
}
} // namespace detail_fresh_q
