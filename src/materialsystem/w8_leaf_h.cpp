#include "tier0/platform.h"
#include <intrin.h>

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

