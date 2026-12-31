#include "tier0/pointer_bits.h"
#include <new>

namespace
{
struct Instruction
{
    int op;
    int arg1;
    u32 arg0;
    u16 arg2, arg3;
};
struct Local
{
    u32 type;
    byte other[36];
};
extern "C" void* SQ_Realloc(void*, u32, u32, s32);

struct FunctionState
{
    byte prefix[0x431c];
    int returnPos;
    byte pad[8];
    Local* locals;
    u32 localCount;
    byte more[0x43f8 - 0x4334];
    int context;
    Instruction* code;
    u32 count, capacity;
    byte pad2[0x44b0 - 0x4410];
    void* parent;
    byte tail[0x4508 - 0x44b8];
    bool optimize;

    FORCEINLINE bool IsLocal(u32 index)
    {
        return index < localCount && locals[index].type != 0x01000001;
    }

    FORCEINLINE void Append(const Instruction& in)
    {
        if (capacity <= count)
        {
            u32 size = count * 2;
            size = size ? size : 4;
            code = static_cast<Instruction*>(SQ_Realloc(
                code, capacity * sizeof(Instruction), size * sizeof(Instruction), context));
            capacity = size;
        }
        new (&code[count++]) Instruction(in);
    }
};

static_assert(sizeof(Instruction) == 16, "Instruction size");
static_assert(sizeof(Local) == 40, "Local variable stride");
static_assert(offsetof(FunctionState, code) == 0x4400, "Instruction buffer");
static_assert(offsetof(FunctionState, optimize) == 0x4508, "Peephole optimization flag");
}

// @decomp va=0x141086630 symbol=AddInstruction_141086630 status=cleaned name=SQFuncState::AddInstruction subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void AddInstruction_141086630(FunctionState* state, const Instruction& in)
{
    // Fold adjacent instructions without overwriting named locals.
    if (int(state->count) > 0 && state->optimize)
    {
        Instruction& prev = PointerOps::ThroughCarry(state)->code[state->count - 1];
        switch (in.op)
        {
        case 20: // Convert a call followed by a return to a tail call.
            if (state->parent && in.arg0 != 255 && prev.op == 7 && state->returnPos < int(state->count) - 1)
                prev.op = 6;
            break;
        case 15:
            if (prev.op == 1 && prev.arg0 == in.arg2 && !PointerOps::ThroughCarry(state)->IsLocal(prev.arg0))
            {
                prev.arg2 = byte(in.arg1);
                prev.op = 10;
                prev.arg0 = in.arg0;
                return;
            }
            break;
        case 8:
            if (prev.op == 1 && prev.arg0 == in.arg1 && !state->IsLocal(prev.arg0))
            {
                prev.op = 9;
                prev.arg0 = in.arg0;
                prev.arg2 = in.arg2;
                prev.arg3 = in.arg3;
                return;
            }
            break;
        case 33:
            if (prev.op == 1 && prev.arg0 == in.arg1 && !state->IsLocal(prev.arg0))
            {
                prev.op = 33;
                prev.arg0 = in.arg0;
                prev.arg2 = prev.arg3 = 255;
                return;
            }
            break;
        case 11: // Redirect a temporary result or combine consecutive moves.
            if (!state->IsLocal(in.arg1))
            {
                if (((prev.op >= 15 && prev.op <= 19) || prev.op == 10) && prev.arg0 == in.arg1)
                {
                    prev.arg0 = in.arg0;
                    return;
                }
                if ((prev.op == 1 || prev.op == 3 || prev.op == 4 || prev.op == 7) && prev.arg0 == in.arg1)
                {
                    prev.arg0 = in.arg0;
                    return;
                }
                if (prev.op == 5 && prev.arg2 == in.arg1)
                {
                    prev.arg2 = u16(in.arg0);
                    return;
                }
                if (prev.op == 21 && prev.arg1 == 1 && prev.arg0 == in.arg1)
                {
                    prev.arg0 = in.arg0;
                    return;
                }
            }
            if (prev.op == 11)
            {
                prev.op = 24;
                prev.arg2 = u16(in.arg0);
                prev.arg3 = byte(in.arg1);
                return;
            }
            break;
        case 1:
            if (prev.op == 1 && in.arg1 < 256)
            {
                prev.op = 5;
                prev.arg2 = u16(in.arg0);
                prev.arg3 = byte(in.arg1);
                return;
            }
            break;
        case 16:
        case 17:
            if (prev.op == 1 && prev.arg0 == in.arg1 && !state->IsLocal(prev.arg0))
            {
                prev.op = in.op == 16 ? 63 : 64;
                prev.arg0 = in.arg0;
                prev.arg2 = in.arg2;
                return;
            }
            break;
        case 21:
            if (prev.op == 21 && prev.arg0 + prev.arg1 == in.arg0)
            {
                prev.arg1 += in.arg1;
                return;
            }
            break;
        case 25:
            if (prev.op == 101)
            {
                prev.op = 76;
                prev.arg1 = in.arg1 + 1;
                return;
            }
            break;
        case 27:
            if (prev.op == 43 && !state->IsLocal(prev.arg0) && prev.arg0 == in.arg0)
                prev.op = 75;
            break;
        }
    }
    state->optimize = true;
    PointerOps::ThroughCarry(state)->Append(in);
}
