// CMatQueuedRenderContext command recording, MRT lifecycle, and queued texture creation.

#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

extern "C" void Exec_1403D6EC0();

// --- queued_big ---
namespace detail_queued_big
{
namespace QueuedRenderMRT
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

struct Cmd10
{
    void* fn;
    union
    {
        u64 raw;
        struct
        {
            int id;
            u16 handle;
            u16 pad;
        };
    };
};

struct IRefObj
{
    void** vtbl;
};

struct IMemAlloc
{
    void** vtbl;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE void GlobalFree(void* ptr)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    typedef void (*FreeFn)(IMemAlloc*, void*);
    reinterpret_cast<FreeFn>(g_pMemAlloc->vtbl[0x28 / 8])(g_pMemAlloc, ptr);
}

extern "C" void InitHelper_140414DF0(int);
extern "C" void Play_1403E7060(CommandBuffer*);
extern "C" void Exec_140411680(void*, int, u16);
extern "C" IRefObj* g_MRTTable_141986c00[57];
extern "C" void PostShutdown_1403E4EE0();

static FORCEINLINE void PushMRTHandle(int id, u16 handle)
{
    Cmd10* c = Reserve<Cmd10>(Play_1403E7060);
    std::memset(&c->raw, 0, sizeof(c->raw));
    c->fn = reinterpret_cast<void*>(&Exec_140411680);
    c->id = id;
    c->handle = handle;
    Commit_1403DF1B0(sizeof(Cmd10));
}

struct Entry16
{
    u64 key;
    void* ptr;
};

struct TexObj
{
    u8 pad0[0x14];
    struct
    {
        u32 pad14_0 : 11;
        u32 bit11 : 1;
        u32 pad14_12 : 20;
    } flags14;          // 0x14
    struct
    {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 pad18_2 : 30;
    } flags18;          // 0x18
    u8 pad1C[0x1C];
    u16 handle38;       // 0x38
    u8 pad3A[0x0E];
    void* mem48;        // 0x48
    void* mem50;        // 0x50
    IRefObj* sub58;     // 0x58
    u8 pad60[0x10];
    Entry16* entries;   // 0x70
    u8 pad78[0x10];
    int entryCount;     // 0x88
};

extern "C" int g_ThreadMode_14171a9b4;
extern "C" void Play_1403CB500(CommandBuffer*);
static FORCEINLINE void Exec_1403D6EC0(void* a, TexObj* b, u8 c)
{
    reinterpret_cast<void (*)(void*, TexObj*, u8)>(&::Exec_1403D6EC0)(a, b, c);
}

extern "C" IRefObj* CreateRT_1403E6240(const char* name, int w, int h, int flags, int fmt, int a6, int a7, int a8);
extern "C" IRefObj* g_pMRT1;
extern "C" IRefObj* g_pMRT2;
extern "C" IRefObj* g_pMRT2Resolved;
extern "C" IRefObj* g_pMRT3;
extern "C" IRefObj* g_pMRT4;
extern "C" u32 g_MSAASamples;
extern "C" IRefObj* g_pMatSysAlias;
extern "C" const char g_szMRT1[];
extern "C" const char g_szMRT2[];
extern "C" const char g_szMRT2Resolved[];
extern "C" const char g_szMRT2MSAAResolved[];
extern "C" const char g_szMRT3[];
extern "C" const char g_szMRT4[];

} // namespace QueuedRenderMRT
using namespace QueuedRenderMRT;

// Clears MRT bindings in the render command queue, releases all 57 cached MRT references, and runs post-shutdown cleanup.
// @decomp va=0x1403e48c0 symbol=W7Q_ShutdownMRTs status=cleaned name=ShutdownMRTs subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_ShutdownMRTs()
{
    InitHelper_140414DF0(0);
    PushMRTHandle(0x23, 0);
    PushMRTHandle(0x08, 0);
    PushMRTHandle(0x09, 0);
    PushMRTHandle(0x0A, 0);
    PushMRTHandle(0x0B, 0);
    PushMRTHandle(0x0C, 0);
    PushMRTHandle(0x0D, 0);
    PushMRTHandle(0x0E, 0);
    PushMRTHandle(0x0F, 0);
    PushMRTHandle(0x27, 0);
    PushMRTHandle(0x28, 0);
    for (size_t i = 0; i < 57; ++i)
    {
        IRefObj* p = g_MRTTable_141986c00[i];
        if (p)
        {
            typedef void (*RelFn)(IRefObj*, int);
            reinterpret_cast<RelFn>(p->vtbl[0x78 / 8])(p, -1);
            g_MRTTable_141986c00[i] = nullptr;
        }
    }
    PostShutdown_1403E4EE0();
}

// Creates MRT1..MRT4 render targets (with MSAA resolve target when samples > 1) and binds their handles in the command queue.
// @decomp va=0x1403e4b80 symbol=RenderTargets_CreateMRTs status=cleaned name=CreateMRTs subsys=rendering
extern "C" DECOMP_NOINLINE void RenderTargets_CreateMRTs(bool hiQual)
{
    int flags = hiQual ? 0x0F : 0x03;

    g_pMRT1 = CreateRT_1403E6240("_rt_MRT1", 0, 0, flags, 0x1E, 2, 0x10000C, 0x18);
    typedef void (*AddRefFn)(IRefObj*, int);
    typedef u16 (*GetHndFn)(IRefObj*, int);
    reinterpret_cast<AddRefFn>(g_pMRT1->vtbl[0x70 / 8])(g_pMRT1, -1);
    u16 h1 = reinterpret_cast<GetHndFn>(g_pMRT1->vtbl[0x158 / 8])(g_pMRT1, 0);
    PushMRTHandle(0x10, h1);

    g_pMRT2 = CreateRT_1403E6240("_rt_MRT2", 0, 0, flags, 0x16, 2, 0x10000C, 0x18);
    reinterpret_cast<AddRefFn>(g_pMRT2->vtbl[0x70 / 8])(g_pMRT2, -1);
    typedef void (*AliasA)(IRefObj*, const char*);
    typedef void (*AliasB)(IRefObj*, const char*, const char*);
    if (g_MSAASamples > 1)
    {
        typedef int (*GetFmtFn)(IRefObj*);
        int fmt = reinterpret_cast<GetFmtFn>(g_pMRT2->vtbl[0xB8 / 8])(g_pMRT2);
        g_pMRT2Resolved = CreateRT_1403E6240("_rt_MRT2_MSAA_Resolved", 0, 0, flags, fmt, 2, 0x10000C, 8);
        reinterpret_cast<AliasA>(g_pMatSysAlias->vtbl[0x418 / 8])(g_pMatSysAlias, "_rt_MRT2_Resolved");
        reinterpret_cast<AliasB>(g_pMatSysAlias->vtbl[0x410 / 8])(g_pMatSysAlias, "_rt_MRT2_Resolved", "_rt_MRT2_MSAA_Resolved");
    }
    else
    {
        g_pMRT2Resolved = g_pMRT2;
        reinterpret_cast<AliasA>(g_pMatSysAlias->vtbl[0x418 / 8])(g_pMatSysAlias, "_rt_MRT2_Resolved");
        reinterpret_cast<AliasB>(g_pMatSysAlias->vtbl[0x410 / 8])(g_pMatSysAlias, "_rt_MRT2_Resolved", "_rt_MRT2");
    }
    reinterpret_cast<AddRefFn>(g_pMRT2Resolved->vtbl[0x70 / 8])(g_pMRT2Resolved, -1);
    u16 h2 = reinterpret_cast<GetHndFn>(g_pMRT2Resolved->vtbl[0x158 / 8])(g_pMRT2Resolved, 0);
    PushMRTHandle(0x11, h2);

    g_pMRT3 = CreateRT_1403E6240("_rt_MRT3", 0, 0, flags, 0x44, 2, 0x110000C, 0);
    reinterpret_cast<AddRefFn>(g_pMRT3->vtbl[0x70 / 8])(g_pMRT3, -1);
    u16 h3 = reinterpret_cast<GetHndFn>(g_pMRT3->vtbl[0x158 / 8])(g_pMRT3, 0);
    PushMRTHandle(0x12, h3);

    g_pMRT4 = CreateRT_1403E6240("_rt_MRT4", 0, 0, flags, 0x48, 2, 0x10000C, 0x18);
    reinterpret_cast<AddRefFn>(g_pMRT4->vtbl[0x70 / 8])(g_pMRT4, -1);
    u16 h4 = reinterpret_cast<GetHndFn>(g_pMRT4->vtbl[0x158 / 8])(g_pMRT4, 0);
    PushMRTHandle(0x13, h4);
}
} // namespace detail_queued_big

// --- queued_render ---
namespace detail_queued_render
{
namespace QueuedRenderCmds
{

struct Context
{
    u8 pad0[0x18];
    void* activeMesh;       // 0x18
    u8 pad1[0xD8];
    u8 stateFlags;          // 0xF8
    u8 pad2[0x07];
    void* immediate;        // 0x100
    u8 pad3[0x70];
    u8 dynMesh[0x0C];       // 0x178
    u32 dynOffset;          // 0x184
    u8 pad4[0x20];
    double lockedPtr;       // 0x1A8
    int lockedCount;        // 0x1B0
};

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
extern "C" void* CopyStr_14027AAF0(void*);
extern "C" void BaseSetViewport_1403D2BE0(Context*, int, int, int, int);
extern "C" void AllocDynamicIndex_1403CD7F0(void*, int);

extern "C" u32 g_nMatrixStackIdx_1671fcffc;
extern "C" int g_MatrixModes_1671fcfd8[16];

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    CommandBuffer* buffer = Reserve_1403DE660(playback, sizeof(Command), alignof(Command) - 1);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

extern "C" void Play_1403CB500(CommandBuffer*);
extern "C" void Play_1403B5220(CommandBuffer*);
extern "C" void Play_140223ED0(CommandBuffer*);
extern "C" void Play_14026AAC0(CommandBuffer*);
extern "C" void Play_1403D0500(CommandBuffer*);
extern "C" void Play_1403D0450(CommandBuffer*);
extern "C" void Play_1403D0310(CommandBuffer*);
extern "C" void Play_1403CB7E0(CommandBuffer*);
extern "C" void Play_1403CFE70(CommandBuffer*);
extern "C" void Play_1403CFEE0(CommandBuffer*);

extern "C" void Exec_1404052E0(void*, bool);
extern "C" void Exec_140405470(void*, void*, void*);
extern "C" void Exec_1403D0568(void*, int);
extern "C" void Exec_1403D05A4(void*, int, void*);
extern "C" void Exec_1403D05BC(void*, int, void*);
extern "C" void Exec_140405070(void*, void*, void*, int, int);
extern "C" void Exec_1403D0580(void*, void*, void*, int);
extern "C" void Exec_1403D0574(void*, void*, void*);
extern "C" void Exec_1404082B0(void*, int, void*, int, void*);
extern "C" void Exec_1403D05B0(void*, int, int, int, int);
extern "C" void Exec_1403D0628(void*, bool);
extern "C" void Exec_1403D061C(void*, const void*);
extern "C" void Exec_1403CD670(void*, double, int);

}
using namespace QueuedRenderCmds;

// Queues Exec_1404052E0(obj, flag) and immediately flushes the command queue.
// @decomp va=0x1403cfd50 symbol=CMatQueuedRenderContext_QueueBoolFlush status=cleaned name=CMatQueuedRenderContext::QueueBoolFlush subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_QueueBoolFlush(Context* ctx, void* obj, bool flag)
{
    (void)ctx;
    struct Cmd { void (*fn)(void*, bool); void* obj; union { u64 raw; bool arg; }; };
    Cmd* c = Reserve<Cmd>(Play_1403CB500);
    std::memset(&c->raw, 0, sizeof(c->raw));
    c->fn = Exec_1404052E0;
    c->obj = obj;
    c->arg = flag;
    Commit_1403DF1B0(sizeof(Cmd));
    Flush_1403DF090();
}

// Queues a matrix mode change on the immediate context and pushes mode onto the tracked stack.
// @decomp va=0x1403cd720 symbol=CMatQueuedRenderContext_MatrixMode status=cleaned name=CMatQueuedRenderContext::MatrixMode subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_MatrixMode(Context* ctx, int mode)
{
    void* imm = ctx->immediate;
    struct Cmd { void (*fn)(void*, int); void* obj; union { u64 raw; int arg; }; };
    Cmd* c = Reserve<Cmd>(Play_140223ED0);
    std::memset(&c->raw, 0, sizeof(c->raw));
    c->fn = Exec_1403D0568;
    c->obj = imm;
    c->arg = mode;
    Commit_1403DF1B0(sizeof(Cmd));
    g_MatrixModes_1671fcfd8[++g_nMatrixStackIdx_1671fcffc] = mode;
}

// Sets activeMesh, invokes mesh setup vfuncs (+0x298, +0x2F0), and queues the draw/bind command.
// @decomp va=0x1403cce50 symbol=CMatQueuedRenderContext_BindMeshAndQueue status=cleaned name=CMatQueuedRenderContext::BindMeshAndQueue subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_BindMeshAndQueue(Context* ctx, void* mesh, void* b)
{
    ctx->activeMesh = mesh;
    reinterpret_cast<void(*)(void*)>((*static_cast<void***>(mesh))[0x298 / 8])(mesh);
    reinterpret_cast<void(*)(void*, void*)>((*static_cast<void***>(ctx->activeMesh))[0x2F0 / 8])(ctx->activeMesh, b);
    void* imm = ctx->immediate;
    struct Cmd { void (*fn)(void*, void*, void*); void* obj; void* a; void* b; };
    Cmd* c = Reserve<Cmd>(Play_1403B5220);
    c->fn = Exec_1403D0574;
    c->obj = imm;
    c->a = mesh;
    c->b = b;
    Commit_1403DF1B0(sizeof(Cmd));
}

// Queues Exec_1404082B0 writing its boolean result to stack, flushes synchronously, and returns the result.
// @decomp va=0x1403cf030 symbol=CMatQueuedRenderContext_QueueQuerySync status=cleaned name=CMatQueuedRenderContext::QueueQuerySync subsys=rendering
extern "C" DECOMP_NOINLINE bool CMatQueuedRenderContext_QueueQuerySync(Context* ctx, int a, void* b, int c0, void* d)
{
    (void)ctx;
    bool result;
    struct Cmd { void (*fn)(void*, int, void*, int, void*); bool* out; union { u64 raw0; int a; }; void* b; union { u64 raw1; int c0; }; void* d; };
    Cmd* c = Reserve<Cmd>(Play_1403D0310);
    std::memset(&c->raw0, 0, sizeof(c->raw0));
    std::memset(&c->raw1, 0, sizeof(c->raw1));
    c->fn = Exec_1404082B0;
    c->out = &result;
    c->d = d;
    c->a = a;
    c->b = b;
    c->c0 = c0;
    Commit_1403DF1B0(sizeof(Cmd));
    Flush_1403DF090();
    return result;
}

// Updates base viewport state locally and queues the viewport command for the immediate context.
// @decomp va=0x1403ccf60 symbol=CMatQueuedRenderContext_Viewport status=cleaned name=CMatQueuedRenderContext::Viewport subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_Viewport(Context* ctx, int x, int y, int w, int h)
{
    BaseSetViewport_1403D2BE0(ctx, x, y, w, h);
    void* imm = ctx->immediate;
    struct Cmd { void (*fn)(void*, int, int, int, int); void* obj; int x, y, w, h; };
    Cmd* c = Reserve<Cmd>(Play_1403CB7E0);
    c->fn = Exec_1403D05B0;
    c->obj = imm;
    c->x = x;
    c->y = y;
    c->w = w;
    c->h = h;
    Commit_1403DF1B0(sizeof(Cmd));
}

// Copies an 80-byte (5x __m128) payload into the command queue for the immediate context.
// @decomp va=0x1403cd0b0 symbol=CMatQueuedRenderContext_QueuePayload80 status=cleaned name=CMatQueuedRenderContext::QueuePayload80 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_QueuePayload80(Context* ctx, const __m128* payload)
{
    struct Payload { __m128 r[5]; };
    Payload copy = *reinterpret_cast<const Payload*>(payload);
    void* imm = ctx->immediate;
    struct Cmd { void (*fn)(void*, const void*); void* obj; Payload data; };
    Cmd* c = Reserve<Cmd>(Play_1403CFE70);
    c->fn = Exec_1403D061C;
    c->obj = imm;
    c->data = copy;
    Commit_1403DF1B0(sizeof(Cmd));
}

namespace QueuedRenderCmdsExt
{
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* Copy_14119E100(void*, const void*, size_t);
extern "C" void* AllocTemp_1403DE730(u32 size, u32 align);
extern "C" void InitOnce_1403FA780();
extern "C" void ResetState_14040D7F0();
extern "C" void CallA_1403EC130(void*, int, int, int);
extern "C" void CallB_1403F0AC0(void*, int, void*, void*, u64, u32, u16);
extern "C" void Release_1403DCEC0(void*, int);
extern "C" void* CreateGlobalMemAlloc_140462930();
extern "C" void TextureAlloc_1403D6A70(void*, int, int);

extern "C" int g_nCommitHead_1635a7310;
extern "C" volatile s64 g_nCommitTail_1635a7318;
extern "C" int g_nTextureFlushMode_14171a9b4;
extern "C" u8 g_bInitOnce_14d3f7d83;
extern "C" int g_nMatResetState_14d3fc74c;
extern "C" u8 g_MatResetBuf_141cfab9c[0x100];
extern "C" u16 g_MatResetWord_141cfac9c;
extern "C" u8 g_nCbCountA_14d3f143e;
extern "C" void (*g_CbListA_1671fc7e0[16])();
extern "C" u8 g_nCbCountB_14d3f143d;
extern "C" void (*g_CbListB_1671fc800[16])(bool);
extern "C" void* g_pMemAlloc_14d40b538;
extern "C" u8* g_pTempStart_14c1df380;
extern "C" u64 g_nTempSize_14c1df388;

struct DynSlot
{
    void* ptr;
    void* extra;
    u8 flag;
    u8 pad;
    u16 tag;
};
extern "C" DynSlot g_DynSlots_14d3f13f0[16];

struct TextureObj
{
    u8 pad0[0x14];
    u32 flags14;            // 0x14
    u32 f18_bit0 : 1;       // 0x18
    u32 f18_dirty : 1;
    u32 f18_rest : 30;
    u8 pad1[0x14];
    u16 width;              // 0x30
    u16 height;             // 0x32
    u16 depth;              // 0x34
    u16 pad2;               // 0x36
    u16 mipTag;             // 0x38
    u8 pad3[0x0E];
    void* data;             // 0x48
};

struct ObjWith190
{
    u8 pad0[0x190];
    float f0;       // 0x190
    float f1;       // 0x194
    u8 pad1[0x08];
    int a;          // 0x1A0
    int b;          // 0x1A4
    int c;          // 0x1A8
    int d;          // 0x1AC
};

struct MemBlock
{
    void* a;
    void* b;
    void* c;
    u16 tag;
    u16 pad;
    u32 d;
};

struct MatDesc3C { u8 bytes[0x3C]; };
struct Vec3 { float x, y, z; };
struct Mtx24 { __m128 lo; double hi; };

extern "C" void Play_1403AB240(CommandBuffer*);
extern "C" void Play_1403CBA80(CommandBuffer*);
extern "C" void Play_1403FFB20(CommandBuffer*);
extern "C" void Play_1403FFAF0(CommandBuffer*);
extern "C" void Play_1403F58F0(CommandBuffer*);
extern "C" void Play_1403D04B0(CommandBuffer*);
extern "C" void Play_1403CBA50(CommandBuffer*);
extern "C" void Play_1403CB9B0(CommandBuffer*);
extern "C" void Play_1403D02B0(CommandBuffer*);
extern "C" void Play_1403CFF10(CommandBuffer*);
extern "C" void Play_14026AA50(CommandBuffer*);
extern "C" void Play_140223EB0(CommandBuffer*);
extern "C" void Play_1403D0480(CommandBuffer*);
extern "C" void Play_1403CFE80(CommandBuffer*);

extern "C" void Exec_1404142F0(bool, float, float);
extern "C" void Exec_1403FF3E0(int, int, int, int);
static FORCEINLINE void Exec_1403D6EC0(void* a, bool b)
{
    reinterpret_cast<void (*)(void*, bool)>(&::Exec_1403D6EC0)(a, b);
}
extern "C" void Exec_1403FF2B0(int, int, float, float);
extern "C" void Exec_1403FAAB0(int, int);
extern "C" void Exec_140404720(int, int, int, int, void*, int, bool);
extern "C" void Exec_140407830(void*, const MatDesc3C*);
extern "C" void Exec_1403CC494(void*);
extern "C" void Exec_140408020(bool*, int, int, int, void*, void*, int, void*);
extern "C" void Exec_1403CDCC0(void*, const Mtx24*, const Vec3*);
extern "C" void Exec_1403CF6F0(void*, int, void*);
extern "C" void Exec_1403CF750(void*, int, void*);
extern "C" void Exec_1404036C0();
extern "C" void Exec_140403600(bool);
extern "C" void Exec_1403F0E90(int);
}
using namespace QueuedRenderCmdsExt;

static FORCEINLINE void CommitLocked(u32 size)
{
    u32 head = static_cast<u32>(g_nCommitHead_1635a7310) + size;
    u32 tail = static_cast<u32>(g_nCommitTail_1635a7318);
    g_nCommitHead_1635a7310 = static_cast<int>(head);
    _InterlockedExchangeAdd64(&g_nCommitTail_1635a7318, static_cast<s64>(head) - static_cast<s64>(tail));
}

// Queues Exec_1404142F0(flag, a, b) on the render command queue.
// @decomp va=0x1403cae10 symbol=QueuedRender_PushBoolFloatFloat status=cleaned name=QueuedRender_PushBoolFloatFloat subsys=rendering
extern "C" DECOMP_NOINLINE void QueuedRender_PushBoolFloatFloat(void* unused, bool flag, float a, float b)
{
    (void)unused;
    struct Cmd { void (*fn)(bool, float, float); union { u64 raw; struct { bool flag; u8 pad[3]; float a; }; }; union { u64 raw2; float b; }; };
    Cmd* c = Reserve<Cmd>(Play_1403CBA80);
    std::memset(&c->raw, 0, sizeof(c->raw));
    std::memset(&c->raw2, 0, sizeof(c->raw2));
    c->fn = Exec_1404142F0;
    c->a = a;
    c->b = b;
    c->flag = flag;
    Commit_1403DF1B0(sizeof(Cmd));
}

// Queues four ints from obj+0x1A0..+0x1AC to Exec_1403FF3E0.
// @decomp va=0x1403ffa70 symbol=QueuedRender_Push4Ints status=cleaned name=QueuedRender_Push4Ints subsys=rendering
extern "C" DECOMP_NOINLINE void QueuedRender_Push4Ints(const ObjWith190* obj)
{
    int d = obj->d, c0 = obj->c, b = obj->b, a = obj->a;
    struct Cmd { void (*fn)(int, int, int, int); int a, b, c, d; };
    Cmd* cmd = Reserve<Cmd>(Play_1403FFB20);
    cmd->fn = Exec_1403FF3E0;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c0;
    cmd->d = d;
    Commit_1403DF1B0(sizeof(Cmd));
}

// Queues two ints and two floats from obj+0x190/+0x1A8 to Exec_1403FF2B0.
// @decomp va=0x1403ff350 symbol=QueuedRender_Push2Ints2Floats status=cleaned name=QueuedRender_Push2Ints2Floats subsys=rendering
extern "C" DECOMP_NOINLINE void QueuedRender_Push2Ints2Floats(const ObjWith190* obj)
{
    int d = obj->d, c0 = obj->c;
    float f0 = obj->f0, f1 = obj->f1;
    struct Cmd { void (*fn)(int, int, float, float); int c0, d; float f0, f1; };
    Cmd* cmd = Reserve<Cmd>(Play_1403FFAF0);
    cmd->fn = Exec_1403FF2B0;
    cmd->f0 = f0;
    cmd->f1 = f1;
    cmd->c0 = c0;
    cmd->d = d;
    Commit_1403DF1B0(sizeof(Cmd));
}

// Copies count 0x70-byte items into temp ring memory (if outside ring) and queues Exec_1403CF6F0.
// @decomp va=0x1403cf7b0 symbol=CMatQueuedRenderContext_QueueArray112A status=cleaned name=CMatQueuedRenderContext::QueueArray112A subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_QueueArray112A(Context* ctx, u32 count, const void* src)
{
    struct MF { void (*fn)(void*, int, void*); int adj; };
    MF mf = { Exec_1403CF6F0, 0 };
    void* copy;
    if (src && static_cast<u64>(static_cast<const u8*>(src) - g_pTempStart_14c1df380) >= g_nTempSize_14c1df388)
    {
        if (count)
        {
            copy = AllocTemp_1403DE730(count * 0x70, 8);
            Copy_14119E100(copy, src, static_cast<size_t>(count) * 0x70);
        }
        else
            copy = nullptr;
    }
    else
        copy = const_cast<void*>(src);

    struct Cmd { MF mf; Context* ctx; union { u64 raw; u32 count; }; void* data; };
    Cmd* cmd = Reserve<Cmd>(Play_1403D0480);
    std::memset(&cmd->raw, 0, sizeof(cmd->raw));
    cmd->mf = mf;
    cmd->ctx = ctx;
    cmd->count = count;
    cmd->data = copy;
    Commit_1403DF1B0(sizeof(Cmd));
}

// Copies count 0x70-byte items into temp ring memory (if outside ring) and queues Exec_1403CF750.
// @decomp va=0x1403cf870 symbol=CMatQueuedRenderContext_QueueArray112B status=cleaned name=CMatQueuedRenderContext::QueueArray112B subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_QueueArray112B(Context* ctx, u32 count, const void* src)
{
    struct MF { void (*fn)(void*, int, void*); int adj; };
    MF mf = { Exec_1403CF750, 0 };
    void* copy;
    if (src && static_cast<u64>(static_cast<const u8*>(src) - g_pTempStart_14c1df380) >= g_nTempSize_14c1df388)
    {
        if (count)
        {
            copy = AllocTemp_1403DE730(count * 0x70, 8);
            Copy_14119E100(copy, src, static_cast<size_t>(count) * 0x70);
        }
        else
            copy = nullptr;
    }
    else
        copy = const_cast<void*>(src);

    struct Cmd { MF mf; Context* ctx; union { u64 raw; u32 count; }; void* data; };
    Cmd* cmd = Reserve<Cmd>(Play_1403D0480);
    std::memset(&cmd->raw, 0, sizeof(cmd->raw));
    cmd->mf = mf;
    cmd->ctx = ctx;
    cmd->count = count;
    cmd->data = copy;
    Commit_1403DF1B0(sizeof(Cmd));
}

// Releases a MemBlock (queueing deferred release and flushing if c != null), optionally frees b, and zeroes fields.
// @decomp va=0x1403dcf80 symbol=MemBlock_ReleaseAndReset status=cleaned name=MemBlock::ReleaseAndReset subsys=rendering
extern "C" DECOMP_NOINLINE void MemBlock_ReleaseAndReset(MemBlock* self, bool freeMem)
{
    if (self->c)
    {
        struct Cmd { void (*fn)(void*, int); void* obj; union { u64 raw; int arg; }; };
        Cmd* cmd = Reserve<Cmd>(Play_140223ED0);
        std::memset(&cmd->raw, 0, sizeof(cmd->raw));
        cmd->fn = Release_1403DCEC0;
        cmd->obj = self;
        cmd->arg = 1;
        Commit_1403DF1B0(sizeof(Cmd));
    }
    Release_1403DCEC0(self, 0);
    if (self->c)
        Flush_1403DF090();
    if (freeMem)
    {
        void* ptr = self->b;
        void* alloc = g_pMemAlloc_14d40b538;
        if (!alloc)
        {
            alloc = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14d40b538 = alloc;
        }
        reinterpret_cast<void(*)(void*, void*)>((*reinterpret_cast<void***>(alloc))[0x28 / 8])(alloc, ptr);
    }
    self->a = nullptr;
    self->b = nullptr;
    self->c = nullptr;
    self->tag = 0;
    self->d = 0;
}
} // namespace detail_queued_render

// --- queued_render2 ---
namespace detail_queued_render2
{
namespace QueuedRenderExtra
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
extern "C" void* CreateGlobalMemAlloc_140462930();
extern "C" void TextureAlloc_1403D6A70(void*, int, int);
extern "C" void CallA_1403EC130(void*, int, int, int);
extern "C" void CallB_1403F0AC0(void*, int, void*, void*, u64, u32, u16);
extern "C" const char* StrStr_140436E40(const char*, const char*);

extern "C" void Play_1403CB500(CommandBuffer*);
extern "C" void Play_1403CFE80(CommandBuffer*);
extern "C" void Play_1403CFEB0(CommandBuffer*);
extern "C" void Play_1403D0350(CommandBuffer*);
extern "C" void Play_1403D00A0(CommandBuffer*);
extern "C" void Play_1403D01B0(CommandBuffer*);
extern "C" void Play_1403CB770(CommandBuffer*);
extern "C" void Play_1403CBAB0(CommandBuffer*);
extern "C" void Play_1403E7090(CommandBuffer*);
extern "C" void Play_1403D0410(CommandBuffer*);
extern "C" void Play_1403CFF70(CommandBuffer*);
extern "C" void Play_1403CFFE0(CommandBuffer*);
extern "C" void Play_1403F58F0(CommandBuffer*);
extern "C" void Play_1403F8B40(CommandBuffer*);
extern "C" void Play_1403CBB20(CommandBuffer*);
extern "C" void Play_140223ED0(CommandBuffer*);
extern "C" void Play_140223EB0(CommandBuffer*);
extern "C" void Play_14026AA50(CommandBuffer*);
extern "C" void Play_1403AB240(CommandBuffer*);

static FORCEINLINE void Exec_1403D6EC0(void* a, bool b)
{
    reinterpret_cast<void (*)(void*, bool)>(&::Exec_1403D6EC0)(a, b);
}
extern "C" void Exec_1403CD5C0(void*, const void*, int);
extern "C" void Exec_1403D05F8();
extern "C" void Exec_1403CDDA0();
extern "C" void Exec_1403CDE30();
extern "C" void Exec_1403D0610(void*, void*, int, void*, void*);
extern "C" void Exec_140417B30(void*, void*, int, int);
extern "C" void Exec_1404115E0(u16, u16);
extern "C" void Exec_1403D055C(void*, void*, void*, u16, bool);
extern "C" void Exec_1403CDD00();
extern "C" void Exec_1403CDD40();
extern "C" void Exec_1403F7A30(void*, int, int, int, int, int, int, bool);
extern "C" void Exec_1403E9940();
extern "C" void Exec_1404117C0(void*, int);

extern "C" void* g_pMemAlloc_14d40b538;
extern "C" u8* g_pTempStart_14c1df380;
extern "C" u64 g_nTempSize_14c1df388;
extern "C" int g_nTextureFlushMode_14171a9b4;
extern "C" volatile int g_nCommitHead_1635a7310;
extern "C" volatile s64 g_nCommitTail_1635a7318;
extern "C" u8 g_bFrameDirty_14c1db0dd;
extern "C" u32 g_nShaderMode_1671fc5a8;
extern "C" void* g_pTexA_141986d58;
extern "C" void* g_pTexB_141986d30;
extern "C" void* g_pStreamSys_14187e398;
extern "C" u64 g_nLastPerfTime_1427d7ce8;
extern "C" double g_flPerfThreshold_1427d7ce0;
extern "C" void* g_pPerfCtx_14d3f7d10[4];
extern "C" void* g_pPerfState_14d3f7d38;
extern "C" u32 g_nPerfDepth_14c1df3bc;
extern "C" int g_nPerfEnabled_14d3f1438;
extern "C" void* g_pFenceDev_14d3f7f10;
extern "C" void* g_pFenceObj_1671caa40;
extern "C" u8 g_nCbCountA_14d3f143e;
extern "C" void (*g_CbListA_1671fc7e0[16])();
extern "C" u8 g_nCbCountB_14d3f143d;
extern "C" void (*g_CbListB_1671fc800[16])(bool);

struct DynSlot
{
    void* ptr;
    void* extra;
    u8 flag;
    u8 pad;
    u16 tag;
};
extern "C" DynSlot g_DynSlots_14d3f13f0[16];

struct TextureObj
{
    u8 pad0[0x14];
    u32 flags14;            // 0x14
    u32 f18_bit0 : 1;       // 0x18
    bool f18_dirty : 1;
    u32 f18_rest : 30;
    u8 pad1[0x14];
    u16 width;              // 0x30
    u16 height;             // 0x32
    u16 depth;              // 0x34
    u16 pad2;               // 0x36
    u16 mipTag;             // 0x38
    u8 pad3[0x0E];
    void* data;             // 0x48
};

struct MeshDesc24 { u32 v[6]; };
struct Vec3 { float x, y, z; };
struct Color4 { int c[4]; };

struct __declspec(align(16)) MeshCopy24 { u32 v[6]; };
static FORCEINLINE void CopyMesh24(u32* dst, const MeshDesc24* src)
{
    *reinterpret_cast<__m128*>(dst) = *reinterpret_cast<const __m128*>(src);
    *reinterpret_cast<double*>(dst + 4) = *reinterpret_cast<const double*>(src->v + 4);
}
static FORCEINLINE void CopyColor4(Color4* dst, const Color4* src)
{
    dst->c[0] = src->c[0];
    dst->c[1] = src->c[1];
    dst->c[2] = src->c[2];
    dst->c[3] = src->c[3];
}

struct Context
{
    u8 pad0[0x100];
    void* immediate;        // 0x100
    u8 pad1[0x64];
    u32 vbOffset;           // 0x16C
    u8 pad2[0x20];
    MeshDesc24 lockedMesh;  // 0x190
    u32 lockedCount;        // 0x1A8
    u8 pad3[0x08];
    int lockedExtra;        // 0x1B4
};

struct BufferObj
{
    int count;              // 0x00
    u32 pad0;
    void* mem0;             // 0x08
    void* mem1;             // 0x10
    void* gpu1;             // 0x18
    void* gpu0;             // 0x20
    void* extra;            // 0x28
    u8 isCube;              // 0x30
};

struct PerfCtx
{
    u8 pad0[0x1A8];
    int w;                  // 0x1A8
    int h;                  // 0x1AC
    u8 pad1[0x1C890];
    int idx0;               // 0x1CA40
    int idx1;               // 0x1CA44
};

struct PerfState
{
    u8 pad0[0x74];
    int w;                  // 0x74
    int h;                  // 0x78
    int idx;                // 0x7C
};

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    CommandBuffer* buffer = Reserve_1403DE660(playback, sizeof(Command), alignof(Command) - 1);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

static FORCEINLINE int GetTlsInt(u64 offset)
{
    u8* base = static_cast<u8*>(reinterpret_cast<void**>(__readgsqword(0x58))[0]);
    return *reinterpret_cast<int*>(base + offset);
}

static FORCEINLINE void CommitLocked(u32 size)
{
    int head = g_nCommitHead_1635a7310 + static_cast<int>(size);
    u32 tail = static_cast<u32>(g_nCommitTail_1635a7318);
    g_nCommitHead_1635a7310 = head;
    s64 delta = static_cast<s64>(static_cast<u32>(head)) - static_cast<s64>(tail);
    _InterlockedExchangeAdd64(&g_nCommitTail_1635a7318, delta);
}

}
using namespace QueuedRenderExtra;

// When frame-dirty is set, queues Exec_1403F7A30 with stored source dimensions and target (w, h), then clears the flag.
// @decomp va=0x1403f8040 symbol=QueuedRender_FlushFrameResize status=cleaned name=QueuedRender_FlushFrameResize subsys=rendering
extern "C" DECOMP_NOINLINE void QueuedRender_FlushFrameResize(int w, int h)
{
    if (!g_bFrameDirty_14c1db0dd)
        return;
    PerfState* st = static_cast<PerfState*>(g_pPerfState_14d3f7d38);
    int sh = st->h;
    int sw = st->w;
    int idx = st->idx;
    struct Cmd { void (*fn)(void*, int, int, int, int, int, int, bool); void* st; int idx; int zero; int sw; int sh; int w; int h; union { u64 raw; bool flag; }; };
    Cmd* c = Reserve<Cmd>(Play_1403F8B40);
    std::memset(&c->idx, 0, 0x20);
    c->fn = Exec_1403F7A30;
    c->st = st;
    c->idx = idx;
    c->zero = 0;
    c->sw = sw;
    c->sh = sh;
    c->w = w;
    c->h = h;
    c->flag = true;
    Commit_1403DF1B0(sizeof(Cmd));
    g_bFrameDirty_14c1db0dd = 0;
}

// Invokes mesh vfunc +0x2F0 and queues an extended draw command with all scalar/float parameters to the immediate context.
// @decomp va=0x1403cf2f0 symbol=CMatQueuedRenderContext_DrawMeshEx status=cleaned name=CMatQueuedRenderContext::DrawMeshEx subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_DrawMeshEx(
    Context* ctx, void* mesh, int a, int b,
    int c0, int d, bool e, float f, float g, float h, float i,
    int j, int k, void* l, int m, int n, float o)
{
    reinterpret_cast<void(*)(void*, void*)>((*reinterpret_cast<void***>(mesh))[0x2F0 / 8])(mesh, l);
    void* imm = ctx->immediate;
    struct Cmd {
        void (*fn)(); void* obj; void* mesh; int a; int b;
        int c0; int d; bool e; u8 pad[3]; float f; float g; float h; float i;
        int j; int k; void* l; int m; int n; float o; u32 pad3;
    };
    Cmd* cmd = Reserve<Cmd>(Play_1403D0350);
    Clear_14119FFD0(cmd, 0, sizeof(Cmd));
    cmd->fn = Exec_1403D05F8;
    cmd->obj = imm;
    cmd->mesh = mesh;
    cmd->a = a;
    cmd->b = b;
    cmd->c0 = c0;
    cmd->d = d;
    cmd->e = e;
    cmd->f = f;
    cmd->g = g;
    cmd->h = h;
    cmd->i = i;
    cmd->j = j;
    cmd->k = k;
    cmd->l = l;
    cmd->m = m;
    cmd->n = n;
    cmd->o = o;
    Commit_1403DF1B0(sizeof(Cmd));
}
} // namespace detail_queued_render2

// --- queued_tex ---
namespace detail_queued_tex
{
namespace QueuedTextureCreate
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

struct IMemAlloc
{
    void** vtbl;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE void GlobalFree(void* ptr)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    typedef void (*FreeFn)(IMemAlloc*, void*);
    reinterpret_cast<FreeFn>(g_pMemAlloc->vtbl[0x28 / 8])(g_pMemAlloc, ptr);
}

static FORCEINLINE void* GlobalAlloc(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    typedef void* (*AllocFn)(IMemAlloc*, size_t);
    return reinterpret_cast<AllocFn>(g_pMemAlloc->vtbl[0x08 / 8])(g_pMemAlloc, size);
}

struct TexObj
{
    u8 pad0[0x14];
    u32 flags14;        // 0x14
    u32 flags18;        // 0x18
    u8 pad1C[0x08];
    int fmt;            // 0x24
    u16 width;          // 0x28
    u16 height;         // 0x2A
    u16 depth;          // 0x2C
    u16 mipCount;       // 0x2E
    u32 f30;            // 0x30
    u32 f34;            // 0x34
    u16 frameCount;     // 0x38
    u8 pad3A[0x0A];
    u16 f44;            // 0x44
    u16 pad46;
    u16* handles;       // 0x48
    u8 pad50[0x08];
    struct { void** vtbl; }* sub58; // 0x58
};

struct TexObj2
{
    u8 pad0[0x14];
    u32 flags14;        // 0x14
    u32 flags18;        // 0x18
    u8 pad1C[0x1A];
    u16 faceOrArray;    // 0x36
    u16 frameCount;     // 0x38
    u8 pad3A[0x0E];
    u16* handles;       // 0x48
    u8 pad50[0x08];
    struct { void** vtbl; }* sub58; // 0x58
};

struct VtfObj
{
    void** vtbl;
};

struct TreeNodeLinks
{
    u16 left;
    u16 right;
    u16 parent;
};

struct MatNode
{
    u64 key;
    struct { void** vtbl; }* mat;
    u64 pad10;
}; // 0x18

struct MatTree
{
    u8 pad0[0x08];
    MatNode* nodes;     // 0x08
    u8 pad10[0x10];
    u16 root;           // 0x20
};

struct MatSys
{
    u8 pad0[0x3D0];
    MatTree tree;
};

extern "C" u8 g_TexCreateEnabled;
extern "C" int g_ThreadMode_14171a9b4;
extern "C" void Play_1403DAD80(CommandBuffer*);
extern "C" void Exec_1403D6C20(void*);
extern "C" void Play_1403CB500(CommandBuffer*);
static FORCEINLINE void Exec_1403D6EC0(void* a, TexObj* b, u8 c)
{
    reinterpret_cast<void (*)(void*, TexObj*, u8)>(&::Exec_1403D6EC0)(a, b, c);
}
extern "C" void TexRelease_1403D6FF0(TexObj*, bool);
extern "C" VtfObj* TexOpenVtf_1403D99F0(TexObj2*, void*, void*);
extern "C" void Play_1403DACB0(CommandBuffer*);
extern "C" void Exec_140411AC0(void*);

extern "C" CommandBuffer* (*g_pfnReserve_14C1DF318)(Playback, u32, u32);
extern "C" void (*g_pfnCommit_14C1DF328)(u32);
extern "C" void Play_14026AA50(CommandBuffer*);
extern "C" void Exec_14041AAF0();
extern "C" void Play_1403AB240(CommandBuffer*);
extern "C" void Exec_1401B3280();
extern "C" TreeNodeLinks* TreeLinks_1403B2D20(MatTree*, u16);

} // namespace QueuedTextureCreate
using namespace QueuedTextureCreate;

// Translates VTF/texture flags into creation flags, queues GPU texture creation, flushes synchronously, and marks the texture ready.
// @decomp va=0x1403d6a70 symbol=Texture_QueuedCreate status=cleaned name=CTexture::QueuedCreate subsys=rendering
extern "C" DECOMP_NOINLINE bool Texture_QueuedCreate(TexObj* self, void* vtf, int extra)
{
    if (!g_TexCreateEnabled)
        return false;

    int fmt = self->fmt;
    u32 f = self->flags14;
    u32 out = (f >> 14) & 1u;
    u32 f18 = self->flags18;
    if (f18 & 4u)
        out |= 0x80u;
    bool isDepth = (fmt == 0x18) || (fmt >= 0x1B && fmt <= 0x1D);
    if ((f & (1u << 19)) && !isDepth)
        out |= 0x20000u;
    if (f & 0x10u)
        out |= 0x40000u;
    u32 m = static_cast<u32>((static_cast<int>(f) & 0x100000) << 8);
    out |= m | 4u;
    if (f & (1u << 15))
    {
        out &= ~4u;
        out |= 0x80002u;
    }
    if (f & (1u << 16))
    {
        out &= ~4u;
        out |= 0x80008u;
    }
    if (f & (1u << 21))
    {
        out &= ~6u;
        out |= 0x4480000u;
    }
    if (f & (1u << 22))
    {
        out &= ~0xCu;
        out |= 0x4880000u;
    }
    if (f & (1u << 24))
    {
        out &= ~4u;
        out |= 0x1080000u;
    }
    if (f & 0x80000000u)
        out |= 0x4000u;
    if (f & 1u)
        out |= 0x1000u;
    if (f & 0x4000000u)
        out |= 0x4000000u;

    self->flags18 = f18 & ~4u;
    int mips = (self->mipCount < 1) ? 1 : self->mipCount;
    u16 frames = self->frameCount;

    struct Cmd
    {
        void* fn;
        TexObj* obj;
        void* vtf;
        union
        {
            u64 raw[2];
            struct
            {
                int extra;
                int mips;
                u16 frames;
                u16 pad;
                u32 flags;
            };
        };
    };
    Cmd* c = Reserve<Cmd>(Play_1403DAD80);
    std::memset(c->raw, 0, sizeof(c->raw));
    c->fn = reinterpret_cast<void*>(&Exec_1403D6C20);
    c->obj = self;
    c->vtf = vtf;
    c->extra = extra;
    c->mips = mips;
    c->frames = frames;
    c->flags = out;
    Commit_1403DF1B0(sizeof(Cmd));
    Flush_1403DF090();
    self->flags18 |= 2u;
    return true;
}
} // namespace detail_queued_tex

