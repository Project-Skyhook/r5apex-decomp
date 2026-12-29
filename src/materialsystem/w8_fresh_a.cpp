// Wave 8 — Fresh non-overlapping MaterialSystem / ShaderAPI utility functions
// Side A exact-match reconstructions for r5apex.exe (MSVC 14.13.26128)

#include "tier0/platform.h"
#include <cstdarg>
#include <cstring>
#include <intrin.h>

namespace
{
struct MemAllocVtbl;
struct MemAllocObj
{
    MemAllocVtbl* vtbl;
};
struct MemAllocVtbl
{
    void* pad00;
    void* (__fastcall* Alloc)(MemAllocObj* self, size_t size);
    void* pad10;
    void* pad18;
    void* pad20;
    void (__fastcall* Free)(MemAllocObj* self, void* ptr);
};

struct BlockHdr
{
    BlockHdr* next;         // +0x00
    s64 count;              // +0x08
};

struct CursorState
{
    BlockHdr* block;        // +0x00
    s64 idx;                // +0x08
};

struct MappedSubres
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};
struct ShaderApiVtbl
{
    u8 pad00[0x40];
    void (__fastcall* SetConst40)(void* self, s32 reg, s32 count, const void* data); // +0x40
    u8 pad48[0x28];
    void (__fastcall* LockBuf70)(void* self, void* buf, u32 subres, s32 mapType, u32 mapFlags, MappedSubres* out); // +0x70
    u8 pad78[0x108];
    void (__fastcall* Dispatch180)(void* self, void* res, s32 a, s32 b, void* c, s32 d, s32 e); // +0x180
    u8 pad188[0x98];
    void (__fastcall* SetTextures220)(void* self, s32 start, s32 count, void** arr, void* extra); // +0x220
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

struct CmdBuf
{
    u8 pad00[0x08];
    u8* data;
    u32 writeOff;
    u32 readOff;
};

struct NodeLink
{
    u32 offset;             // +0x00
    u32 flags;              // +0x04
    NodeLink* prev;         // +0x08
    NodeLink* next;         // +0x10
};

struct PoolOwner
{
    u8 pad00[0x60];
    NodeLink* head;         // +0x60
};

struct ArenaChunk
{
    ArenaChunk* next;       // +0x00
    u32 cap;                // +0x08
    u32 used;               // +0x0C
};

struct ArenaVtbl
{
    ArenaChunk* (__fastcall* AllocChunk)(ArenaVtbl* vtbl, u32 size, u32 align);
};

struct ArenaAlloc
{
    ArenaVtbl* vtbl;        // +0x00
    u32 chunkSize;          // +0x08
    u32 pad0C;
    u64 pad10;
    ArenaChunk* cur;        // +0x18
};

struct HashSlot
{
    void* key;
    u8 pad08[0x2C0 - 0x08];
};

struct RenderObj168
{
    void** vtbl;
};

struct DrawObjEE
{
    u8 pad00[0x12];
    u16 divisor;            // +0x12
    u8 pad14[0x04];
    u32 total;              // +0x18
    u8 pad1C[0x144];
    void* res160;           // +0x160
};

struct TlsVtblObj
{
    void** vtbl;
};

struct WStrBuf
{
    union
    {
        wchar_t* ptr;
        wchar_t inlineBuf[8];
    };
    u64 len;                // +0x10
    u64 cap;                // +0x18
};

struct ListNode10
{
    u8 pad00[0x10];
    ListNode10* next;       // +0x10
};

struct CapsObj
{
    u8 pad00[0x15];
    u8 flags15;             // +0x15
    u8 pad16[0x0A];
    u32 val20;              // +0x20
    u8 pad24[0x08];
    u8 flag2C;              // +0x2C
};

struct ConfigHostVtbl
{
    u8 pad00[0x180];
    CapsObj* (__fastcall* GetCaps)(void* self);
};
struct ConfigHostObj
{
    ConfigHostVtbl* vtbl;
};

struct RefBlock
{
    void** vtbl;
    volatile long refCount; // +0x08
    u32 pad0C;
};

struct IRefHolder
{
    void* pad00;
    void (__fastcall* Free)(void* self, void* ptr);
};

struct MatCtx19
{
    void** vtbl;
    u8 pad08[0x10];
    void* curTarget;        // +0x18
};

struct MatObj58
{
    void** vtbl;
};

struct RsonErrorCtx
{
    void* a;                // +0x00
    void* b;                // +0x08
    void* c;                // +0x10
    s32 cur;                // +0x18
    s32 max;                // +0x1C
    s32 errCount;           // +0x20
};

struct RsonNode
{
    s32 line;               // +0x00
    u8 pad04[0x0A];
    s16 tag0E;              // +0x0E
};

struct RsonCtx2
{
    RsonNode* node;         // +0x00
    void* source;           // +0x08
    void* name;             // +0x10
    u8 pad18[0x08];
    s32 errCount;           // +0x20
};

struct RsonFmtCtx
{
    u8 pad00[0x40];
    u32 flags40;            // +0x40
};

struct TexRef22
{
    void** vtbl;
};

struct PoolItem
{
    u8 pad00[0x10];
    void* next;
};
} // namespace

extern "C"
{
extern u8 g_ActiveListBase_1635a7280[];
extern void* g_ActiveListCur_1635a72b0;

extern u64 g_SlotBitmap_167181320;
extern u8 g_SlotArray_16717fd00[];

extern void* g_TexHandleTable_167198980[];
extern void* g_TexHandleTable_167198988[];
extern void* g_TexHandleTable_167198990[];

extern u8 g_HeapVtbl_14171c180[];
extern void* (__fastcall* g_HeapAlloc_14171c180)(void* self, size_t size, size_t align);
extern void (__fastcall* g_HeapFree_14171c188)(void* self, void* ptr);

extern ShaderApiObj* g_pShaderAPI_14d3f7f10;
extern DeviceObj* g_pDevice_14d3f7f08;
extern ConfigHostObj* g_pConfigHost_14d40b378;
extern MemAllocObj* g_pMemAlloc_14d40b538;
extern MemAllocObj* __fastcall CreateGlobalMemAlloc_140462930();

extern CmdBuf* (__fastcall* g_ReserveTls_14c1df318)(void* fn, u32 size, u32 alignMask);
extern void (__fastcall* g_CommitTls_14c1df328)(u32 size);
extern void __fastcall PlayTls_14026aa50();
extern s32 g_StateA_1635a7a30;
extern s32 g_StateB_1635a7a34;
extern void __fastcall InitTlsState_1412951e1();

extern CmdBuf* __fastcall CmdReserve_1403de660(void* fn, u32 size, u32 alignMask);
extern void __fastcall Play_1403ab240();
extern volatile long g_CmdByteOff_1635a7310;
extern volatile long long g_CmdPending_1635a7318;

extern s32 g_PendingObjCount_1419875d0;
extern RenderObj168* g_PendingObjs_141986dd0[];

extern s32 g_TexFrameIdx_141cfab94;
extern s32 g_TexFrameHandles_141cfab8c[];

extern s32 g_DynBufBucket_141f02d78;
extern void* g_DynBufTable_141f02d80[];

extern s32 g_DrawBatchIdx_14d3fc74c;
extern u8 g_DrawBatchA_14d3fbf80[];
extern u8 g_DrawBatchB_14d3fc1a0[];

extern s32 g_BoundTexCount_14d40321c;

extern s32 g_WaitCur_1635a7288;
extern s32 g_WaitTarget_1635a728c;
extern volatile long g_WaitLock_1635a7290;
extern void __fastcall WaitJobCb_1403dee00();
extern bool __fastcall JT_HelpWithJobTypes_14045bac0(void* fn, s32 a, s32 b);
extern void __fastcall JT_HelpWithJobTypesOrSleep_14045a1d0(void* fn, s32 a, s32 b, s32 c, void* d, u8 e);

extern void* g_Vtbl_14135df48;

extern void* g_TlsObjs_14c1df0f0[];
extern TlsVtblObj* __fastcall AllocTlsObj_1405a0d00();

extern void __fastcall FreeMem_14117fcf0(void* ptr, size_t size);
extern void __fastcall InvalidParam_1411babf4();

extern void* __fastcall FindListOwner_14043cf10(void* key);
extern u8 g_ListCritSec_167ed8508[];
extern void (__fastcall* g_EnterCS_141296960)(void*);
extern void (__fastcall* g_LeaveCS_141296968)(void*);

extern void* __fastcall FindShader_1403e5990(const char* name);
extern void* __fastcall LoadShader_1403e58c0(const char* name, void* a, void* b, u32 flags, void* extra);
extern void* g_DefaultShader_14c1df3a8;

extern void __fastcall Play_1403ff210();

extern u32 g_RenderFlags_14d3fc740;
extern s32 g_RenderFlagState_14d3fc748;
extern u8 g_MatSysGlobal_141f03730[];

extern void* g_CurMatObj_141989b50;

extern bool __fastcall RsonFmtSpecial_1404437f0(RsonFmtCtx* ctx, void* out, void* a, const char* fmt, ...);
extern u64* __fastcall COM_GetPrintMessageBuffer_1401b5a00();
extern int __fastcall VsnPrintf_1411abf48(u64 opts, char* buf, size_t cap, const char* fmt, va_list args);

extern const char* __fastcall RSON_ReportErrorLocation_140444af0(void* a, void* b, s32 line);
extern const char* __fastcall FormatRsonErr_140437c30(const char* fmt, ...);
extern void __fastcall Warning_1401eaf50(s32 chan, const char* fmt, ...);
extern u8 g_WarnEnabled_14d4039f4;
extern const char g_RsonErrA_1413682f0[];
extern const char g_RsonErrB_1413682d8[];
extern const char g_RsonErrC_141368050[];
extern const char g_RsonErrD_141368018[];
extern const char g_WarnFmt_141330178[];

extern s32 g_DevModeFlag_14d403230;
extern void __fastcall UpdateDevMode_1404140f0();
extern void* g_DevListeners_167171c60[];
extern void __fastcall FinalizeDevMode_1403b38c0();

extern const char g_DefaultTexName_14135db48[];
extern void* __fastcall GetTexByIdx_1403e5cd0(s32 idx);

extern void __fastcall ShutdownA_1404199c0(s32 a);
extern void __fastcall ShutdownB_1404180c0();
extern void __fastcall ShutdownC_1403f46d0();
extern u8* g_SysA_14c1d7d48;
extern u8* g_SysB_14c1d7e98;

extern void* __fastcall memset_14119ffd0(void* dst, s32 val, size_t len);
extern size_t (__fastcall* g_Win32VirtualQuery_1412965e0)(void* addr, void* info, size_t len);
}

// Removes item from the 2-element active list and clears g_ActiveListCur.
// @decomp va=0x1403df620 symbol=sub_1403df620 status=cleaned name=ActiveList_Remove subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_1403df620(void* item)
{
    void** arr = reinterpret_cast<void**>(g_ActiveListBase_1635a7280 + 0x20);
    for (u32 i = 0; i < 2; ++i)
    {
        if (arr[i] == item)
        {
            for (u32 j = i; j < 2; ++j)
                arr[j] = arr[j + 1];
            break;
        }
    }
    g_ActiveListCur_1635a72b0 = nullptr;
}

// Allocates aligned memory from the global heap with a 0x18-byte NodeLink header and inserts it into pool's list.
// @decomp va=0x1403f5870 symbol=sub_1403f5870 status=cleaned name=PoolOwner_AllocAligned subsys=rendering
extern "C" DECOMP_NOINLINE u8* __fastcall sub_1403f5870(PoolOwner* pool, size_t size, size_t align)
{
    if (align < 8)
        align = 8;
    size_t hdr = (align + 0x17) & ~(align - 1);
    u8* raw = static_cast<u8*>(g_HeapAlloc_14171c180(g_HeapVtbl_14171c180, size + hdr, align));
    size_t off = hdr - 0x18;
    NodeLink* node = reinterpret_cast<NodeLink*>(raw + off);
    node->offset = static_cast<u32>(off);
    node->flags = 0;
    NodeLink* head = pool->head;
    NodeLink* next = head->next;
    node->prev = head;
    node->next = next;
    head->next = node;
    next->prev = node;
    return raw + hdr;
}

static __forceinline void CreateSingleQuery(void** outSlot)
{
    u64 desc = 1;
    void* q = nullptr;
    g_pDevice_14d3f7f08->vtbl->CreateQuery(g_pDevice_14d3f7f08, &desc, &q);
    *outSlot = q;
}

// Flushes all pending render objects via vtable slot 0x168 and resets g_PendingObjCount.
// @decomp va=0x1403e6860 symbol=sub_1403e6860 status=cleaned name=FlushPendingRenderObjects subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_1403e6860()
{
    for (s32 i = 0; i < g_PendingObjCount_1419875d0; ++i)
    {
        RenderObj168* obj = g_PendingObjs_141986dd0[i];
        if (obj)
        {
            using Fn = void (__fastcall*)(RenderObj168*, s32);
            reinterpret_cast<Fn>(obj->vtbl[0x168 / 8])(obj, 1);
        }
    }
    g_PendingObjCount_1419875d0 = 0;
}

// Clears 8 shader texture slots via SetTextures220 and resets g_BoundTexCount.
// @decomp va=0x1403f1150 symbol=sub_1403f1150 status=cleaned name=ClearBoundTextures8 subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_1403f1150()
{
    void* ptrs[8] = {};
    g_pShaderAPI_14d3f7f10->vtbl->SetTextures220(g_pShaderAPI_14d3f7f10, 0, 8, ptrs, nullptr);
    g_BoundTexCount_14d40321c = 0;
}

// Dispatches shader API call 0x180 with count = obj->total / obj->divisor.
// @decomp va=0x1403ee1a0 symbol=sub_1403ee1a0 status=cleaned name=DispatchDividedCount subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_1403ee1a0(DrawObjEE* obj, void* arg)
{
    u32 val = obj->total / obj->divisor;
    g_pShaderAPI_14d3f7f10->vtbl->Dispatch180(g_pShaderAPI_14d3f7f10, obj->res160, 0, 0, arg, val, 0);
}

// Frees *slot through g_pMemAlloc (creating it lazily if needed) and nulls *slot.
// @decomp va=0x140402db0 symbol=sub_140402db0 status=cleaned name=MemAlloc_FreeAndNull subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_140402db0(void** slot)
{
    void* p = *slot;
    if (p)
    {
        MemAllocObj* alloc = g_pMemAlloc_14d40b538;
        if (!alloc)
        {
            alloc = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14d40b538 = alloc;
        }
        alloc->vtbl->Free(alloc, p);
    }
    *slot = nullptr;
}

// Unlinks node from the critical-section-protected singly linked list owned by key.
// @decomp va=0x14043d050 symbol=sub_14043d050 status=cleaned name=ListOwner_RemoveNode subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_14043d050(void* key, ListNode10* node)
{
    u8* owner = static_cast<u8*>(FindListOwner_14043cf10(key));
    ListNode10** link = reinterpret_cast<ListNode10**>(owner + 0x18);
    g_EnterCS_141296960(g_ListCritSec_167ed8508);
    while (*link != node)
        link = &(*link)->next;
    *link = (*link)->next;
    g_LeaveCS_141296968(g_ListCritSec_167ed8508);
}

// @decomp va=0x1404168a0 symbol=HardwareConfigDX11_vfunc40_1404168a0 status=cleaned name=HardwareConfigDX11::vfunc_40 subsys=rendering
extern "C" DECOMP_NOINLINE s32 __fastcall HardwareConfigDX11_vfunc40_1404168a0(RenderObj168* self, s32 mode)
{
    CapsObj* caps = g_pConfigHost_14d40b378->vtbl->GetCaps(g_pConfigHost_14d40b378);
    if (caps->flag2C)
    {
        using Fn = bool (__fastcall*)(RenderObj168*);
        if (reinterpret_cast<Fn>(self->vtbl[0x128 / 8])(self))
            return (static_cast<u32>(mode - 1) <= 1) ? 2 : 1;
    }
    return 0;
}

// Returns vtable(0x90) / vtable(0x28) for the default shader texture (or 0 if missing).
// @decomp va=0x1403ee350 symbol=sub_1403ee350 status=cleaned name=GetDefaultTexAspectRatio subsys=rendering
extern "C" DECOMP_NOINLINE s32 __fastcall sub_1403ee350()
{
    TexRef22* t = static_cast<TexRef22*>(FindShader_1403e5990(g_DefaultTexName_14135db48));
    if (!t)
        return 0;
    using Fn = s32 (__fastcall*)(TexRef22*);
    s32 num = reinterpret_cast<Fn>(t->vtbl[0x90 / 8])(t);
    s32 den = reinterpret_cast<Fn>(t->vtbl[0x28 / 8])(t);
    return num / den;
}

// Returns vtable(0x90) / vtable(0x28) for texture slot idx.
// @decomp va=0x1403ee230 symbol=sub_1403ee230 status=cleaned name=GetTexAspectRatioByIndex subsys=rendering
extern "C" DECOMP_NOINLINE s32 __fastcall sub_1403ee230(s32 idx)
{
    TexRef22* t = static_cast<TexRef22*>(GetTexByIdx_1403e5cd0(idx));
    using Fn = s32 (__fastcall*)(TexRef22*);
    s32 num = reinterpret_cast<Fn>(t->vtbl[0x90 / 8])(t);
    s32 den = reinterpret_cast<Fn>(t->vtbl[0x28 / 8])(t);
    return num / den;
}

