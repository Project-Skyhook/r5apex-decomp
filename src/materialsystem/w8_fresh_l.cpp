// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdarg.h>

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
extern "C" s32 AllocSlot_1404363F0(void* pool);
extern "C" DeviceObj* g_D3DDevice_14D3F7E88;
extern "C" BufPair g_SrvBufs_167198720[32];

extern "C" CmdBuf* (__fastcall* g_CmdAlloc_1411DF288)(void* fn, u32 bytes, u32 align);
extern "C" void (__fastcall* g_CmdSubmit_1411DF290)(u32 sz);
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
extern "C" void TlsRingGrow_1403DE3F0(s32 idx, u32 bytes);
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

