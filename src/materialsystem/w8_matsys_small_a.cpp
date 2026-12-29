#include "tier0/platform.h"
#include <intrin.h>
#include <cstdarg>

namespace W8MatSysSmallA
{

struct IVtblObj
{
    void** vtbl;
};

struct CmdBuf
{
    u64 reserved;
    u8* data;           // +0x08
    u32 writeOff;       // +0x10
};

using PlayFn = void (*)(CmdBuf*);
extern "C" void Play_140223eb0(CmdBuf*);
extern "C" void Play_14026aa50(CmdBuf*);
extern "C" void Exec_1403f07d0();
extern "C" void Exec_140414280();
extern "C" void Exec_140406ba0();
extern "C" void Exec_1401b3280();
extern "C" void Exec_1403fea80();

extern "C" CmdBuf* Reserve_1403DE660(PlayFn fn, u32 bytes, u32 alignMask);
extern "C" void Commit_1403DF1B0(u32 bytes);
extern "C" void Flush_1403DF090();
extern "C" CmdBuf* (*g_pReserve_14c1df318)(PlayFn, u32, u32);
extern "C" void (*g_pCommit_14c1df328)(u32);

extern "C" IVtblObj* FindTex_1403e5990(const char* name);
extern "C" void Call408020_140408020(u32, u32, u32, void*, void*, u32, void*);
extern "C" void* Call3ef6e0_1403ef6e0(u32, u32, u32);
extern "C" void Call3b40c0_1403b40c0(void*, void*);
extern "C" void Call3f0640_1403f0640(u32, u32, u64, u32, u16);
extern "C" int Call1bfcd0_1401bfcd0(u32, u32, u32, u32, u32, u64);
extern "C" void PushCallback_1401e97e0(void* vec, void (**fn)());
extern "C" void Call3e54b0_1403e54b0();
extern "C" void Call3e52a0_1403e52a0(u32, u32);
extern "C" void Dtor_1403cabd0(void*);
extern "C" void Dtor_1403b9d70(void*);
extern "C" void Dtor_1403bb460(void*);
extern "C" void Dtor_1404024e0(void*);
extern "C" void OpDelete_14117fcf0(void*, size_t);
extern "C" void ClearRTSlot_140411680(int slot, u16 h);
extern "C" void ClearMem_14119ffd0(void*, int, size_t);
extern "C" void Call408a50_140408a50();
extern "C" void Call40be10_14040be10(void*, u16);
extern "C" void BaseVf10_1403d27c0(void*);
extern "C" void BaseVf9_1403d2880(void*, u64, u64, u64, u32);
extern "C" void BaseVf7_1403d2970(void*, u64, u64, u64, u32);
extern "C" void FlushMode_14040d7f0();
extern "C" void LockTex_1403ddd80(void*, void*);
extern "C" void Call47fdc0_14047fdc0(void*);
extern "C" void Call33d690_14033d690(void*, u16*);
extern "C" void Call3de820_1403de820();
extern "C" void Call45b310_14045b310(void*, void*);
extern "C" void (*g_pEnterCS_141296960)(void*);
extern "C" void (*g_pLeaveCS_141296968)(void*);
extern "C" int (*g_pCheckWin_141296ac0)(void*);
extern "C" void (*g_pShowWin_141296c38)(void*, int);
extern "C" void Call47fff0_14047fff0(char*, const char*, int, bool);
extern "C" void Call4800a0_1404800a0(const char*);
extern "C" int FormatStr_1402292c0(char*, size_t, const char*, va_list);
extern "C" void Call3fee90_1403fee90(u16);
extern "C" void Call4147f0_1404147f0(u32);
extern "C" void StdStrCopy_14119f20c(const void* src, void* dst);
extern "C" void StdStrFree_14119f29c(void* s);

extern "C" u8 g_ListACount_14d3f143d;
extern "C" void* g_ListA_1671fc800[];
extern "C" u8 g_ListBCount_14d3f143e;
extern "C" void* g_ListB_1671fc7e0[];
extern "C" int g_MatSysMode_14171a9b4;
extern "C" int g_MatSysFlag_1635a72b8;
extern "C" u16 g_CurTex_141ab6b70;
extern "C" u16 g_BaseTex_141322df8;
extern "C" IVtblObj* g_pD3D11Ctx_14d3f7f10;
extern "C" u8 g_ClearBuf_14d3fc4fc[0xB8];
extern "C" u64 g_ClearQ_14d3fc4e0[3];
extern "C" u32 g_ClearD_14d3fc4f8;
extern "C" IVtblObj* g_pDefaultTex_14c1df3a8;
extern "C" u8 g_Flag_14d3f143c;
extern "C" u32 g_CurMode_14d3fc74c;
extern "C" u16 g_TexA_141989d60;
extern "C" u16 g_TexB_141989d62;
extern "C" u8 g_Ctx118_1635a70b0[];
extern "C" void* g_Vtbl_14135ccb0;
extern "C" void* g_Vtbl_1412c0290;
extern "C" void* g_Vtbl_1412c02a8;
extern "C" void* g_Vtbl_1412c02e8;
extern "C" void* g_Vtbl_14135fe70;
extern "C" void* g_TexReg_14d40e7d0;
extern "C" u32 g_FrameIdx_14171a9d8;
extern "C" u8 g_FrameHist_167ee3e00[];
extern "C" u8 g_CS_16717fcc0[];
extern "C" const char g_Str_14135db48[];
extern "C" u8* g_TexTbl_14c1df458;
extern "C" u8 g_Flag_14172dccc;
extern "C" void* g_DebugTex_14d403080[];
extern "C" IVtblObj* g_pSwapChain_1671fc598;
extern "C" void* g_hWnd_1671fc580;
extern "C" void* g_Query_1671fc760;

struct MatSys
{
    u8 pad00[0x998];
    void (**cbs998)();  // +0x998
    u8 pad9A0[0x10];
    int cbCount9B0;     // +0x9B0
    u8 pad9B4[0x41];
    u8 flag9F5;         // +0x9F5
};

struct RenderCtx
{
    void** vtbl;
    u8 pad08[0x18];
    u32 val20;          // +0x20
    u8 pad24[0xD4];
    u8 flagF8;          // +0xF8
    u8 padF9[0x27];
    IVtblObj* tex120;   // +0x120
    u16 val128;         // +0x128
};

} // namespace W8MatSysSmallA
using namespace W8MatSysSmallA;

// @decomp va=0x1403c6700 symbol=MatSys_vfunc_176 status=cleaned name=CMaterialSystem::vfunc_176 subsys=rendering
extern "C" DECOMP_NOINLINE void MatSys_vfunc_176(void* self, u32 a, u32 b, u64 c)
{
    (void)self;
    Call3f0640_1403f0640(a, b, c, 0, 0x10);
}

// Clears 8 resource view slots starting at index 0x47 via D3D11 context vtable slot 0x40.
// @decomp va=0x1403d16a0 symbol=RenderCtx_vfunc_42 status=cleaned name=CMatRenderContext::vfunc_42 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderCtx_vfunc_42(void* self)
{
    (void)self;
    void* nulls[8] = {};
    typedef void (*Fn)(IVtblObj*, u32, u32, void**);
    reinterpret_cast<Fn>(g_pD3D11Ctx_14d3f7f10->vtbl[0x40 / 8])(g_pD3D11Ctx_14d3f7f10, 0x47, 1, nulls);
}

// Scalar deleting destructor for std::exception-derived string object (size 0x18).
// @decomp va=0x140401630 symbol=StdExDtor_140401630 status=cleaned name=StdException_ScalarDeletingDtor subsys=rendering
extern "C" DECOMP_NOINLINE void* StdExDtor_140401630(u64* self, u32 flags)
{
    self[0] = reinterpret_cast<u64>(&g_Vtbl_1412c0290);
    StdStrFree_14119f29c(self + 1);
    if (flags & 1)
        OpDelete_14117fcf0(self, 0x18);
    return self;
}

// Releases the locale facet pointer at +0x08 via vtable DecRef (+0x10) and deletes it if returned non-null.
// @decomp va=0x140401930 symbol=FacetHolder_Dtor status=cleaned name=LocaleFacetHolder_Dtor subsys=rendering
extern "C" DECOMP_NOINLINE void FacetHolder_Dtor(u8* self)
{
    IVtblObj* p = *reinterpret_cast<IVtblObj**>(self + 8);
    if (!p)
        return;
    typedef IVtblObj* (*DecFn)(IVtblObj*);
    IVtblObj* del = reinterpret_cast<DecFn>(p->vtbl[0x10 / 8])(p);
    if (del)
    {
        typedef void (*DtorFn)(IVtblObj*, int);
        reinterpret_cast<DtorFn>(del->vtbl[0x00 / 8])(del, 1);
    }
}

// Calls IDXGISwapChain::Present(0, 0) and minimizes the window (SW_MINIMIZE) if visible/active check returns 0.
// @decomp va=0x140406220 symbol=PresentHide_140406220 status=cleaned name=PresentAndMinimizeWindow subsys=rendering
extern "C" DECOMP_NOINLINE void PresentHide_140406220()
{
    typedef void (*Fn)(IVtblObj*, u32, u32);
    reinterpret_cast<Fn>(g_pSwapChain_1671fc598->vtbl[0x50 / 8])(g_pSwapChain_1671fc598, 0, 0);
    if (g_pCheckWin_141296ac0(g_hWnd_1671fc580) == 0)
        g_pShowWin_141296c38(g_hWnd_1671fc580, 6);
}

