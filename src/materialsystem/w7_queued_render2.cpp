#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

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

extern "C" void Exec_1403D6EC0(void*, bool);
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

