// Source Engine materialsystem: FlushRenderBatches implementation.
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
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32, u32);
extern "C" void Commit_1403DF1B0(u32);
struct Batch
{
    byte reserved[0x1a8];
    int first, second;
    byte padding[0x1c890];
    unsigned start, end;
};
struct State
{
    byte reserved[0x74];
    int first, second;
    unsigned start;
};
struct Command
{
    void (*apply)(State*, unsigned, unsigned, int, int, int, int, bool);
    State* state;
    unsigned start, end;
    int x, y, x2, y2;
    bool final;
};
extern "C" Batch* g_Batches_14D3F7D10[4];
extern "C" State* g_State_14D3F7D38;
static unsigned g_Count_14C1DF3BC;
static int g_Enabled_14D3F1438;
extern "C" void Play_1403F8B40(CommandBuffer*);
extern "C" void Apply_1403F7A30(State*, unsigned, unsigned, int, int, int, int, bool);
}

// @decomp va=0x1403f7f00 symbol=FlushRenderBatches_1403F7F00 status=cleaned name=FlushRenderBatches subsys=rendering
extern "C" DECOMP_NOINLINE void FlushRenderBatches_1403F7F00()
{
    if (!g_Count_14C1DF3BC)
        return;
    State* state = g_State_14D3F7D38;
    int x = state->first = g_Batches_14D3F7D10[0]->first;
    int y = state->second = g_Batches_14D3F7D10[0]->second;
    state->start = g_Batches_14D3F7D10[0]->start;
    if (g_Enabled_14D3F1438)
    {
        Batch* last = g_Batches_14D3F7D10[g_Count_14C1DF3BC - 1];
        unsigned end = last->end + 1;
        unsigned start = last->start;
        CommandBuffer* buffer = Reserve_1403DE660(Play_1403F8B40, sizeof(Command), alignof(Command) - 1);
        u64 address;
        _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
        Command* cmd = reinterpret_cast<Command*>(address);
        memset(cmd, 0, sizeof(Command));
        cmd->apply = Apply_1403F7A30;
        cmd->state = state;
        cmd->start = start;
        cmd->end = end;
        cmd->x = x;
        cmd->y = y;
        cmd->x2 = x;
        cmd->y2 = y;
        cmd->final = false;
        Commit_1403DF1B0(sizeof(Command));
    }
    memset(g_Batches_14D3F7D10, 0, sizeof(g_Batches_14D3F7D10));
    g_Count_14C1DF3BC = 0;
    g_Enabled_14D3F1438 = 0;
}
