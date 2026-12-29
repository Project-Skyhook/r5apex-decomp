// Source Engine: Executes queued playback commands and forwards nested interface slot calls.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Interface
{
    const void* const* methods;
};

template<class Result, class... Args>
static FORCEINLINE Result Invoke(Interface* obj, size_t slot, Args... args)
{
    using Method = Result (*)(Interface*, Args...);
    return reinterpret_cast<Method>(obj->methods[slot])(obj, args...);
}
}

struct PlaybackBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
    u32 readOffset;
};

// @decomp va=0x14026aa70 symbol=Engine_PlayCommand_14026AA70 status=cleaned name=Engine_PlayCommand subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PlayCommand_14026AA70(PlaybackBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*);
        u8 payload[16];
    };
    u64 address;
    _addcarry_u64(0, buffer->readOffset, reinterpret_cast<u64>(buffer->data), &address);
    auto* command = reinterpret_cast<Command*>(address);
    command->execute(command->payload);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x1401fd930 symbol=Engine_Forward_1401FD930 status=cleaned name=Engine_ForwardNestedSlot1 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 Engine_Forward_1401FD930(Interface* self)
{
    return Invoke<u64>(Invoke<Interface*>(self, 259), 1);
}
