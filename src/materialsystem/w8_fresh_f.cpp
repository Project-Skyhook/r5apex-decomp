// Wave 8 — Fresh non-overlapping MaterialSystem / ShaderAPI functions (batch F)
// Side A exact-match reconstructions for r5apex.exe (MSVC 14.13.26128)

#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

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

