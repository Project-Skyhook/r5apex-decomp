#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>
#include <cstring>

namespace W8QueuedC
{

struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
extern "C" void Commit_1403DF1B0(u32 bytes);
extern "C" void Flush_1403DF090();
extern "C" void* AllocTemp_1403DE730(u32 size, u32 align);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    CommandBuffer* buffer = Reserve_1403DE660(playback, sizeof(Command), alignof(Command) - 1);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

template<typename T, size_t Offset>
static FORCEINLINE T& TlsLocal()
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 block = slots[0];
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(Offset));
    return *reinterpret_cast<T*>(offset + block);
}

struct IRefObj
{
    void** vtbl;
};

struct IMemAlloc
{
    void** vtbl;
};

extern "C" IMemAlloc* g_pMemAlloc_14d40b538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE void GlobalFree(void* ptr)
{
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
    typedef void (*FreeFn)(IMemAlloc*, void*);
    reinterpret_cast<FreeFn>(g_pMemAlloc_14d40b538->vtbl[0x28 / 8])(g_pMemAlloc_14d40b538, ptr);
}

static FORCEINLINE void* GlobalAlloc(size_t size)
{
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
    typedef void* (*AllocFn)(IMemAlloc*, size_t);
    return reinterpret_cast<AllocFn>(g_pMemAlloc_14d40b538->vtbl[0x08 / 8])(g_pMemAlloc_14d40b538, size);
}

// --- 0x1403f7f00 ---
struct PerfCtx
{
    u8 pad00[0x1A8];
    int width1A8;           // +0x1A8
    int height1AC;          // +0x1AC
    u8 pad1B0[0x1C890];
    int count1CA40;         // +0x1CA40
    int idx1CA44;           // +0x1CA44
};

struct PerfState
{
    u8 pad00[0x74];
    int w74;                // +0x74
    int h78;                // +0x78
    int c7C;                // +0x7C
};

extern "C" u32 g_PerfDepth_14c1df3bc;
extern "C" int g_PerfEnabled_14d3f1438;
extern "C" PerfCtx* g_pPerfCtx_14d3f7d10[4];
extern "C" PerfState* g_pPerfState_14d3f7d38;
extern "C" void Play_1403f8b40(CommandBuffer*);
extern "C" void Exec_1403f7a30();

// --- 0x1403c2060 & 0x1403f68f0 ---
extern "C" void ClearRTSlot_140411680(int slot, u16 val);
extern "C" void FreeTexHandle_140410f80(u16 handle, bool flag);
extern "C" int g_TexFreeCounter_14d403070;
extern "C" IRefObj* g_pD3D11Ctx_14d3f7f10;

struct MatSysTexSlots
{
    u8 pad00[0x980];
    u8 initialized980;      // +0x980
    u8 pad981;
    u16 h982;               // +0x982
    u16 h984;               // +0x984
    u16 h986;               // +0x986
    u16 h988;               // +0x988
    u16 h98A;               // +0x98A
    u16 h98C;               // +0x98C
    u16 h98E;               // +0x98E
    u16 h990;               // +0x990
    u16 h992;               // +0x992
};

struct ShadowState
{
    void* target;           // +0x00
    IRefObj* objs[7];       // +0x08..+0x38
    u16 handles[5];         // +0x40..+0x48
};
extern "C" ShadowState* g_pShadowState_14d3f7d38;
extern "C" void ShutdownShadowTarget_1403efa10(void*);

// --- 0x1403d5a10 & 0x1403d5bc0 ---
struct TexEntry
{
    u64 key;
    void* ptr;
};

struct TextureBase
{
    u8 pad00[0x14];
    u32 flags14;            // +0x14
    u32 flags18;            // +0x18
    u8 pad1C[0x08];
    int fmt24;              // +0x24
    u16 w28;                // +0x28
    u16 h2A;                // +0x2A
    u16 d2C;                // +0x2C
    u16 mip2E;              // +0x2E
    u32 f30;                // +0x30
    u32 f34;                // +0x34
    u16 handleCount38;      // +0x38
    u8 pad3A[0x0A];
    u16 w44;                // +0x44
    u8 pad46[0x02];
    u16* handles48;         // +0x48
    void* mem50;            // +0x50
    IRefObj* sub58;         // +0x58
    u8 pad60[0x10];
    TexEntry* entries70;    // +0x70
    u8 pad78[0x10];
    int entryCount88;       // +0x88
};

extern "C" int g_TextureFlushMode_14171a9b4;
extern "C" void Play_1403cb500(CommandBuffer*);
extern "C" void Exec_1403d6ec0(void*, bool);
extern "C" void TextureReset_1403d6ff0(TextureBase*, bool);

// --- 0x1403f0f40 ---
struct alignas(16) DrawVec16
{
    __m128 v;
};

struct DrawPtrBox
{
    void* ptr;
};

extern "C" void Play_1403f10e0(CommandBuffer*);
extern "C" void DispatchDraw_1403fb0d0(const DrawVec16*, const DrawPtrBox*, const DrawVec16*, float, const u16*, int);

} // namespace W8QueuedC
using namespace W8QueuedC;

static FORCEINLINE void ReleaseTexHandle(u16 handle)
{
    g_TexFreeCounter_14d403070++;
    FreeTexHandle_140410f80(handle, true);
}

// Clears RT slot 0x25, frees all 5 shadow texture handles, shuts down the target, and releases all 7 sub-objects.
// @decomp va=0x1403f68f0 symbol=ReleaseShadowState_1403f68f0 status=cleaned name=ReleaseShadowState subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseShadowState_1403f68f0()
{
    ShadowState* st = g_pShadowState_14d3f7d38;
    ClearRTSlot_140411680(0x25, 0);
    ReleaseTexHandle(st->handles[0]);
    ReleaseTexHandle(st->handles[1]);
    ReleaseTexHandle(st->handles[2]);
    ReleaseTexHandle(st->handles[3]);
    ReleaseTexHandle(st->handles[4]);
    ShutdownShadowTarget_1403efa10(st->target);

    typedef void (*RelFn)(IRefObj*);
    if (st->objs[0]) { reinterpret_cast<RelFn>(st->objs[0]->vtbl[0x10 / 8])(st->objs[0]); st->objs[0] = nullptr; }
    if (st->objs[1]) { reinterpret_cast<RelFn>(st->objs[1]->vtbl[0x10 / 8])(st->objs[1]); st->objs[1] = nullptr; }
    if (st->objs[2]) { reinterpret_cast<RelFn>(st->objs[2]->vtbl[0x10 / 8])(st->objs[2]); st->objs[2] = nullptr; }
    if (st->objs[3]) { reinterpret_cast<RelFn>(st->objs[3]->vtbl[0x10 / 8])(st->objs[3]); st->objs[3] = nullptr; }
    if (st->objs[4]) { reinterpret_cast<RelFn>(st->objs[4]->vtbl[0x10 / 8])(st->objs[4]); st->objs[4] = nullptr; }
    if (st->objs[5]) { reinterpret_cast<RelFn>(st->objs[5]->vtbl[0x10 / 8])(st->objs[5]); st->objs[5] = nullptr; }
    if (st->objs[6]) { reinterpret_cast<RelFn>(st->objs[6]->vtbl[0x10 / 8])(st->objs[6]); st->objs[6] = nullptr; }
}

