// Source Engine vscript (codecs/miles): Miles_EmitStatement implementation.
#include "tier0/platform.h"


namespace
{
struct Instruction { int opcode; int operands[3]; };
struct Program
{
    u8 gap[0x4400];
    Instruction* code;
    u32 count;
    u8 reserved[0x1c];
    u32 first;
};
struct Compiler
{
    void* methods;
    Program* program;
};
struct Node { int kind; u32 location; };
extern "C" void SetLocation_141086570(Program*, u32, int);
extern "C" void Prepare_14107E7C0(Compiler*, Node*);
extern "C" void Emit_14107ED60(Compiler*, Node*, int);
extern "C" u8 NodeFlags_1413201D0[][2];
extern "C" void Finish_1410856E0(Program*);
}

// @decomp va=0x14107e860 symbol=Miles_EmitStatement_14107E860 status=cleaned name=Miles_EmitStatement subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_EmitStatement_14107E860(Compiler* self, Node* node)
{
    if (u32(node->kind) > 2)
        SetLocation_141086570(self->program, node->location & 0x3fffff, 0);
    Prepare_14107E7C0(self, node);
    Emit_14107ED60(self, node, -1);
    if (NodeFlags_1413201D0[node->kind][0])
    {
        Program* program = self->program;
        u32 last = program->count - 1;
        if (program->first <= last)
        {
            Instruction& ins = program->code[last];
            if (ins.opcode == 0x29 || ins.opcode == 0x26)
            {
                ins.opcode = 0x65;
                program = self->program;
            }
        }
        Finish_1410856E0(program);
    }
}
