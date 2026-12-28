#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace W7Queued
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
using namespace W7Queued;

// @decomp va=0x1403cfd50 symbol=W7Q_vfunc_132 status=matched name=CMatQueuedRenderContext::vfunc_132 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_vfunc_132(Context* ctx, void* obj, bool flag)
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

// @decomp va=0x1403cd720 symbol=W7Q_vfunc_81 status=matched name=CMatQueuedRenderContext::vfunc_81 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_vfunc_81(Context* ctx, int mode)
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

// @decomp va=0x1403cce50 symbol=W7Q_vfunc_19 status=matched name=CMatQueuedRenderContext::vfunc_19 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_vfunc_19(Context* ctx, void* mesh, void* b)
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

// @decomp va=0x1403cf030 symbol=W7Q_vfunc_79 status=matched name=CMatQueuedRenderContext::vfunc_79 subsys=rendering
extern "C" DECOMP_NOINLINE bool W7Q_vfunc_79(Context* ctx, int a, void* b, int c0, void* d)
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

// @decomp va=0x1403ccf60 symbol=W7Q_vfunc_62 status=matched name=CMatQueuedRenderContext::vfunc_62 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_vfunc_62(Context* ctx, int x, int y, int w, int h)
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

// @decomp va=0x1403cd0b0 symbol=W7Q_vfunc_28 status=matched name=CMatQueuedRenderContext::vfunc_28 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_vfunc_28(Context* ctx, const __m128* payload)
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

namespace W7Queued2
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
extern "C" void Exec_1403D6EC0(void*, bool);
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
using namespace W7Queued2;

static FORCEINLINE void CommitLocked(u32 size)
{
    u32 head = static_cast<u32>(g_nCommitHead_1635a7310) + size;
    u32 tail = static_cast<u32>(g_nCommitTail_1635a7318);
    g_nCommitHead_1635a7310 = static_cast<int>(head);
    _InterlockedExchangeAdd64(&g_nCommitTail_1635a7318, static_cast<s64>(head) - static_cast<s64>(tail));
}

// @decomp va=0x1403cae10 symbol=W7Q_CAE10 status=matched name=sub_1403cae10 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_CAE10(void* unused, bool flag, float a, float b)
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

// @decomp va=0x1403ffa70 symbol=W7Q_FFA70 status=matched name=sub_1403ffa70 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_FFA70(const ObjWith190* obj)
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

// @decomp va=0x1403ff350 symbol=W7Q_FF350 status=matched name=sub_1403ff350 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_FF350(const ObjWith190* obj)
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

// @decomp va=0x1403cf7b0 symbol=W7Q_vfunc_179 status=matched name=CMatQueuedRenderContext::vfunc_179 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_vfunc_179(Context* ctx, u32 count, const void* src)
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

// @decomp va=0x1403cf870 symbol=W7Q_vfunc_180 status=matched name=CMatQueuedRenderContext::vfunc_180 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_vfunc_180(Context* ctx, u32 count, const void* src)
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

// @decomp va=0x1403dcf80 symbol=W7Q_DCF80 status=matched name=sub_1403dcf80 subsys=rendering
extern "C" DECOMP_NOINLINE void W7Q_DCF80(MemBlock* self, bool freeMem)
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
