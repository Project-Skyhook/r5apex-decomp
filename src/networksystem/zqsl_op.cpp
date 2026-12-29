#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct DrawOp
{
    u16 type;
    byte reserved[14];
};

struct DrawList
{
    byte reserved[0x48];
    u16 required;
    u16 pad;
    u16 count;
    byte unused[10];
    DrawOp* commands;
};

struct CommandState
{
    byte reserved[10];
    byte enabled, active;
};

struct DrawInstance
{
    DrawList* list;
    byte reserved[16];
    byte* state;

    FORCEINLINE CommandState& State(DrawOp* op)
    {
        const unsigned offset = unsigned(reinterpret_cast<size_t>(op) - reinterpret_cast<size_t>(list->commands));
        return reinterpret_cast<CommandState*>(state + 0x20)[size_t(offset) >> 4];
    }
};

struct DrawBuffer
{
    byte reserved[0x20];
    unsigned vertexCount;
    byte pad[12];
    unsigned count, capacity;
};
using Handler = int (*)(void*, DrawInstance*, DrawOp*, DrawBuffer*, unsigned);
extern "C" const Handler g_DrawHandlers_141300BB0[];
extern "C" const unsigned g_OpSizes_141300A70[];
extern "C" void PrepareDraw_1402FC900(void*, DrawInstance*, DrawBuffer*);
}

// @decomp va=0x1402fcff0 symbol=ExecuteDrawList_1402FCFF0 status=cleaned name=ExecuteDrawList subsys=network
extern "C" DECOMP_NOINLINE int ExecuteDrawList_1402FCFF0(void* context, DrawInstance* instance, DrawBuffer* buffer)
{
    DrawList* list = instance->list;
    unsigned start = buffer->count;
    int result = 1;
    if (start + list->required <= buffer->capacity)
    {
        const unsigned vertices = buffer->vertexCount;
        bool prepared = false;
        DrawOp* op = list->commands;
        for (size_t i = 0; i < list->count; ++i)
        {
            if (vertices != buffer->vertexCount)
            {
                if (op->type != 5)
                {
                    if (op->type != 0) goto execute;
                    CommandState& state = instance->State(op);
                    state.active = state.enabled != 0;
                    if (!state.enabled) goto execute;
                }
                if (!prepared)
                {
                    PrepareDraw_1402FC900(context, instance, buffer);
                    prepared = true;
                }
            }
    execute:
            result = g_DrawHandlers_141300BB0[op->type](context, instance, op, buffer, start);
            if (!result)
                break;
            if (op->type != 5)
            {
                if (op->type != 0) goto advance;
                CommandState& state = instance->State(op);
                state.active = false;
                if (!state.enabled) goto advance;
            }
            if (!prepared)
            {
                start = buffer->count;
                start = _mm_cvtsi128_si32(_mm_cvtsi32_si128(start));
                if (start + list->required > buffer->capacity)
                    return 1;
            }
    advance:
            op = reinterpret_cast<DrawOp*>(reinterpret_cast<byte*>(op) + g_OpSizes_141300A70[op->type]);
        }
        if (vertices != buffer->vertexCount && !prepared)
            PrepareDraw_1402FC900(context, instance, buffer);
    }
    return result;
}
