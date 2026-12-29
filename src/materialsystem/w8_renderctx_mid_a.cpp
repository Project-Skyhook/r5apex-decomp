// Wave 8 — CMatRenderContext and CTexture mid-size functions
// Side A exact-match reconstructions for r5apex.exe (MSVC 14.13.26128)

#include <cstdarg>
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ShaderApiVtbl
{
    u8 pad00[0x40];
    void (__fastcall* SetConstant40)(void* self, s32 reg, s32 count, const void* data); // +0x40
    u8 pad48[0x28];
    void (__fastcall* GetBuf70)(void* self, void* vb, s32 a, s32 b, void** outPtr); // +0x70
    void (__fastcall* UnlockVB)(void* self, void* vb, s32 count); // +0x78
    u8 pad80[0x60];
    void (__fastcall* DestroyQuery)(void* self, void* query); // +0xE0
    u8 padE8[0x80];
    void (__fastcall* SetScissorRect)(void* self, s32 enable, const void* rect); // +0x168
    u8 pad170[0x08];
    void (__fastcall* CopyRenderTarget)(void* self, void* dst, void* src); // +0x178
};

struct ShaderApiObj
{
    ShaderApiVtbl* vtbl;
};

struct DeviceVtbl
{
    u8 pad00[0xC0];
    void (__fastcall* CreateQuery)(void* self, u64* desc, void** outQuery); // +0xC0
};

struct DeviceObj
{
    DeviceVtbl* vtbl;
};

struct ITextureVtbl
{
    u8 pad00[0x18];
    s32 (__fastcall* GetActualWidth)(void* self);
    s32 (__fastcall* GetActualHeight)(void* self);
    u8 pad28[0x130];
    u16 (__fastcall* GetHandle)(void* self, s32 idx); // +0x158
};

struct ITextureObj
{
    ITextureVtbl* vtbl;
};

struct MeshDesc
{
    void* ptr00;            // +0x00
    s32 arg08;              // +0x08
    u16 arg0C;              // +0x0C
    u16 pad0E;
    s32 arg10;              // +0x10
    s32 arg14;              // +0x14
    void* ptr18;            // +0x18
    u8 flag20;              // +0x20
};

struct DrawRange8
{
    u32 a;                  // +0x00
    u32 b;                  // +0x04
    u16 c;                  // +0x08
};

struct DrawRange10
{
    void* pad00;
    void* ptr08;            // +0x08
    u16 c;                  // +0x10
};

struct DrawRange2
{
    u32 a;                  // +0x00
    u32 b;                  // +0x04
};

struct StackFrame
{
    ITextureObj* renderTargets[1];
    u8 pad08[0x88 - 0x08];
    u16 val88;              // +0x88 (offset -0x18 from next frame)
    u8 pad8A[0xA0 - 0x8A];
};

struct Rect16
{
    u32 a, b, c, d;
};

struct RenderCtx
{
    u8 pad00[0x30];
    ITextureObj* boundTex[2]; // +0x30
    u8 pad40[0x18];
    StackFrame* stack;      // +0x58
    u8 pad60[0x10];
    s32 stackTop;           // +0x70
    u8 pad74[0x0C];
    Rect16* scissorStack;   // +0x80
    u8 pad88[0x10];
    s32 scissorTop;         // +0x98
    u8 pad9C[0x84];
    void* mat120;           // +0x120
    u16 val128;             // +0x128
    u8 pad12A[0x06];
    void* mat130;           // +0x130
    u16 val138;             // +0x138
    u8 pad13A[0x14A];
    u8 depthFlagStack[4];   // +0x284
    s32 depthFlagTop;       // +0x288
};

struct QueryNode
{
    void* queries[4];       // +0x00
    u8 pad20[0x04];
    s32 frame;              // +0x24
    s32 index;              // +0x28
    u8 used[4];             // +0x2C
    QueryNode* next;        // +0x30
    QueryNode* prev;        // +0x38
};

struct ArenaState
{
    u64 cur;                // +0x00
    u64 end;                // +0x08
    u8 pad10[0x08];
    u64 mark;               // +0x18
    u8 pad20[0x11];
    u8 locked;              // +0x31
    u8 pad32[0x0E];
    s64 threshold;          // +0x40
    u8 pad48[0x18];
    u64 minAdvance;         // +0x60
};

struct FormatEntry
{
    u8 pad00[0x08];
    u8 bytesPerElem;        // +0x08
    u8 pad09[0x06];
    u8 flags0F;             // +0x0F
};

struct TextureEntry
{
    u8 pad00[0x10];
    void* resource;         // +0x10
    void* srv;              // +0x18
    u8 pad20[0x18];
    void* view38;           // +0x38
    u8 pad40[0x10];
    u16 count50;            // +0x50
    u8 pad52[0x06];
};

struct CTextureObj
{
    u8 pad00[0x14];
    u32 flags;              // +0x14
    u8 pad18[0x0C];
    u32 field24;            // +0x24
    u8 pad28[0x08];
    u16 w;                  // +0x30
    u16 h;                  // +0x32
    u16 d;                  // +0x34
    u8 pad36[0x02];
    u16 arraySize;          // +0x38
    u8 pad3A[0x0E];
    u16* handles;           // +0x48
    u8 pad50[0x20];
    u8* propTable;          // +0x70
    u8 pad78[0x10];
    s32 propCount;          // +0x88
};

struct PropEntry
{
    u32 keyAndFlags;        // +0x00
    u32 valOrSize;          // +0x04
    void* ptr;              // +0x08
};

struct BufGrowth
{
    void* data;             // +0x00
    s64 cap;                // +0x08
    s64 mode;               // +0x10
    u8 pad18[0x11];
    u8 flags29;             // +0x29
    u8 pad2A[0x06];
    s64 size;               // +0x30
};
} // namespace

extern "C"
{
extern ShaderApiObj* g_pShaderAPI_14d3f7f10;
extern DeviceObj* g_pDevice_14d3f7f08;
extern void* g_DynamicVB_14d3fc5f0;
extern void* g_DynamicIB_14d3fc5f8;
extern void* g_DynamicMesh_14d3fc5e8;
extern void* g_StaticIB_141f02d10;
extern s32 g_DynamicVBOffset_14d3fc5d8;
extern s32 g_DynamicVBPad_14d3fc5dc;
extern s32 g_BatchIdx_1671fcff8;
extern s32 g_BatchMap_1671fcfb8[];
extern s32 g_BatchRemaining_14d3fc4d8[];

extern void __fastcall DispatchDrawCall_14040d850(
    void* mesh, void* vb, s32 arg08, s32 arg10, s32 arg28, u8 flag30,
    void* ib, u32 a40, u32 a48, u32 a50, void* a58, s32 primType, void* a68);

extern void __fastcall DispatchDrawCall2_14040dcb0(
    void* mesh, void* vb, s32 arg08, s32 arg10, s32 a28, s32 a30,
    void* ib, u32 a40, u32 a48, void* a50, s32 a58, void* a60, u32 a68);

extern u16 g_CullStateA_163fea328;
extern u16 g_CullStateB_163fea32a;

extern FormatEntry g_FormatTable_141716900[];
extern void __fastcall UploadTexture_140404640(
    s32 a, s32 b, s32 c, s32 d, void* data, s32 fmt, s32 pitch, u8 flag);

extern s32 g_QueryFrame_1635a7130;

extern s32 g_ArenaIdx_14c1db0d4;
extern s32 g_ArenaFlag_14c1db0d8;
extern ArenaState g_Arenas_1635a6fd0[];
extern void __fastcall ArenaTrim_140479980(void* ctx, u64 target);

extern u16 g_TexHandleBase_141322df8;
extern u16 g_TexPoolBase_141322f68;
extern TextureEntry** g_TexPool_167200588;

extern void __fastcall BindTexSlot_140411680(s32 slot, u16 handle);

extern void* g_DefaultMat_14c1df3a8;
extern u8 g_MatFlag_14d3f143c;
extern void __fastcall ReleaseMat_14040be10(void* mat);

extern void __fastcall CopyTexHandles_140411260(u16 dst, u16 src);
extern void __fastcall ClearWithColor_140404380(u8 r, u8 g, u8 b);

extern u32 g_RenderFlags_14d3fc740;
extern s32 g_RenderFlagState_14d3fc748;
extern u8 g_RenderFlagBool_141989c4c;
extern u32 g_DirtyFlags_141989d64;
extern void __fastcall UpdateRenderFlags_14040bdb0();

extern u16 g_SavedTexA_14d3f7f20;
extern void* g_SavedPtrA_14d3f7f20;
extern u16 g_SavedIdxA_14d3f7f28;
extern u16 g_SavedIdxB_14d3f7f2a;
extern u16 g_SavedIdxC_14d3f7f2c;
extern s16 g_SavedHandle_14d3f7f30;
extern void* g_SavedPtrB_14d3f7f38;

extern void __fastcall FlushPassA_1404133c0(s32 arg);
extern void __fastcall FlushPassB_1404134d0();
extern u16 g_AltTexHandle_141ab6b28;

extern u32 g_ClipMask_14198a13c;

extern void* __fastcall AllocQueryNode_1403ddc70();
extern s32 g_StackIdx_14d3fd060;
extern u8 g_StackData_14d3fc740[];

extern void* __fastcall GetTlsSlot_1401dbca0();
extern int __fastcall VsnPrintf_1411b8de4(u64 opts, char* buf, size_t maxCount, const char* fmt, va_list args);

extern void __fastcall BufGrow_140269550(BufGrowth* buf, s64 needed);
extern void __fastcall BufResize_1401c78e0(BufGrowth* buf, s64 size);

extern void* g_TlsObjs_14c1df0f0[];
extern void* __fastcall AllocTlsObj_1405a0d00();

extern u32 __fastcall ComputeTexSize_1401bfcd0(u32 w, u32 h, u32 d, u32 mips, u32 fmt, void* extra);
}

// Copies texture handle idx from src to dst via CopyTexHandles_140411260.
// @decomp va=0x1403d3d00 symbol=CMatRenderContext_vfunc145_1403d3d00 status=cleaned name=CMatRenderContext::vfunc_145 subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall CMatRenderContext_vfunc145_1403d3d00(
    void* self, ITextureObj* dst, ITextureObj* src, s32 idx)
{
    (void)self;
    u16 hd = dst->vtbl->GetHandle(dst, idx);
    u16 hs = src->vtbl->GetHandle(src, idx);
    CopyTexHandles_140411260(hd, hs);
}

