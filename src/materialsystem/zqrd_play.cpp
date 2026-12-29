#include "tier0/platform.h"
#include <intrin.h>

namespace QueuedRender
{
struct CommandBuffer;
struct Vector3 { float x, y, z; };

// Playback reads the cursor immediately after the producer write offset.
struct ReadView
{
    void* reserved;
    u8* data;
    u32 writeOffset;
    u32 readOffset;

    // Use the low 64 bits of the unsigned address sum.
    FORCEINLINE u64 Current() const
    {
        u64 address;
        _addcarry_u64(0, readOffset, reinterpret_cast<u64>(data), &address);
        return address;
    }
};
}

using namespace QueuedRender;

// @decomp va=0x14054c4d0 symbol=Play_14054C4D0 status=matched name=sub_14054c4d0 subsys=physics
extern "C" DECOMP_NOINLINE void Play_14054C4D0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(const void*, u32, u32, u32, float, float, float, float, float);
        byte payload[40];
        u32 arg2, arg3, arg4;
        float arg5, arg6, arg7, arg8, arg9;
    };
    static_assert(sizeof(Command) == 0x50, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->payload, cmd->arg2, cmd->arg3, cmd->arg4,
                 cmd->arg5, cmd->arg6, cmd->arg7, cmd->arg8, cmd->arg9);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x140548f50 symbol=SetFraction_140548F50 status=matched name=sub_140548f50 subsys=physics
extern "C" DECOMP_NOINLINE void SetFraction_140548F50(float* self, float value)
{
    __m128 x = _mm_set_ss(value);
    __m128 positive = _mm_max_ss(x, _mm_setzero_ps());
    self[8] = _mm_cvtss_f32(_mm_min_ss(positive, _mm_set_ss(1.0f)));
}
