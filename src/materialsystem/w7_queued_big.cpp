#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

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
extern "C" void Exec_1403D6EC0(void*, TexObj*, u8);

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

