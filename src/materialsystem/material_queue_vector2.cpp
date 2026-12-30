// @decomp-remove-flags /GT
// @decomp-flags /GA /fp:precise
#include "materialsystem/render_command_buffer.h"
#include <cstring>

namespace
{
using namespace RenderCommands;

extern "C" __declspec(thread) int g_MaterialMode; // TLS +0x20

struct Parameter
{
    u16 id, offset;
    byte type, flags;
};
struct Material
{
    byte pad[0x38];
    Parameter* parameters;
    byte* data[2];
    byte pad50[0xd4];
    int changes;
};

extern "C" void Playback_1403B1F00(CommandBuffer*);
extern "C" void Dispatch_1403B2074();

struct Command
{
    void (*dispatch)();
    void* immediate;
    short index;
    float x, y;
};
}

// @decomp va=0x1403b1400 symbol=QueueVector2_1403B1400 status=cleaned name=CMaterial::vfunc_120 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueVector2_1403B1400(Material* __restrict mat, short index, const float* valuesIn)
{
    u64 inputBits;
    _addcarry_u64(0, reinterpret_cast<u64>(valuesIn), 0, &inputBits);
    const float* input = reinterpret_cast<const float*>(inputBits);
    float x = input[0];
    float y = input[1];
    int mode = g_MaterialMode;
    auto* values = reinterpret_cast<float*>(mat->data[mode] + mat->parameters[index].offset);
    if (values[0] == x && values[1] == y)
        return;
    values[0] = x;
    values[1] = y;
    if (mode == 1)
    {
        mat->changes += mat->parameters[index].flags & 1;
        return;
    }
    auto* slot = Reserve<Command>(Playback_1403B1F00);
    std::memset(slot, 0, sizeof(Command));
    slot->dispatch = Dispatch_1403B2074;
    slot->immediate = mat;
    slot->index = index;
    slot->x = x;
    slot->y = y;
    Commit_1403DF1B0(sizeof(Command));
}
