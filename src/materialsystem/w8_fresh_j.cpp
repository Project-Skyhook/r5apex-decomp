// Wave 8 — Fresh non-overlapping rendering batch J
// Side A exact-match reconstructions for r5apex.exe (MSVC 14.13.26128)

#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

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
extern char g_ExeDir_16e184820[];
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
    if (!g_ExeDir_16e184820[0])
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
        std::memcpy(g_ExeDir_16e184820, buf, len);
        g_ExeDir_16e184820[len] = '\0';
        NormalizeExeDir_140436280();
    }
    return g_ExeDir_16e184820;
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
        g_pShaderAPI_14d3f7f10->vtbl->CreateView40(g_pShaderAPI_14d3f7f10, buf, view, outView);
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
        g_pShaderAPI_14d3f7f10->vtbl->CreateView38(g_pShaderAPI_14d3f7f10, buf, view, outView);
    }
}
