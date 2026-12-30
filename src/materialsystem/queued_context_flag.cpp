#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);

extern "C"
{
CommandBuffer* __fastcall Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
void __fastcall Commit_1403DF1B0(u32 bytes);
void __fastcall Play_1403CB500(CommandBuffer*);
void __fastcall Exec_1403D0628();
}

template<class Command>
static __forceinline Command* Reserve(Playback playback)
{
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660(playback, size, alignof(Command) - 1);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

static __forceinline void ClearSlot(void* command, size_t offset)
{
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}
struct CmdSetFlag
{
    void (*execute)();
    void* immediate;
    u8 flag;
};

struct MatQueuedCtx
{
    u8 pad00[0xf8];
    u8 flags_f8;        // 0xf8
    u8 padf9[0x07];
    void* immediate;    // 0x100
};
}

// @decomp va=0x1403cf1d0 size=155 status=cleaned symbol=QueuedContext_SetFlag_1403CF1D0
extern "C" DECOMP_NOINLINE u8 QueuedContext_SetFlag_1403CF1D0(MatQueuedCtx* self, u8 flag)
{
    void* immInput = self->immediate;
    u64 immBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(immInput)));
    void* imm = reinterpret_cast<void*>(immBits);
    CmdSetFlag* cmd = Reserve<CmdSetFlag>(Play_1403CB500);
    ClearSlot(cmd, offsetof(CmdSetFlag, flag));
    cmd->execute = Exec_1403D0628;
    cmd->immediate = imm;
    cmd->flag = flag;
    Commit_1403DF1B0(sizeof(CmdSetFlag));
    if (flag != (self->flags_f8 & 1))
    {
        self->flags_f8 = static_cast<u8>((self->flags_f8 & 0xfe) | flag);
        void** vt = *reinterpret_cast<void***>(self);
        reinterpret_cast<void (__fastcall*)(void*)>(vt[0x630 / 8])(self);
        flag ^= 1;
    }
    return flag;
}
