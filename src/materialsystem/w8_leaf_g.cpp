#include "tier0/platform.h"
#include <intrin.h>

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

