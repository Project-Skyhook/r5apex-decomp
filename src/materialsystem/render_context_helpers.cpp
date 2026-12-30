// CMatRenderContext utility operations, dynamic buffers, SRV creation, and ring buffer helpers.

#include "tier0/platform.h"
#include <cstdarg>
#include <cstring>
#include <intrin.h>

// --- rend1_tiny_batch2 ---
namespace detail_rend1_tiny_batch2
{
namespace RenderCtxAndQueue
{

struct GlobalStateA
{
    u8 pad0[0xd3c48];
    s16 m_hHandle;
    u8 pad1[6];
    u8 m_bFlag;
};

struct CqNode
{
    void (__fastcall* m_pFn)(u32 a, u32 b);
    u32 m_nA;
    u32 m_nB;
};

extern "C"
{
extern GlobalStateA* g_pGlobalStateA_14171AE80;
}

} // namespace RenderCtxAndQueue

using namespace RenderCtxAndQueue;

// Updates global state byte +0xD3C50 and invalidates cached handle +0xD3C48 when the value changes.
// @decomp va=0x1403d32f0 symbol=SetGlobalFlagD3C50_1403D32F0 status=cleaned name=CMatRenderContext::SetGlobalFlagD3C50 subsys=rendering
extern "C" DECOMP_NOINLINE void SetGlobalFlagD3C50_1403D32F0(void* self, u8 val)
{
    (void)self;
    GlobalStateA* p = g_pGlobalStateA_14171AE80;
    if (p->m_bFlag != val)
    {
        p->m_bFlag = val;
        p->m_hHandle = -1;
    }
}

// Aligns pCmd to 8 bytes, invokes a queued two-u32 callback node, and returns the pointer past the node.
// @decomp va=0x140407db0 symbol=CQ_ExecU32U32_140407DB0 status=cleaned name=CQ_Exec_U32_U32 subsys=rendering
extern "C" DECOMP_NOINLINE void* CQ_ExecU32U32_140407DB0(u8* pCmd)
{
    u32 pad = (-(s32)(u64)pCmd) & 7;
    CqNode* pNode = (CqNode*)(pCmd + pad);
    pNode->m_pFn(pNode->m_nA, pNode->m_nB);
    return pNode + 1;
}
} // namespace detail_rend1_tiny_batch2

// --- fresh_a ---
namespace detail_fresh_a
{
// MaterialSystem / ShaderAPI utility functions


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
} // namespace detail_fresh_a

// --- fresh_f ---
namespace detail_fresh_f
{
// MaterialSystem / ShaderAPI functions


namespace
{
struct MappedSubres
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};
struct ShaderApiVtbl
{
    u8 pad00[0x70];
    s32 (__fastcall* LockBuf70)(void* self, void* buf, u32 subres, s32 mapType, u32 mapFlags, MappedSubres* out); // +0x70
    void (__fastcall* UnlockBuf78)(void* self, void* buf, u32 subres); // +0x78
};
struct ShaderApiObj
{
    ShaderApiVtbl* vtbl;
};

struct BufOwner
{
    u8 pad00[0xD0];
    void* resD0;
};

struct ObjF7E
{
    u8 pad00[0x4E];
    u16 w4E;                // +0x4E
    u16 h50;                // +0x50
    u8 pad52[0x0E];
    BufOwner* owner;        // +0x60
};

struct IbRange
{
    u32 offset;             // +0x00
    u32 count;              // +0x04
    u16 stride;             // +0x08
};

struct Slot3DD
{
    u8* entries;            // +0x00 (6-byte entries)
    u8* base;               // +0x08
};

struct CmdRing
{
    u8 pad00[0x08];
    u8* data;               // +0x08
    u32 pad10;
    u32 readOff;            // +0x14
    volatile long long state; // +0x18
};

struct MatListenerVec
{
    u8 pad00[0x998];
    void** data;            // +0x998
    u8 pad9A0[0x10];
    s32 count;              // +0x9B0
};

struct RelObj
{
    void** vtbl;
};

struct RelEntry
{
    RelObj* obj;
    u64 pad08;
};

struct RelGroup
{
    u8 pad00[0x09];
    u8 count;               // +0x09
    u8 flagA;               // +0x0A
    u8 flagB;               // +0x0B
    u8 flagC;               // +0x0C
    u8 pad0D[0x02];
    u8 flagF;               // +0x0F
    RelEntry* entries;      // +0x10
};

struct DListNode
{
    u8 pad00[0x30];
    DListNode* next;        // +0x30
    DListNode* prev;        // +0x38
};

struct UtlVecInt
{
    s32* data;              // +0x00
    s64 cap;                // +0x08
    u64 pad10;
    s32 count;              // +0x18
    u32 pad1C;
    s32* pElem;             // +0x20
};

struct MemAllocVtbl;
struct MemAllocObj
{
    MemAllocVtbl* vtbl;
};
struct MemAllocVtbl
{
    void* (__fastcall* Alloc)(MemAllocObj* self, size_t size);
};

struct BufAllocHdr
{
    void* vtbl;             // +0x00
    void* pA;               // +0x08
    void* pB;               // +0x10
    void* pC;               // +0x18
    void* pD;               // +0x20
    u16 nA;                 // +0x28
    u16 nB;                 // +0x2A
    u16 nC;                 // +0x2C
    u16 nD;                 // +0x2E
};

struct ScratchBufState
{
    u8* data;               // +0x00
    s64 cap;                // +0x08
    u64 pad10;
    s32 used;               // +0x18
};

struct StateSysObjF
{
    u8 pad00[0x20];
    u8* arr20;              // +0x20
    u8 pad28[0x18];
    s32 count40;            // +0x40
};
} // namespace

extern "C"
{
extern ShaderApiObj* g_pShaderAPI_14d3f7f10;

extern u32 g_VbFailA_1696a9fe8;
extern u32 g_VbFailB_1696a9ff0;
extern u32 g_IbFailA_1696a9fec;
extern u32 g_IbFailB_1696a9fe4;

extern u8* g_StateSys_14c1df458;
extern void* __fastcall AllocPoolMem_1403ef6e0(u32 size, u32 a, u32 b);

extern u32 g_IbIdx_1671fcff8;
extern s32 g_IbMap_1671fcfb8[];
extern u32 g_IbRemaining_14d3fc4d8[];
extern u32 g_IbMode_163f0f328;
extern u32 g_IbOffset_14d3fc5d8;
extern u32 g_IbLastCount_14d3fc5dc;
extern void* g_DynamicIB_14d3fc5f0;

extern void __fastcall ReleaseSlotRes_1403dce40(Slot3DD* self, void** slot);
extern void __fastcall SentinelCmd_1403de2f0(CmdRing* ring);

extern bool __fastcall IsValidNode_1403de1a0(void* ctx, DListNode* node, void* pool);
extern u8 g_ListPool_1635a70f0[];
extern DListNode* g_ListHead_1635a70c8;
extern DListNode* g_ListTail_1635a70d0;
extern s64 g_ListCount_1635a70e0;

extern u8 g_MeshTable_14d3fc4d0[];
extern void __fastcall DispatchDrawCall_14040d850(
    void* mesh, void* vb, s32 stride, s32 startVert, s32 baseVert, u8 flag30,
    void* ib, u32 startIdx, u32 numIdx, u32 a50, void* a58, s32 primType, void* a68);

extern void __fastcall UtlVecGrow_1401e9c50(UtlVecInt* vec, s32 delta);

extern void __fastcall FormatIntDisp_14043bc70(void* out, const char* fmt, void* arg, u64 val, ...);
extern const char g_IntFmtA_1413688f8[];
extern const char g_IntFmtB_1413688d8[];
extern const char g_IntFmtC_141368870[];
extern const char g_IntFmtD_141368858[];

extern u16 g_TexHandleBase_141322df8;
extern u16 g_TexPoolBase_141322f68;
extern u8** g_TexPool_167200588;
extern u32 g_FmtMap_14130aae0[];
extern u32 g_InitTexW_14d3f7f50;
extern u32 g_InitTexH_14d3f7f54;
extern const char g_TexNameA_14135da60[];
extern const char g_TexNameB_14135da40[];
extern u16* g_InitTexOut_14d3f7cf8;
extern void __fastcall CreateTexArray_140412ef0(
    u16* out, s32 count, s32 w, s32 h, s32 d, s32 mips, s32 fmt, s32 a, s32 b, s32 flags, void* data, s32 neg1, const char* name, s32 tag);

extern MemAllocObj* g_pMemAlloc_14d40b538;
extern MemAllocObj* __fastcall CreateGlobalMemAlloc_140462930();
extern void* g_BufHdrVtbl_1413671e8;

extern ScratchBufState g_ScratchBuf_163fea4c0;
extern void __fastcall ScratchGrow_1401c8320(ScratchBufState* buf, s64 delta);
extern u8 g_ScratchView_141f06d10[];
extern u16* __fastcall sub_140407e70(void* ib, u32 off, bool flag);
}

// Maps obj->owner->resD0 with WRITE_DISCARD, writes {val, frame+1, w4E, h50}, and unmaps.
// @decomp va=0x1403f7e00 symbol=sub_1403f7e00 status=cleaned name=WriteFrameConstantBuffer4 subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_1403f7e00(ObjF7E* obj, u32 frame, u32 val)
{
    void* res = obj->owner->resD0;
    {
        MappedSubres mapped;
        g_pShaderAPI_14d3f7f10->vtbl->LockBuf70(g_pShaderAPI_14d3f7f10, res, 0, 4, 0, &mapped);
        u32* out = static_cast<u32*>(mapped.pData);
        out[0] = val;
        out[1] = frame + 1;
        out[2] = obj->w4E;
        out[3] = obj->h50;
    }
    g_pShaderAPI_14d3f7f10->vtbl->UnlockBuf78(g_pShaderAPI_14d3f7f10, obj->owner->resD0, 0);
}

// Reserves count (rounded up to even) 16-bit indices from the dynamic index buffer.
// @decomp va=0x140408ea0 symbol=sub_140408ea0 status=cleaned name=DynamicIB_Lock subsys=rendering
extern "C" DECOMP_NOINLINE u16* __fastcall sub_140408ea0(u32 count, IbRange* out)
{
    s32 slot = g_IbMap_1671fcfb8[g_IbIdx_1671fcff8];
    u32 aligned = (count + 1) & ~1u;
    if (aligned > g_IbRemaining_14d3fc4d8[slot])
        return nullptr;
    u16* ptr = sub_140407e70(g_DynamicIB_14d3fc5f0, g_IbOffset_14d3fc5d8, g_IbMode_163f0f328 > 1);
    if (ptr)
    {
        out->offset = g_IbOffset_14d3fc5d8;
        out->stride = 2;
        out->count = count;
        g_IbLastCount_14d3fc5dc = count;
    }
    return ptr;
}

// Unlocks the dynamic index buffer and advances offset/remaining by (count + 1) & ~1.
// @decomp va=0x140408f60 symbol=sub_140408f60 status=cleaned name=DynamicIB_Unlock subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_140408f60(u32 count)
{
    u32 aligned = (count + 1) & ~1u;
    g_pShaderAPI_14d3f7f10->vtbl->UnlockBuf78(g_pShaderAPI_14d3f7f10, g_DynamicIB_14d3fc5f0, 0);
    g_IbOffset_14d3fc5d8 += aligned;
    g_IbLastCount_14d3fc5dc = 0;
    s32 slot = g_IbMap_1671fcfb8[g_IbIdx_1671fcff8];
    g_IbRemaining_14d3fc4d8[slot] -= aligned;
}

// Appends *val to a CUtlVector<int>, growing by 1 if full, and returns the new index.
// @decomp va=0x140433b70 symbol=sub_140433b70 status=cleaned name=CUtlVectorInt_AddToTail subsys=rendering
extern "C" DECOMP_NOINLINE s32 __fastcall sub_140433b70(UtlVecInt* vec, const s32* val)
{
    if (static_cast<s64>(vec->count) >= vec->cap)
        UtlVecGrow_1401e9c50(vec, 1);
    s32 idx = vec->count++;
    vec->pElem = vec->data;
    vec->data[idx] = *val;
    return vec->count - 1;
}
} // namespace detail_fresh_f

// --- fresh_i ---
namespace detail_fresh_i
{
// Rendering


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
extern u8 g_TimerPeriodSet_1696CC5B9;
extern u32 (__fastcall* g_TimeBeginPeriod_141296DE0)(u32 ms);
extern void (__fastcall* g_Sleep_1412968F8)(u32 ms);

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
        if (!g_TimerPeriodSet_1696CC5B9)
        {
            g_TimerPeriodSet_1696CC5B9 = 1;
            g_TimeBeginPeriod_141296DE0(1);
        }
        g_Sleep_1412968F8(0);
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
} // namespace detail_fresh_i

// --- fresh_j ---
namespace detail_fresh_j
{
// Rendering


namespace
{
struct MemAllocVtblJ;
struct MemAllocObjJ
{
    MemAllocVtblJ* vtbl;
};
struct MemAllocVtblJ
{
    void* pad00;
    void* (__fastcall* Alloc)(MemAllocObjJ* self, size_t size);
    void* pad10;
    void* pad18;
    void* pad20;
    void (__fastcall* Free)(MemAllocObjJ* self, void* ptr);
};

struct MappedSubresJ
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};

struct ShaderApiVtblJ
{
    u8 pad00[0x18];
    s32 (__fastcall* CreateBuf18)(void* self, const void* desc, const void* init, void** out); // +0x18
    u8 pad20[0x18];
    void (__fastcall* CreateView38)(void* self, void* res, const void* desc, void* out); // +0x38
    void (__fastcall* CreateView40)(void* self, void* res, const void* desc, void* out); // +0x40
    u8 pad48[0x28];
    s32 (__fastcall* Map70)(void* self, void* res, u32 sub, s32 type, u32 flags, MappedSubresJ* out); // +0x70
    void (__fastcall* Unmap78)(void* self, void* res, u32 sub); // +0x78
    u8 pad80[0x148];
    void (__fastcall* CopyRegion1C8)(void* self, void* dst, u32 a, u32 b, u32 c, void* src, u32 d, void* box); // +0x1C8
};
struct ShaderApiObjJ
{
    ShaderApiVtblJ* vtbl;
};

struct ComObjJ
{
    void** vtbl;
};

struct CmdBufJ
{
    u8 pad00[0x08];
    u8* data;               // +0x08
    u32 writeOff;           // +0x10
};

struct SlotPoolJ
{
    u8* descs;              // +0x00 (6-byte entries)
    void** tables[2];       // +0x08
    u16 count;              // +0x18
};

struct DListNodeJ
{
    u8 pad00[0x30];
    DListNodeJ* next;       // +0x30
    DListNodeJ* prev;       // +0x38
};

struct RefBlockJ
{
    void** vtbl;
    volatile long refCount; // +0x08
};

struct RefNodeJ
{
    void* ptr;              // +0x00
    u8 sub[0x10];           // +0x08
    RefNodeJ* next;         // +0x18
};

struct ShaderEntryJ
{
    u8 pad00[0x10];
    void* data10;           // +0x10
};

struct ShaderDescJ
{
    u8* ptr0;               // +0x00
    u8* base8;              // +0x08
};

struct QueueChunkJ
{
    QueueChunkJ* next;      // +0x00
    u32 pad08;
    u32 cap;                // +0x0C
};

struct QueueRunnerJ
{
    ComObjJ* alloc;         // +0x00
    u32 pad08;
    u32 readOff;            // +0x0C
    QueueChunkJ* cur;       // +0x10
    u8 pad18[0x28];
    u8 lock[0x28];          // +0x40
};

struct BufDescJ
{
    u32 byteWidth;          // +0x00
    u32 usage;              // +0x04
    u32 bindFlags;          // +0x08
    u32 cpuAccess;          // +0x0C
    u32 miscFlags;          // +0x10
    u32 structStride;       // +0x14
};

struct InitDataJ
{
    void* sysMem;           // +0x00
    u32 pitch;              // +0x08
    u32 slicePitch;         // +0x0C
};

struct CopySrcJ
{
    u8 pad00[0x08];
    u32 stride;             // +0x08
    u32 pad0C;
    u32 offset;             // +0x10
    u32 count;              // +0x14
};

struct CopyDstJ
{
    u8 pad00[0x160];
    u8* base;               // +0x160
    u32 mask;               // +0x168
    u32 pad16C;
    u32 tail;               // +0x170
    u8 pad174[0x44];
    u32 lastOff;            // +0x1B8
    u32 lastCount;          // +0x1BC
    u32 result;             // +0x1C0
};
} // namespace

extern "C"
{
extern ShaderApiObjJ* g_pShaderAPI_14d3f7f10;
extern ShaderApiObjJ* g_pViewDevice_14D3F7F08;
extern MemAllocObjJ* g_pMemAlloc_14d40b538;
extern MemAllocObjJ* __fastcall CreateGlobalMemAlloc_140462930();
extern void (__fastcall* g_EnterCS_141296960)(void*);
extern void (__fastcall* g_LeaveCS_141296968)(void*);
extern void* __fastcall memset_14119ffd0(void* dst, s32 val, size_t len);

// 0x1403efd20 / 0x1403efdd0
extern void* __fastcall CreateBufRaw_1403efd20(u32 size);

// 0x1403dcec0 / 0x1403dce40 / 0x1403dd950
extern void __fastcall ReleaseSlotPtr_1403dce40(void* pool, void** slot);

// 0x1404115e0
extern s16 g_TexBaseH_141322f68;
extern u8** g_TexPool_167200588;

// 0x1404370f0
// pure

// 0x140402e20
extern void __fastcall FreeStrSlot_140402db0(char** slot);

// 0x1403ddc70
extern u8 g_ListLock_1635a7100[];
extern DListNodeJ* __fastcall AllocListNode_1403ddf30();
extern void __fastcall UnlinkListNode_1403ddeb0(void* ctx, DListNodeJ* node);
extern DListNodeJ* g_ListHead_1635a70c8;
extern DListNodeJ* g_ListTail_1635a70d0;
extern s64 g_ListCount_1635a70e0;

// 0x1403dfb40
extern void __fastcall UpdateParam_1403dc470(void* a, void* b, void* c, void* d, void* e);

// 0x1403dfac0
extern void __fastcall LockShCtx_14047fff0(void* buf, s32 a, s32 b, u8 c);
extern void __fastcall UnlockShCtx_1404800a0(void* buf);
extern void* g_ShNames_14130b080[];

// 0x1404447e0
extern void __fastcall FreeNodeBody_140444890(void* body, void* alloc);

// 0x1403e70c0
extern u8 g_VecGlobal_141986b60[];
extern void __fastcall ClearVec_1403e6ee0(void* vec);

// 0x1403d5380
extern const char g_ExtVmt_141332320[];
extern s32 __fastcall Stricmp_140466d30(const char* a, const char* b);
extern char* __fastcall Strncpy_1411bd6d0(char* dst, const char* src, size_t n);
extern void __fastcall CopyWithExt_14047d030(const char* src, char* dst, size_t n);
extern void __fastcall Strlwr_1411c1878(char* s);

// 0x1403cd5c0
extern void* __fastcall LockRing_140408d00(u32 count);
extern void __fastcall CopyRing_1403ccdd0(void* dst, const void* src, u32 bytes);
extern void __fastcall UnlockRing_140408e20(u32 count);

// 0x1403f4d10
extern void* g_DynBuf_1671ca9f0;
extern CmdBufJ* __fastcall CmdReserve_1403de660(void* fn, u32 sz, u32 align);
extern void __fastcall CmdCommit_1403df1b0(u32 sz);
extern void __fastcall PlayBuf_1403f58c0();

// 0x140401cd0
extern ComObjJ* g_DxgiOutputs_163f0ea60[];

// 0x1403d0f20
extern void __fastcall ResetCtx_1404108d0(void* ctx, void* a, s32 b);
extern u8 g_CtxObj_141ab7b60[];
extern void __fastcall SetCtx_140409a10(void* obj, void* a, s32 b);
extern s32 g_CtxCur_141ab6b54;
extern u32 g_CtxMax_141cfab60;
extern u16 g_CbHead_141cfac98;
extern u8* g_CbPool_141cfac80;

// 0x140401b50
extern s32 __fastcall EncodeUtf8_14115f830(char* dst, u16 ch, void* mb, void* ctx);

// 0x140401bf0
extern s32 __fastcall DecodeUtf8_1411593a8(u16* out, const char* src, size_t len, void* mb, void* ctx);

// 0x140436340
extern char g_ExeDir_16A184820[];
extern u32 (__fastcall* g_GetModuleFileNameA_1412968f0)(void* mod, char* buf, u32 size);
extern void __fastcall NormalizeExeDir_140436280();
}

// Releases a shader parameter slot: frees string memory if high flag bit is set, otherwise decrements COM ref.
// @decomp va=0x1403dce40 symbol=sub_1403dce40 status=cleaned name=ReleaseShaderParamSlot subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_1403dce40(u8* desc, void** slot)
{
    void* p = *slot;
    if (!p)
        return;
    if (static_cast<s8>(desc[5]) < 0)
    {
        MemAllocObjJ* alloc = g_pMemAlloc_14d40b538;
        if (!alloc)
        {
            alloc = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14d40b538 = alloc;
        }
        alloc->vtbl->Free(alloc, p);
    }
    else if (p != reinterpret_cast<void*>(-1))
    {
        ComObjJ* obj = static_cast<ComObjJ*>(p);
        using Fn = void (__fastcall*)(ComObjJ*, s32);
        reinterpret_cast<Fn>(obj->vtbl[0x78 / 8])(obj, -1);
    }
    *slot = nullptr;
}

// Locks the ring buffer, copies src->stride * src->count bytes from dst->base + src->offset, and updates tail.
// @decomp va=0x1403cd5c0 symbol=sub_1403cd5c0 status=cleaned name=RingBuffer_CopyFromSrc subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_1403cd5c0(CopyDstJ* dst, const CopySrcJ* src)
{
    u32 bytes = src->stride * src->count;
    u32 off = src->offset;
    dst->lastOff = off;
    u32 nextTail = (off + bytes) & (dst->mask - 1);
    dst->lastCount = src->count;
    void* mapped = LockRing_140408d00(src->count);
    if (mapped)
    {
        CopyRing_1403ccdd0(mapped, dst->base + off, bytes);
        UnlockRing_140408e20(src->count);
        dst->result = src->offset;
    }
    else
    {
        dst->result = 0xFFFFFFFFu;
    }
    dst->tail = nextTail;
}

// Lazily caches and normalizes the executable directory via GetModuleFileNameA.
// @decomp va=0x140436340 symbol=sub_140436340 status=cleaned name=GetExecutableDir subsys=rendering
extern "C" DECOMP_NOINLINE char* __fastcall sub_140436340()
{
    if (!g_ExeDir_16A184820[0])
    {
        char buf[0x400];
        g_GetModuleFileNameA_1412968f0(nullptr, buf, 0x400);
        char* p = buf;
        char* end = buf;
        for (; *p; ++p)
        {
            if (*p == '\\' || *p == '/')
                end = p + 1;
        }
        size_t len = static_cast<size_t>(end - buf);
        std::memcpy(g_ExeDir_16A184820, buf, len);
        g_ExeDir_16A184820[len] = '\0';
        NormalizeExeDir_140436280();
    }
    return g_ExeDir_16A184820;
}

// Creates a raw R32_TYPELESS/FLOAT SRV (view dim 1) if the buffer has bind flag 0x20.
// @decomp va=0x140407f00 symbol=sub_140407f00 status=cleaned name=CreateBufferSRV_R32 subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_140407f00(ComObjJ* buf, void* outView)
{
    u32 desc[6] = {};
    using FnDesc = void (__fastcall*)(ComObjJ*, void*);
    reinterpret_cast<FnDesc>(buf->vtbl[0x50 / 8])(buf, desc);
    if (desc[4] & 0x20)
    {
        u32 view[5] = {};
        view[0] = 0x27;
        view[1] = 1;
        view[2] = 0;
        view[3] = desc[0] >> 2;
        view[4] = 1;
        g_pViewDevice_14D3F7F08->vtbl->CreateView40(g_pViewDevice_14D3F7F08, buf, view, outView);
    }
}

// Creates a raw R32_TYPELESS/FLOAT UAV (view dim 0x0B) if the buffer has bind flag 0x20.
// @decomp va=0x140407f90 symbol=sub_140407f90 status=cleaned name=CreateBufferUAV_R32 subsys=rendering
extern "C" DECOMP_NOINLINE void __fastcall sub_140407f90(ComObjJ* buf, void* outView)
{
    u32 desc[6] = {};
    using FnDesc = void (__fastcall*)(ComObjJ*, void*);
    reinterpret_cast<FnDesc>(buf->vtbl[0x50 / 8])(buf, desc);
    if (desc[4] & 0x20)
    {
        u32 view[6] = {};
        view[0] = 0x27;
        view[1] = 0x0B;
        view[2] = 0;
        view[3] = desc[0] >> 2;
        view[4] = 1;
        g_pViewDevice_14D3F7F08->vtbl->CreateView38(g_pViewDevice_14D3F7F08, buf, view, outView);
    }
}
} // namespace detail_fresh_j

// --- renderctx_mid_a ---
namespace detail_renderctx_mid_a
{
// CMatRenderContext and CTexture mid-size functions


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
} // namespace detail_renderctx_mid_a

