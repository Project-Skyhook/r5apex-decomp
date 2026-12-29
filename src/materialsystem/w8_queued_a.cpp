#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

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

