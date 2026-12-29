// Source Engine: Rendering queued offset command emitter.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

struct CommandBuffer_r { void* reserved; u8* data; u32 writeOffset; u32 readOffset; };
struct OffsetCommand_r { void (*apply)(void*); int offset; u8* base; };
struct alignas(16) Header16_r { void (*apply)(void*); int offset; int pad; };

extern "C" {
    CommandBuffer_r* Reserve_1403DE660(void (*)(CommandBuffer_r*), u32, u32); // 0x1403de660
    void Commit_1403DF1B0(u32);                                               // 0x1403df1b0
    void PlayOffsetCommand_1403CB9B0(CommandBuffer_r* buffer);                // 0x1403cb9b0
}

// @decomp va=0x1403cacd0 symbol=QueueOffsetCommand_1403CACD0 status=cleaned name=sub_1403cacd0 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueOffsetCommand_1403CACD0(const Header16_r* header, void* target)
{
    constexpr u32 bytes = sizeof(OffsetCommand_r);
    CommandBuffer_r* buffer = Reserve_1403DE660(PlayOffsetCommand_1403CB9B0, bytes, bytes - 0x11);
    Header16_r h = *header;
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    auto* command = reinterpret_cast<u8*>(address);
    memcpy(command, &h, 16);
    *reinterpret_cast<void**>(command + 16) = target;
    Commit_1403DF1B0(bytes);
}
