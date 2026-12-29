// Wave 8 — Fresh non-overlapping rendering batch I
// Side A exact-match reconstructions for r5apex.exe (MSVC 14.13.26128)

#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct MemAllocVtblI;
struct MemAllocObjI
{
    MemAllocVtblI* vtbl;
};
struct MemAllocVtblI
{
    void* pad00;
    void* (__fastcall* Alloc)(MemAllocObjI* self, size_t size);
    void* pad10;
    void* pad18;
    void* pad20;
    void (__fastcall* Free)(MemAllocObjI* self, void* ptr);
};

struct MappedSubresI
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};

struct ShaderApiVtblI
{
    u8 pad00[0x40];
    void (__fastcall* SetConst40)(void* self, s32 reg, s32 count, void** data); // +0x40
    u8 pad48[0x20];
    void (__fastcall* SetPrim68)(void* self, s32 prim, u32 flags); // +0x68
    s32 (__fastcall* Map70)(void* self, void* res, u32 sub, s32 type, u32 flags, MappedSubresI* out); // +0x70
    void (__fastcall* Unmap78)(void* self, void* res, u32 sub); // +0x78
    u8 pad80[0x08];
    void (__fastcall* SetIA88)(void* self, void* il); // +0x88
    void (__fastcall* SetVB90)(void* self, s32 s, s32 n, void* v, u32 st, u32 off); // +0x90
    void (__fastcall* SetIB98)(void* self, void* ib, s32 fmt, u32 off); // +0x98
    u8 padA0[0x20];
    void (__fastcall* SetTopoC0)(void* self, s32 topo); // +0xC0
    void (__fastcall* SetResC8)(void* self, s32 reg, s32 count, void** data); // +0xC8
};
struct ShaderApiObjI
{
    ShaderApiVtblI* vtbl;
};

struct ComObjI
{
    void** vtbl;
};

struct CmdBufI
{
    u8 pad00[0x08];
    u8* data;               // +0x08
    u32 writeOff;           // +0x10
};

struct TexPtrPair
{
    u8 pad00[0x160];
    void* p160;             // +0x160
    void* p168;             // +0x168
};

struct SlotObjI
{
    u8 pad00[0x04];
    u16 h4;                 // +0x04
    u8 pad06[0x02];
    ComObjI* obj8;          // +0x08
    u8 pad10[0x08];
    ComObjI* obj18;         // +0x18
};

struct QueueLinkI
{
    QueueLinkI* prev;       // +0x00
    QueueLinkI* next;       // +0x08
};

struct StateObjI
{
    u8 pad00[0x14];
    u32 flags14;            // +0x14
    u32 flags18;            // +0x18
    u8 pad1C[0x1C];
    u16 count38;            // +0x38
    u8 pad3A[0x0E];
    void* data48;           // +0x48
};
} // namespace

extern "C"
{
extern ShaderApiObjI* g_pShaderAPI_14d3f7f10;
extern MemAllocObjI* g_pMemAlloc_14d40b538;
extern MemAllocObjI* __fastcall CreateGlobalMemAlloc_140462930();
extern void (__fastcall* g_EnterCS_141296960)(void*);
extern void (__fastcall* g_LeaveCS_141296968)(void*);

// Bik / Engine_Post
extern void __fastcall BindShaderTex_14041d120(void* ctx, s32 slot, u32 flags, u8 flag);

// 0x1403c0480
extern void __fastcall ShutdownA_1404199c0(s32 a);
extern void __fastcall ShutdownB_1404180c0();
extern void __fastcall ShutdownC_1403f46d0();
extern u8* g_SysA_14c1d7d48;
extern u8* g_SysB_14c1d7e98;

// 0x140410560
extern s32 g_CurTopo_14d3fc838;
extern void __fastcall FlushState_14040d520();

// 0x140405d90
extern void __fastcall UnbindTex_140411680(s32 slot, s32 val);
extern u16 g_BoundTexA_14d3f7f2c;
extern u16 g_BoundTexB_14d3f7f2a;
extern u16 g_BoundTexC_14d3f7f34;
extern u32 g_TexFreeCount_14d4030b8;
extern void __fastcall ReleaseTexHandle_140410f80(u16 h, u8 flag);

// 0x1403f07d0
extern u8 g_ResTable_167198980[];
extern u8 g_ResLock_167198990[];
extern void __fastcall FreeResSlot_140436450(void* tbl, u32 handle);

// 0x140407cc0
extern s32 __fastcall ParseInt_1411add80(const char* s);
extern ComObjI* g_pSysMgr_14d3f7ef0;
extern const char g_SysMgrName_14135ff18[];
extern const char g_EmptyStr_141324110[];

// 0x14041b3f0
extern ComObjI* g_pCvar_14d40b358;

// 0x1403d5dc0
extern void* g_TlsObjs_14c1df0f0[];
extern ComObjI* __fastcall AllocTlsObj_1405a0d00();

// 0x1403c9e30
extern ComObjI* __fastcall CreateMatBuf_1403e6240(
    void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

// 0x1403d35c0
extern u8 g_DynBufTbl_167198998[];

// 0x1403e2680
extern void* g_CmdVtbl_14135dfd0;

// 0x1403f0a30
extern void* g_TexTbl_167198990[];

// 0x14040d490
extern s32 g_BufIdx_141f02d78;
extern u8 g_BufArr_141989c00[];

// 0x1403ee3a0 / 0x1403ee270
extern const char g_WhiteTexName_14135db48[];
extern ComObjI* __fastcall FindTex_1403e5990(const char* name);
extern ComObjI* __fastcall GetTexIdx_1403e5cd0(s32 idx);
extern s16 g_TexBaseH_141322f68;
extern u8** g_TexPool_167200588;

// 0x140430ea0
extern volatile long g_SlotFlags_167214fe0[];
extern u8 g_SlotWarned_1696cc57b;
extern void (__fastcall* g_Sleep_141296ee0)(u32 ms);
extern void (__fastcall* g_SwitchThread_1412969f8)(u32 ms);

// 0x1404134d0
extern s16 g_TexBaseH2_141322fa8;
extern u16 g_TexCurH_141ab6ba0;
extern u8** g_TexPool2_167200568;
extern void* g_SampCache_1672005d0[];
extern void* __fastcall CreateSamp_140413050(u16 idx);

// 0x1403cfc30
extern CmdBufI* __fastcall CmdReserve_1403de660(void* fn, u32 sz, u32 align);
extern void __fastcall CmdCommit_1403df1b0(u32 sz);
extern void __fastcall CmdFlush_1403df090();
extern void __fastcall PlayCmd_1403d04b0();
extern void* g_CmdVtbl_141404720;

// 0x1403d2440
extern s32 g_RingInit_14c1db0d0;
extern s32 g_RingA_14c1db0d4;
extern s32 g_RingB_14c1db0d8;
extern u8 g_BufA_1635a6fc0[];
extern u8 g_BufB_1635a7000[];
extern const char g_NameA_14135b7c0[];
extern const char g_NameB_14135b770[];
extern void __fastcall InitRing_140479770(void* buf, const char* name, u32 sz, u32 align, u64 extra);

// 0x1403d6ff0 / 0x1403d5d40
extern s32 g_FlushCount_14171a9c0;
extern void __fastcall PlayTex_1403cb4d0();
extern void __fastcall TexCb_1403d6ee0();

// 0x1403fb040
extern u8 g_ShaderInit_14d3f7d84;
extern void __fastcall InitShader_1403fa780();
extern void __fastcall PlaySh_1403f58b0();
extern void __fastcall ShCb_1403faa90();

// 0x140414280
extern u32 g_MaxLod_14d403230;
extern u8 g_LodQueryObj_141f03710[];
extern void __fastcall UpdateLod_1404140f0();
extern ComObjI* g_LodListeners_167171c60[];
extern void __fastcall FinishLod_1403b38c0();

// 0x140405690
extern u8 g_SyncMode_14c1db0dc;
extern u32 g_PendingJob_14d3fc4c8;
extern void* g_PendingRes_1671fb940;
extern void __fastcall JT_Wait_14045bf20(u32 id, s32 a, s64 b);

// 0x1403e5840
extern ComObjI* __fastcall CreateTexRaw_1403d5620(void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern u8 g_TexMap_141986b20[];
extern void __fastcall InsertTex_1403e6a30(void* map, void* key, ComObjI** val);

// 0x1403f2140
extern void __fastcall FreeItem_1403efa10(void* p);

// 0x1403c95d0
extern ComObjI* g_CurMat_141ab6b00;
extern u16 g_CurMatId_141ab6b20;
extern u16 g_DefMatId_141322e40;
extern ComObjI* __fastcall LoadMat_1403e58c0(const char* name, void* a, void* b, u32 flags, void* extra);

// 0x140408430
extern u8 g_BufLock_163f0f380[];
extern u64 g_BufSubMask_1671fd000[];
extern u32 g_BufTotalBytes_14d3fc4c8;
}

// Maps mode (1..4) to internal buffer type, creates a material buffer, and adds a reference.
// @decomp va=0x1403c9e30 symbol=CMaterialSystem_vfunc115_1403c9e30 status=cleaned name=CMaterialSystem::vfunc_115 subsys=rendering
extern "C" DECOMP_NOINLINE ComObjI* __fastcall CMaterialSystem_vfunc115_1403c9e30(
    void* self, void* ctx, s32 a, s32 b, s32 c, s32 d, s32 mode, s32 e, s32 f)
{
    (void)self;
    s32 mapped;
    switch (mode)
    {
    case 1: mapped = 3; break;
    case 2: mapped = 2; break;
    case 3: mapped = 5; break;
    case 4: mapped = 4; break;
    default: mapped = 1; break;
    }
    ComObjI* buf = CreateMatBuf_1403e6240(ctx, a, b, c, d, mapped, e, f);
    using FnAddRef = void (__fastcall*)(ComObjI*, s32);
    reinterpret_cast<FnAddRef>(buf->vtbl[0x70 / 8])(buf, -1);
    return buf;
}

// Spin-acquires one of 32 atomic flag slots, yielding/sleeping between retries.
// @decomp va=0x140430ea0 symbol=sub_140430ea0 status=cleaned name=AcquireAtomicSlot32 subsys=rendering
extern "C" DECOMP_NOINLINE s32 __fastcall sub_140430ea0()
{
    for (;;)
    {
        for (s32 i = 0; i < 32; ++i)
        {
            if (g_SlotFlags_167214fe0[i] == 0)
            {
                if (_InterlockedCompareExchange(&g_SlotFlags_167214fe0[i], 1, 0) == 0)
                    return i;
            }
        }
        if (!g_SlotWarned_1696cc57b)
        {
            g_SlotWarned_1696cc57b = 1;
            g_Sleep_141296ee0(1);
        }
        g_SwitchThread_1412969f8(0);
    }
}

// Frees the target item and releases 3x3 COM interface pointers, then zeroes the 0x50-byte block.
// @decomp va=0x1403f2140 symbol=sub_1403f2140 status=cleaned name=FreeBufferSet3x3 subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_1403f2140(ComObjI** self)
{
    FreeItem_1403efa10(self[0]);
    self[0] = nullptr;
    using FnRel = void (__fastcall*)(ComObjI*);
    for (s32 i = 0; i < 3; ++i)
    {
        if (self[i + 4])
        {
            reinterpret_cast<FnRel>(self[i + 4]->vtbl[0x10 / 8])(self[i + 4]);
            self[i + 4] = nullptr;
        }
        if (self[i + 7])
        {
            reinterpret_cast<FnRel>(self[i + 7]->vtbl[0x10 / 8])(self[i + 7]);
            self[i + 7] = nullptr;
        }
        if (self[i + 1])
        {
            reinterpret_cast<FnRel>(self[i + 1]->vtbl[0x10 / 8])(self[i + 1]);
            self[i + 1] = nullptr;
        }
    }
    std::memset(self, 0, 0x50);
}

