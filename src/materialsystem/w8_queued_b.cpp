#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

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

