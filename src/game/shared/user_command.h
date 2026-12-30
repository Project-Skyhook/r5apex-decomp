#pragma once

#include "tier0/platform.h"
#include <cstring>
#include <stddef.h>

namespace UserCommands
{
struct Vector3
{
    float x, y, z;
    void Set(const Vector3& src) { x = src.x; y = src.y; z = src.z; }
    void Clear() { x = 0; y = 0; z = 0; }
};

struct CommandEntry
{
    u32 state[2];
    u32 color;
    int index;
    u32 values[3];
};

struct CommandBase
{
    int number;
    u32 input[12];
    u32 flags;
    signed char selector;
    u8 pad39;
    s16 slot;
    int target;
    byte controls[3];
    byte auxiliary[3];
    byte pad46[2];
    byte samples[0x90];
    u8 count;
    int index;
    Vector3 start, end;
    float time;
    Vector3 origin, angles;
    CommandEntry entries[4];
    u32 extra;
    byte options[6];
    byte pad18e[2];
};

static_assert(sizeof(CommandBase) == 0x190, "base command layout");
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" Vector3 g_Zero_167215060;

template<class Command>
static FORCEINLINE void ResetCommon(Command* cmd)
{
    cmd->number = -1;
    cmd->input[0] = 0;
    cmd->input[1] = 0;
    cmd->input[2] = 0;
    cmd->input[3] = 0;
    cmd->input[4] = 0;
    cmd->input[5] = 0;
    cmd->input[6] = 0;
    cmd->input[7] = 0;
    cmd->input[8] = 0;
    cmd->input[9] = 0;
    cmd->input[10] = 0;
    cmd->input[11] = 0;
    cmd->flags = 0xffff00;
    cmd->selector = -1;
    cmd->slot = -1;
    cmd->target = -1;
    cmd->extra = 0;
    cmd->state[7] = 0;
    auto reset = [](CommandEntry& entry) {
        entry.state[0] = 0;
        entry.state[1] = 0;
        entry.color = 0xffffff;
        entry.index = -1;
        entry.values[0] = 0;
        entry.values[1] = 0;
        entry.values[2] = 0;
    };
    reset(cmd->entries[0]);
    reset(cmd->entries[1]);
    reset(cmd->entries[2]);
    reset(cmd->entries[3]);
    cmd->controls[0] = cmd->controls[1] = 0;
    cmd->controls[2] = 0;
    Clear_14119FFD0(cmd->samples, 0, sizeof(cmd->samples));
    cmd->count = 0;
    cmd->index = -1;
    cmd->start.Set(g_Zero_167215060);
    cmd->end.Set(g_Zero_167215060);
    cmd->time = -1;
    cmd->origin.Set(g_Zero_167215060);
    cmd->angles.Set(g_Zero_167215060);
}
}
