// Queued render context shadow state release and shared texture handle operations.

#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <emmintrin.h>

// --- queued_a ---
namespace detail_queued_a
{
namespace W8QueuedA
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

struct MemFn
{
    void* fn;
    int adj;
};

struct Block24
{
    u64 q00;
    u64 q08;
    double d10;
};

struct Block12
{
    double d00;
    u32 i08;
};

struct Block16
{
    u32 v[4];
};

struct QueuedCtx
{
    void** vtbl;            // +0x00
    u8 pad08[0xF0];
    u8 flagsF8;             // +0xF8
    u8 padF9[0x07];
    void* immediate;        // +0x100
    u8 pad108[0x64];
    u32 vertOffset16C;      // +0x16C
    u8 pad170[0x14];
    u32 idxOffset184;       // +0x184
    u8 pad188[0x08];
    u8 vbDesc190[0x08];     // +0x190
    u32 vbStride198;        // +0x198
    u32 vbPad19C;           // +0x19C
    double vbExtra1A0;      // +0x1A0
    int vbCount1A4;         // +0x1A4
    double ibPtr1A8;        // +0x1A8
    int ibCount1AC;         // +0x1AC
    int ibBase1B0;          // +0x1B0
    int vbBase1B4;          // +0x1B4
};

struct QueuedCtxVB
{
    u8 pad00[0x16C];
    u32 vertOffset16C;      // +0x16C
    u8 pad170[0x14];
    u32 idxOffset184;       // +0x184
    u8 pad188[0x08];
    u8 vbDesc190[0x10];     // +0x190..0x19F
    double vbExtra1A0;      // +0x1A0
    u8 pad1A8[0x0C];
    int vbBase1B4;          // +0x1B4
};

struct ArenaHeader
{
    u8* cur;                // +0x00
    u8* end;                // +0x08
    u8 pad10[0x40];
    u64 align;              // +0x50
    u8 pad58[0x10];
};
static_assert(sizeof(ArenaHeader) == 0x68, "ArenaHeader size");

extern "C" bool ArenaGrow_140479980(ArenaHeader*, u8*);
extern "C" int g_ArenaIdx_14c1db0d4;
extern "C" ArenaHeader g_Arenas_1635a6fd0[];
extern "C" int g_OomWarnCount_1696a9fa8;

extern "C" u8* g_pTempStart_14c1df380;
extern "C" u64 g_nTempSize_14c1df388;
extern "C" u64 g_nLastPerfTime_1427d7ce8;
extern "C" double g_flPerfThreshold_1427d7ce0;

extern "C" __declspec(dllimport) int QueryPerfCounter_141296888(s64*);
extern "C" __declspec(dllimport) int QueryPerfFreq_1412968a8(s64*);

extern "C" void Play_1403cb500(CommandBuffer*);
extern "C" void Play_1403cb770(CommandBuffer*);
extern "C" void Play_1403cfeb0(CommandBuffer*);
extern "C" void Play_1403cfee0(CommandBuffer*);
extern "C" void Play_1403cff10(CommandBuffer*);
extern "C" void Play_1403cff70(CommandBuffer*);
extern "C" void Play_1403cffe0(CommandBuffer*);
extern "C" void Play_1403d00a0(CommandBuffer*);
extern "C" void Play_1403d01b0(CommandBuffer*);
extern "C" void Play_1403d02b0(CommandBuffer*);
extern "C" void Play_1403d0410(CommandBuffer*);

extern "C" void Exec_1403cd5c0();
extern "C" void Exec_1403cd670();
extern "C" void Exec_1403cdcc0();
extern "C" void Exec_1403cdd00();
extern "C" void Exec_1403cdd40();
extern "C" void Exec_1403cdda0();
extern "C" void Exec_1403cde30();
extern "C" void Exec_1403d055c();
extern "C" void Exec_1403d0610();
extern "C" void Exec_1403d0628();
extern "C" void Exec_140408020();

extern "C" void Play_1403D04B0(CommandBuffer*);
extern "C" void Exec_140404720();

} // namespace W8QueuedA
using namespace W8QueuedA;

// Queues a synchronous draw/command callback (Exec_140408020) and flushes the command buffer to read back a u8 result.
// @decomp va=0x1403cef30 symbol=CMatQueuedRenderContext_vfunc_77 status=cleaned name=CMatQueuedRenderContext::vfunc_77 subsys=rendering
extern "C" DECOMP_NOINLINE u8 CMatQueuedRenderContext_vfunc_77(void* self, int a, int b, int c, void* d, void* e, u32 f, void* g)
{
    (void)self;
    u8 result;
    struct Cmd
    {
        void (*fn)();       // +0x00
        u8* out;            // +0x08
        union { u64 raw10; struct { int a; int b; }; }; // +0x10
        union { u64 raw18; int c; };                    // +0x18
        void* d;            // +0x20
        void* e;            // +0x28
        union { u64 raw30; u32 f; };                    // +0x30
        void* g;            // +0x38
    };
    Cmd* cmd = Reserve<Cmd>(Play_1403d02b0);
    std::memset(&cmd->raw10, 0, sizeof(cmd->raw10));
    std::memset(&cmd->raw18, 0, sizeof(cmd->raw18));
    std::memset(&cmd->raw30, 0, sizeof(cmd->raw30));
    cmd->fn = Exec_140408020;
    cmd->out = &result;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    cmd->d = d;
    cmd->e = e;
    cmd->f = f;
    cmd->g = g;
    Commit_1403DF1B0(sizeof(Cmd));
    Flush_1403DF090();
    return result;
}
// @decomp va=0x1403cfc30 symbol=CMatQueuedRenderContext_vfunc_27 status=cleaned name=CMatQueuedRenderContext::vfunc_27 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_27(void*, int x, int y, int w, int h, void* pixels, u32 format, bool invert)
{
    struct Command
    {
        void (*execute)();
        int x, y, w, h;
        void* pixels;
        u32 format;
        bool invert;
    };
    Command* cmd = Reserve<Command>(Play_1403D04B0);
    std::memset(&cmd->x, 0, 8);
    std::memset(&cmd->w, 0, 8);
    std::memset(&cmd->format, 0, 8);
    cmd->execute = Exec_140404720;
    cmd->x = x;
    cmd->y = y;
    cmd->w = w;
    cmd->h = h;
    cmd->pixels = pixels;
    cmd->format = format;
    cmd->invert = invert;
    Commit_1403DF1B0(sizeof(Command));
    Flush_1403DF090();
}

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(s64*);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(s64*);
extern "C" volatile s64 g_LastCounter_1427D7CE8;
extern "C" double g_CounterInterval_1427D7CE0;

// @decomp va=0x1403cf430 symbol=CMatQueuedRenderContext_vfunc_141 status=cleaned name=CMatQueuedRenderContext::vfunc_141 subsys=rendering
extern "C" DECOMP_NOINLINE u8 CMatQueuedRenderContext_vfunc_141(QueuedCtx* self, void* a, void* b, u16 index, u8 flags)
{
    s64 now, freq;
    QueryPerformanceCounter(&now);
    s64 current = now;
    s64 prev = g_LastCounter_1427D7CE8;
    QueryPerformanceFrequency(&freq);
    double elapsed = static_cast<double>(static_cast<u64>(current) - static_cast<u64>(prev)) / static_cast<double>(freq);
    if (!(g_CounterInterval_1427D7CE0 > elapsed))
        _InterlockedCompareExchange64(&g_LastCounter_1427D7CE8, current, prev);

    struct Command
    {
        void (*execute)();
        void* target;
        void* a;
        void* b;
        u16 index;
        u8 flags;
    };
    void* target = self->immediate;
    Command* cmd = Reserve<Command>(Play_1403d0410);
    std::memset(&cmd->index, 0, 8);
    cmd->execute = Exec_1403d055c;
    cmd->target = target;
    cmd->a = a;
    cmd->b = b;
    cmd->index = index;
    cmd->flags = flags;
    Commit_1403DF1B0(sizeof(Command));
    return true;
}

} // namespace detail_queued_a

// --- queued_b ---
namespace detail_queued_b
{
namespace W8QueuedB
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

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    CommandBuffer* buffer = Reserve_1403DE660(playback, sizeof(Command), alignof(Command) - 1);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

struct IRefObj
{
    void** vtbl;
};

struct MemFn
{
    void* fn;
    int adj;
};

struct TextureObj
{
    u8 pad0[0x14];
    struct
    {
        u32 pad14 : 11;
        u32 bit11 : 1;
        u32 rest : 20;
    } flags14;              // +0x14
    struct
    {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } flags18;              // +0x18
    u8 pad1C[0x14];
    u16 w30;                // +0x30
    u16 h32;                // +0x32
    u16 d34;                // +0x34
    u16 pad36;
    u16 handle38;           // +0x38
    u8 pad3A[0x0E];
    void* res48;            // +0x48
};

struct DynSlot
{
    void* ptr;
    void* extra;
    u8 flag;
    u8 pad;
    u16 tag;
};

struct StreamSys
{
    u8 pad0[0x6C];
    int disabled6C;         // +0x6C
};

extern "C" const int g_MRTShutdownIDs_14135df70[5];
extern "C" const int g_MRTShutdownIDsEnd_14135df84;
extern "C" const int g_MRTRefIDs_14135df90[6];
extern "C" const int g_MRTRefIDsEnd_14135dfa8;
extern "C" IRefObj* g_MRTTable_141986b60[];

extern "C" void Play_1403e7060(CommandBuffer*);
extern "C" void Exec_140411680(void*, int, u16);

extern "C" u32 g_ShaderMode_1671fc5a8;
extern "C" IRefObj* g_pTexA_141986d58;
extern "C" IRefObj* g_pTexB_141986d30;
extern "C" void Play_1403e7090(CommandBuffer*);
extern "C" void Exec_1404115e0(u16, u16);

extern "C" const char g_szExt0_14135a028[];
extern "C" const char g_szExt1_14135a02c[];
extern "C" const char g_szExt2_14135a030[];
extern "C" const char g_szExt3_14135a1c8[];
extern "C" const char g_szExt4_14135a1cc[];
extern "C" const char g_szExt5_14135a1d0[];
extern "C" const char* StrStr_140436e40(const char*, const char*);
extern "C" void Play_1403cbab0(CommandBuffer*);
extern "C" void Exec_140417b30();

extern "C" void Play_1403cb9b0(CommandBuffer*);
extern "C" void Exec_1403cc494();
extern "C" int g_StateFlag_14d3fc74c;
extern "C" void ResetState_14040d7f0();
extern "C" u8 g_StateBuf_141cfab9c[256];
extern "C" u16 g_StateCount_141cfac9c;
extern "C" void* Clear_14119ffd0(void*, int, size_t);

extern "C" StreamSys* g_pStreamSys_14187e398;
extern "C" void Play_14026aa50(CommandBuffer*);
extern "C" void Play_1403cbb20(CommandBuffer*);
extern "C" void Exec_1401b3280();
extern "C" void Exec_1403e9940();
extern "C" CommandBuffer* (*g_pReserveSys_14c1df318)(Playback, u32, u32);
extern "C" void (*g_pCommitSys_14c1df328)(u32);

extern "C" int g_TextureFlushMode_14171a9b4;
extern "C" void Play_1403cb500(CommandBuffer*);
extern "C" void Exec_1403d6ec0(void*, bool);
extern "C" bool TextureAlloc_1403d6a70(void*, int, int);

extern "C" void Play_140223eb0(CommandBuffer*);
extern "C" DynSlot g_DynSlots_14d3f13f0[16];
extern "C" void CallA_1403ec130(void*, int, int, int);
extern "C" void CallB_1403f0ac0(void*, int, void*, void*, u64, u32, u16);

extern "C" void Play_1403ab240(CommandBuffer*);
extern "C" volatile int g_CommitHead_1635a7310;
extern "C" volatile s64 g_CommitTail_1635a7318;
extern "C" u8 g_CbCountB_14d3f143d;
extern "C" void (*g_CbListB_1671fc800[16])(bool);
extern "C" u8 g_CbCountA_14d3f143e;
extern "C" void (*g_CbListA_1671fc7e0[16])();

template<typename T, size_t Offset>
static FORCEINLINE T& TlsLocal()
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(Offset));
    const u64 block = slots[0];
    return *reinterpret_cast<T*>(offset + block);
}

static FORCEINLINE void CommitInline(u32 bytes)
{
    u32 head = static_cast<u32>(g_CommitHead_1635a7310);
    u32 tail = static_cast<u32>(g_CommitTail_1635a7318);
    u32 newHead = head + bytes;
    s64 delta = static_cast<s64>(newHead) - static_cast<s64>(tail);
    g_CommitHead_1635a7310 = static_cast<int>(newHead);
    _InterlockedExchangeAdd64(&g_CommitTail_1635a7318, delta);
}

} // namespace W8QueuedB
using namespace W8QueuedB;

// Swaps shared texture handles A and B either via queued command buffer or directly depending on TLS flag.
// @decomp va=0x1403e4fe0 symbol=SwapSharedTexHandles_1403e4fe0 status=cleaned name=SwapSharedTexHandles subsys=rendering
extern "C" DECOMP_NOINLINE void SwapSharedTexHandles_1403e4fe0()
{
    if (g_ShaderMode_1671fc5a8 <= 1)
        return;

    typedef u16 (*GetHndFn)(IRefObj*, int);
    if (TlsLocal<int, 0x14>() == 0)
    {
        u16 hA = reinterpret_cast<GetHndFn>(g_pTexA_141986d58->vtbl[0x158 / 8])(g_pTexA_141986d58, 0);
        u16 hB = reinterpret_cast<GetHndFn>(g_pTexB_141986d30->vtbl[0x158 / 8])(g_pTexB_141986d30, 0);
        struct Cmd
        {
            void* fn;
            union
            {
                u64 raw;
                struct
                {
                    u16 b;
                    u16 a;
                };
            };
        };
        Cmd* c = Reserve<Cmd>(Play_1403e7090);
        std::memset(&c->raw, 0, sizeof(c->raw));
        c->fn = reinterpret_cast<void*>(&Exec_1404115e0);
        c->b = hB;
        c->a = hA;
        Commit_1403DF1B0(sizeof(Cmd));
    }
    else
    {
        u16 hA = reinterpret_cast<GetHndFn>(g_pTexA_141986d58->vtbl[0x158 / 8])(g_pTexA_141986d58, 0);
        u16 hB = reinterpret_cast<GetHndFn>(g_pTexB_141986d30->vtbl[0x158 / 8])(g_pTexB_141986d30, 0);
        Exec_1404115e0(hB, hA);
    }
}

// Matches name against 6 known extension strings, queues Exec_140417b30, and flushes synchronously.
// @decomp va=0x1403c2d60 symbol=CMaterialSystem_vfunc_85 status=cleaned name=CMaterialSystem::vfunc_85 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_85(void* self, const char* name, int arg)
{
    (void)self;
    int result;
    const char* exts[6];
    exts[0] = g_szExt0_14135a028;
    exts[1] = g_szExt1_14135a02c;
    exts[2] = g_szExt2_14135a030;
    exts[3] = g_szExt3_14135a1c8;
    exts[4] = g_szExt4_14135a1cc;
    exts[5] = g_szExt5_14135a1d0;

    int found = 6;
    for (u64 i = 0; i < 6; ++i)
    {
        if (StrStr_140436e40(name, exts[i]))
        {
            found = static_cast<int>(i);
            break;
        }
    }

    struct Cmd
    {
        void (*fn)();
        int* out;
        const char* name;
        union
        {
            u64 raw18;
            struct
            {
                int found;
                int arg;
            };
        };
    };
    Cmd* c = Reserve<Cmd>(Play_1403cbab0);
    std::memset(&c->raw18, 0, sizeof(c->raw18));
    c->fn = Exec_140417b30;
    c->out = &result;
    c->name = name;
    c->found = found;
    c->arg = arg;
    Commit_1403DF1B0(sizeof(Cmd));
    Flush_1403DF090();
}
} // namespace detail_queued_b

// --- queued_c ---
namespace detail_queued_c
{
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
} // namespace detail_queued_c

