// Source Engine vscript (codecs/miles): Miles_EmitArithmeticAssignment implementation.
#include "tier0/platform.h"


namespace
{
struct Node { int kind; u8 pad[36]; int index; Node* first; };
struct Compiler { int state, token; void* arena; };
struct Instruction { int op, first, result; short second, flags; };
extern "C" int Pop_1410856E0(void*);
extern "C" void Emit_141086630(void*, Instruction*);
}

// @decomp va=0x1410708c0 symbol=Miles_EmitArithmeticAssignment_1410708C0 status=cleaned name=Miles_EmitArithmeticAssignment subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_EmitArithmeticAssignment_1410708C0(Compiler* self, int token, Node* node)
{
    short op;
    switch (token)
    {
    case 0x121: op = '+'; break;
    case 0x122: op = '-'; break;
    case 0x13d: op = '*'; break;
    case 0x13e: op = '/'; break;
    case 0x13f: op = '%'; break;
    default: op = 0;
    }
    switch (node->kind)
    {
    case 0x13:
        if (node->first->kind == 0x11)
        {
            int second = Pop_1410856E0(self->arena);
            Instruction inst;
            inst.first = node->index;
            inst.op = 0x6f;
            inst.result = 0;
            inst.second = static_cast<short>(second);
            inst.flags = op;
            Emit_141086630(self->arena, &inst);
        }
        else
        {
            int second = Pop_1410856E0(self->arena);
            Instruction inst;
            inst.op = 0x72;
            inst.result = Pop_1410856E0(self->arena);
            inst.first = node->index;
            inst.second = static_cast<short>(second);
            inst.flags = op;
            Emit_141086630(self->arena, &inst);
        }
        break;
    case 0x12:
    {
        int index = Pop_1410856E0(self->arena);
        int second = Pop_1410856E0(self->arena);
        Instruction inst;
        inst.op = 0x23;
        inst.result = 0;
        inst.first = (Pop_1410856E0(self->arena) << 16) | index;
        inst.second = static_cast<short>(second);
        inst.flags = op;
        Emit_141086630(self->arena, &inst);
        break;
    }
    case 0xf:
    {
        int second = Pop_1410856E0(self->arena);
        Instruction inst;
        inst.op = 0x24;
        inst.result = 0;
        inst.first = Pop_1410856E0(self->arena);
        inst.second = static_cast<short>(second);
        inst.flags = op;
        Emit_141086630(self->arena, &inst);
        break;
    }
    default:
        return;
    }

}
