// CTexture, CMaterialSystem, and CMatRenderContext virtual methods and buddy allocator.

#include "tier0/platform.h"
#include <intrin.h>
#include <cstdarg>

// --- leaf_g ---
namespace detail_leaf_g
{
namespace W8LeafG
{

struct IObj { void** vtbl; };

// --- 0x140439b50 ---
struct ErrCtx
{
    u8 pad00[0x10];
    u64 expected10;         // +0x10
};
struct ErrWrap
{
    u8 pad00[0x18];
    ErrCtx* ctx18;          // +0x18
};
extern "C" int g_ErrDepth_14d40b2a8;
extern "C" void ReportErr_140439960(ErrCtx*, u8, u32);

// --- 0x1403d2550 ---
struct MemRange
{
    s64 end00;              // +0x00
    u8 pad08[0x10];
    s64 start18;            // +0x18
    u8 pad20[0x48];
};
static_assert(sizeof(MemRange) == 0x68, "MemRange size");
extern "C" int g_MemIdx_14c1db0d4;
extern "C" MemRange g_MemRanges_1635a6fd0[];

// --- 0x1403ca510 & 0x1403cf270 ---
extern "C" u32 g_RefA_1671fc5b4;
extern "C" u32 g_RefB_1671fc5b8;
extern "C" u32 g_RefVal_1671fc5bc;

// --- 0x140410f50 ---
struct PoolSlot808
{
    u8 data[0x800];
    u8 used;
    u8 pad[7];
};
static_assert(sizeof(PoolSlot808) == 0x808, "PoolSlot808 size");
extern "C" PoolSlot808 g_PoolSlots_1671fe540[];
extern "C" PoolSlot808 g_PoolSlotsEnd_167200560;

// --- 0x1403d2df0 ---
extern "C" u8 g_ColorR_1635a652a;
extern "C" u8 g_ColorG_1635a652b;
extern "C" u8 g_ColorB_1635a652d;
extern "C" u32 g_ColorPacked_14c198a9c;
extern "C" void ApplyColor_1404093f0(int);

// --- 0x1403c6580 & 0x1403c6550 ---
extern "C" void Fn_1403feef0();
extern "C" void Fn_1403ffa70();
extern "C" void Fn_1403ff250();
extern "C" void Fn_1403ff350();
extern "C" void Fn_1403feba0();
extern "C" void Fn_1403fec00();
extern "C" void Fn_1403fec40();

// --- 0x14040a120 & 0x1403d0d40 ---
extern "C" u32 g_DirtyMask_14198a154;
extern "C" int g_StackTops_14198a158[];
extern "C" int g_StackTop3_14198a164;

// --- 0x1404111d0 ---
extern "C" s16 g_RTIndexBias_141322f68;
extern "C" u8** g_RTTable_167200588;

// --- 0x1403f08b0 ---
extern "C" IObj* g_pD3D11Ctx_14d3f7f10;
struct ResSlot20 { void* ptr; u8 pad[0x18]; };
extern "C" ResSlot20 g_ResSlots_167198980[];

// --- 0x140408f30 & 0x1403d0720 ---
extern "C" u8 g_ImageBase_140000000[];
extern "C" u32 g_CurSlot_1671fcff8;
extern "C" int g_SlotMap_1671fcfb8[];
extern "C" u32 g_SlotCounts_14d3fc4d8[];
extern "C" void* GetSlotObj_140408ea0(void*);

// --- 0x14041e540, 0x14041cde0, 0x140420f80 ---
struct ShaderDesc
{
    u8 pad00[0x50];
    u32 val50;              // +0x50
};
struct ShaderState8
{
    u64 q00;                // +0x00
    u64 q08;                // +0x08
};
struct ShaderState9
{
    u8 pad00[0x38];
    u64 q38;                // +0x38
    u8 pad40[0x28];
    void* p68;              // +0x68
    u8 pad70[0x14];
    u32 val84;              // +0x84
};
extern "C" void g_ShaderTbl_1413638a8();
extern "C" void g_ShaderTbl_141363168();
extern "C" void g_ShaderTbl_141364c90();

// --- 0x14041c180, 0x14041b570 ---
struct ShaderParamWrap
{
    u8 pad00[0x08];
    u32* flags;             // +0x08
};

// --- 0x1403cdfa0, 0x1403d1850, 0x1403d2060, 0x1403d3d50 ---
extern "C" void Call410010_140410010(int, int, int, u8, void*);
extern "C" void Call405070_140405070(void*, void*, void*, int, int);
extern "C" void Call40F5D0_14040f5d0(int, void*, int, void*, int);

// --- 0x1403da760, 0x1403d7820, 0x1403d7850, 0x1403d7790 ---
struct TextureObj
{
    void** vtbl;            // +0x00
    u8 pad08[0x0C];
    u32 flags14;            // +0x14
    u8 pad18[0x04];
    long refCount1C;        // +0x1C
    long mask20;            // +0x20
    u8 pad24[0x14];
    u16 handleCount38;      // +0x38
    u8 pad3A[0x0E];
    u16* handles48;         // +0x48
};
extern "C" u8 g_TexReady_14d3f143c;
extern "C" void BindTex_1404131a0(int, u16);

// --- 0x1403d42b0 ---
struct Stack50Ctx
{
    u8 pad00[0x280];
    int top280;             // +0x280
};
extern "C" void PopState_14040b460(void*);

// --- 0x1403df250 ---
extern "C" int g_CommitHead_1635a7310;
extern "C" long long g_CommitTail_1635a7318;

// --- 0x1403d1890 ---
extern "C" u16 g_StateWordA_163fe900c;
extern "C" u16 g_StateWordB_163fe900e;

// --- 0x1403d2a60 ---
struct CtxStack
{
    u8 pad00[0x58];
    u8* base58;             // +0x58
    u8 pad60[0x10];
    int top70;              // +0x70
};

// --- 0x1403d32f0 ---
struct MatState
{
    u8 pad00[0xD3C48];
    u16 tag;                // +0xD3C48
    u8 padD3C4A[0x06];
    u8 flag;                // +0xD3C50
};
extern "C" MatState* g_pMatState_14171ae80;

// --- 0x1403d4810 ---
extern "C" int g_CamVal_141989c38;
extern "C" u8 g_CamByte_141989c3c;
extern "C" u8 g_CamBuf_141989c40[];
extern "C" void SetCam_1403cb1d0(void*, const void*);

// --- 0x1403e0230 ---
struct ShaderSys
{
    u8 pad00[0x08];
    u8 disabled08;          // +0x08
};
extern "C" int g_Mode_14171a9b4;

} // namespace W8LeafG
using namespace W8LeafG;

// Subtracts the active scissor/view ref value from *out when both ref dimensions are positive.
// @decomp va=0x1403ca510 symbol=CMaterialSystem_vfunc_147 status=cleaned name=CMaterialSystem::vfunc_147 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_147(void* self, int a, int* out)
{
    (void)self;
    (void)a;
    bool valid = (g_RefA_1671fc5b4 > 0 && g_RefB_1671fc5b8 > 0);
    *out -= valid ? static_cast<int>(g_RefVal_1671fc5bc) : 0;
}

// Returns the active ref value when both ref dimensions are positive, otherwise 0.
// @decomp va=0x1403cf270 symbol=CMatQueuedRenderContext_vfunc_136 status=cleaned name=CMatQueuedRenderContext::vfunc_136 subsys=rendering
extern "C" DECOMP_NOINLINE u32 CMatQueuedRenderContext_vfunc_136(void* self)
{
    (void)self;
    bool valid = (g_RefA_1671fc5b4 > 0 && g_RefB_1671fc5b8 > 0);
    return valid ? g_RefVal_1671fc5bc : 0;
}

// Dispatches D3D11 context vtable slot 0x78 on the masked resource slot (idx & 0x7FF).
// @decomp va=0x1403f08b0 symbol=UpdateResSlot_1403f08b0 status=cleaned name=UpdateResourceSlot subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateResSlot_1403f08b0(u32 idx)
{
    typedef void (*Fn)(IObj*, void*, u32);
    reinterpret_cast<Fn>(g_pD3D11Ctx_14d3f7f10->vtbl[0x78 / 8])(
        g_pD3D11Ctx_14d3f7f10, g_ResSlots_167198980[idx & 0x7FFu].ptr, 0);
}

// Returns the last texture handle via vtable slot 0x158 when flag 0x10000 is set and handleCount >= 1.
// @decomp va=0x1403da760 symbol=CTexture_vfunc_44 status=cleaned name=CTexture::vfunc_44 subsys=rendering
extern "C" DECOMP_NOINLINE u16 CTexture_vfunc_44(TextureObj* self)
{
    if (!(self->flags14 & 0x10000u))
        return 0;
    u16 n = self->handleCount38;
    if (n < 1)
        return 0;
    typedef u16 (*Fn)(TextureObj*, int);
    return reinterpret_cast<Fn>(self->vtbl[0x158 / 8])(self, static_cast<int>(n) - 1);
}

// Advances the inline command-buffer head by bytes and atomically adds the delta to the tail counter.
// @decomp va=0x1403df250 symbol=CommitInline_1403df250 status=cleaned name=CommitInlineCommandBytes subsys=rendering
extern "C" DECOMP_NOINLINE void CommitInline_1403df250(int bytes)
{
    int head = g_CommitHead_1635a7310;
    long long tail = g_CommitTail_1635a7318;
    int next = head + bytes;
    long long delta = static_cast<long long>(static_cast<u32>(next)) - static_cast<long long>(static_cast<u32>(tail));
    g_CommitHead_1635a7310 = next;
    _InterlockedExchangeAdd64(&g_CommitTail_1635a7318, delta);
}

// Atomically increments texture refcount and optionally sets the usage-bit counter at +0x20.
// @decomp va=0x1403d7820 symbol=CTexture_vfunc_14 status=cleaned name=CTexture::vfunc_14 subsys=rendering
extern "C" DECOMP_NOINLINE void CTexture_vfunc_14(TextureObj* self, int bit)
{
    if (bit != -1)
        _InterlockedExchangeAdd(&self->mask20, 1 << bit);
    _InterlockedIncrement(&self->refCount1C);
}

// Atomically decrements texture refcount and optionally decrements the usage-bit counter at +0x20.
// @decomp va=0x1403d7850 symbol=CTexture_vfunc_15 status=cleaned name=CTexture::vfunc_15 subsys=rendering
extern "C" DECOMP_NOINLINE void CTexture_vfunc_15(TextureObj* self, int bit)
{
    if (bit != -1)
        _InterlockedExchangeAdd(&self->mask20, -1 << bit);
    _InterlockedDecrement(&self->refCount1C);
}

// Binds texture handle at index idx when texture rendering is initialized.
// @decomp va=0x1403d7790 symbol=CTexture_vfunc_34 status=cleaned name=CTexture::vfunc_34 subsys=rendering
extern "C" DECOMP_NOINLINE void CTexture_vfunc_34(TextureObj* self, int arg, int idx)
{
    if (g_TexReady_14d3f143c)
        BindTex_1404131a0(arg, self->handles48[idx]);
}
} // namespace detail_leaf_g

// --- leaf_h ---
namespace detail_leaf_h
{
namespace W8LeafH
{

struct IObj { void** vtbl; };

extern "C" u8 g_ImageBase_140000000[];
extern "C" u32 g_CurSlot_1671fcff8;
extern "C" int g_SlotMap_1671fcfb8[];
extern "C" u32 g_SlotCounts_14d3fc4d8[];

struct Mat4x4 { float m[4][4]; };

struct TextureObj
{
    u8 pad00[0x10];
    u16 refHandle10;        // +0x10
    u8 pad12[0x26];
    u16 handleCount38;      // +0x38
    u8 pad3A[0x0E];
    u16* handles48;         // +0x48
};

struct PoolAlloc
{
    u8 pad00[0x10];
    u32 elemSize18_dummy;
};

struct PoolWrap
{
    u8 pad00[0x10];
    u8 inner10[8];
    u32 stride18;           // +0x18
    u32 pad1C;
    u32 base20;             // +0x20
};

struct StateObj
{
    u8 pad00[0x10];
    u32 max10;              // +0x10
    u32 pad14;
    u64 q18;                // +0x18
};

struct ShaderPair
{
    u8* bytes;              // +0x00
    u32* flags;             // +0x08
};

struct ShaderSysParam
{
    u8 pad00[0x88];
    u32* data88;            // +0x88
};

struct PerfBlock
{
    u8 pad00[0x1CA4C];
    u16 tag1CA4C;           // +0x1CA4C
};

extern "C" u8 g_TexReady_14d3f143c;
extern "C" void BindTex_1404131a0(int, u16);
extern "C" void FreeHandle_1404112d0(u16);
extern "C" void FreeSlot_140436450(void*, u32);
extern "C" void Call40A4F0_14040a4f0(void*, void*, u16, u8);
extern "C" void Call410080_140410080(void*, void*, int, u8);
extern "C" void Call4101E0_1404101e0(void*, void*, int, u8);
extern "C" void Call40FEA0_14040fea0(void*, void*, void*, int);
extern "C" void Call415430_140415430(void*, int, void*, void*);
extern "C" void Call4082B0_1404082b0(int, void*, int, void*);
extern "C" void Call3DD8C0_1403dd8c0(ShaderPair*, int);
extern "C" void Call4396F0_1404396f0(void*);
extern "C" void Call413260_140413260(int, u16);
extern "C" void* Copy_14119e100(void*, const void*, size_t);

extern "C" PerfBlock* g_pPerfBlock_14d3f7d30;
extern "C" u8 g_CbCountA_14d3f143d;
extern "C" void* g_CbListA_1671fc800[];
extern "C" u8 g_CbCountB_14d3f143e;
extern "C" void* g_CbListB_1671fc7e0[];
extern "C" int g_ViewIdx_1671fc7cc;
extern "C" void* g_Views_1671fc7b8[];
extern "C" u32 g_BitFlags_14d3fc740;
extern "C" u32 g_DirtyBits_141989d64;
extern "C" int g_StateVal_14198a050;
extern "C" int g_StateVal2_141989c5c;
extern "C" u32 g_Counters_167215204[];
extern "C" u8 g_Slots40_167219200[];
extern "C" IObj g_ObjA_141f03730;
extern "C" IObj g_ObjB_14187aa40;
extern "C" u8 g_CopySrc_14d3f7f60[];
extern "C" u16 g_RTBase_141322df8;

} // namespace W8LeafH
using namespace W8LeafH;

// Binds texture handle slot 0 when texture rendering is initialized.
// @decomp va=0x1403d7770 symbol=CTexture_vfunc_35 status=cleaned name=CTexture::vfunc_35 subsys=rendering
extern "C" DECOMP_NOINLINE void CTexture_vfunc_35(TextureObj* self, int arg)
{
    if (g_TexReady_14d3f143c)
        BindTex_1404131a0(arg, self->handles48[0]);
}
} // namespace detail_leaf_h

// --- matsys_small_a ---
namespace detail_matsys_small_a
{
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
} // namespace detail_matsys_small_a

// --- matsys_small_b ---
namespace detail_matsys_small_b
{
namespace W8MatSysSmallB
{

struct CmdBuf
{
    u64 reserved;
    u8* data;           // +0x08
    u32 writeOff;       // +0x10
    u32 readOff;        // +0x14
};

struct IVtblObj
{
    void** vtbl;
};

using PlayFn = void (*)(CmdBuf*);
extern "C" CmdBuf* Reserve_1403DE660(PlayFn fn, u32 bytes, u32 alignMask);
extern "C" void Commit_1403DF1B0(u32 bytes);
extern "C" void Flush_1403DF090();
extern "C" CmdBuf* (*g_pReserve_14c1df318)(PlayFn, u32, u32);
extern "C" void (*g_pCommit_14c1df328)(u32);

extern "C" void Play_1402a0370(CmdBuf*);
extern "C" void Play_14026aa50(CmdBuf*);
extern "C" void Exec_1403cc350();
extern "C" void Exec_1404081f0();
extern "C" void Exec_140408430();
extern "C" void Exec_1403d0634();
extern "C" void Exec_1403d05d4();
extern "C" void Exec_140405690();

extern "C" IVtblObj g_Mgr_14187aa40;
extern "C" void Call40ff90_14040ff90(void*, u32, void*, u32, u32, void*);
extern "C" void Call409a10_140409a10(void*, void*, u32);
extern "C" u8 g_Buf_141ab6b80[];
extern "C" u32 g_MaxSlot_141cfab80;
extern "C" u8 g_SlotArr_141ab6bdc[];
extern "C" u32 g_LastSlot_141ab6b78;
extern "C" u32 g_FmtMap_14130adc0[];
extern "C" void HwCfgInit_140416980(void*);
extern "C" IVtblObj* g_Slots_163fea100[0x20];
extern "C" IVtblObj* AllocSlot_14041a870(u64 idx);
extern "C" void LoadTex_14041d120(void*, int, u32, bool);
extern "C" void* g_Vtbl_141367230;
extern "C" void OpDelete_14117fcf0(void*, size_t);
extern "C" void ReadAsync_140439490(u64, u64, u64, u64, u64, u64, u32);
extern "C" void Call439680_140439680(u32, void*, void*);
extern "C" void CheckAsync_1404396f0(void*, void*, void*);
extern "C" u8 g_AsyncArr_167219200[];
extern "C" u8 g_AsyncState_16721923f[];
extern "C" u8 g_AsyncCS_16721d280[];
extern "C" void (*g_pEnterCS_141296960)(void*);
extern "C" void (*g_pLeaveCS_141296968)(void*);
extern "C" void* BuddyAlloc_14043c290(void*, u32);
extern "C" void* GetListHead_14043cf10(void*);
extern "C" u8 g_ListCS_167ed8508[];
extern "C" int PakStart_140441c60(u64, u64, u64, u64);
extern "C" bool PakWait_140441520(int, void*);
extern "C" void Call441ed0_140441ed0(u32);
extern "C" void Call4418a0_1404418a0(u32);
extern "C" void* AllocFnA_14046cd60();
extern "C" void* AllocFnB_14046cd70();
extern "C" void Free442170_140442170(void*);

struct QueuedCtx
{
    u8 pad00[0x100];
    void* inner100;     // +0x100
};

struct HwCfg
{
    u8 pad00[0x08];
    u32 flags08;        // +0x08
};

struct ListHdr
{
    u8 pad00[0x18];
    void* head18;       // +0x18
};

struct ListNode
{
    u8 pad00[0x10];
    void* next10;       // +0x10
};

struct BuddyHdr
{
    u8 pad00[0x14];
    u32 maxOrder14;     // +0x14
    u32 topBit18;       // +0x18
};

} // namespace W8MatSysSmallB
using namespace W8MatSysSmallB;

// --- Queued vfuncs & playbacks ---

// --- HardwareConfigDX11 & misc ---

// Computes the buddy-allocator order from size - 1 via BSR64, clamped to maxOrder14, and delegates to BuddyAlloc.
// @decomp va=0x14043c3a0 symbol=BuddyAllocWrap_14043c3a0 status=cleaned name=BuddyAllocator_AllocBySize subsys=rendering
extern "C" DECOMP_NOINLINE void* BuddyAllocWrap_14043c3a0(BuddyHdr* self, u64 size)
{
    unsigned long idx;
    u32 bits = _BitScanReverse64(&idx, size - 1) ? static_cast<u32>((idx + 1) & 0x3F) : 0u;
    int order = static_cast<int>(self->topBit18 - bits);
    if (order <= 0)
        return nullptr;
    u32 maxO = self->maxOrder14;
    return BuddyAlloc_14043c290(self, static_cast<u32>(order) <= maxO ? static_cast<u32>(order) : maxO);
}
} // namespace detail_matsys_small_b

