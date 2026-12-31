#include "tier0/pointer_bits.h"
#include "materialsystem/render_command_buffer.h"
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
using namespace RenderCommands;
struct Command
{
    void (*apply)();
    union
    {
        bool flag;
        u64 argument;
    };
};
extern "C" bool g_Playback_167171C48;
extern "C" void Play_1403AB240(CommandBuffer*);
extern "C" void Apply_1403B3A40();
static_assert(sizeof(Command) == 16, "Playback command size");
}

// @decomp va=0x140848b60 symbol=QueuePlaybackFlag_140848B60 status=cleaned name=QueuePlaybackFlag subsys=client_entities
extern "C" DECOMP_NOINLINE int QueuePlaybackFlag_140848B60(VM* vm)
{
    bool flag = PointerOps::ThroughSimd(vm)->args[1].integer != 0;
    g_Playback_167171C48 = flag;
    CommandBuffer* buffer = Reserve_1403DE660(Play_1403AB240, sizeof(Command), alignof(Command) - 1);
    auto* command = reinterpret_cast<Command*>(buffer->data + buffer->writeOffset);
    u64 argument;
    _addcarry_u64(0, 0, 0, &argument);
    command->argument = argument;
    command->apply = Apply_1403B3A40;
    PointerOps::ThroughSimd(command)->flag = flag;
    Commit_1403DF1B0(sizeof(Command));
    vm = PointerOps::ThroughSimd(vm);
    return Finish(vm, 0);
}
