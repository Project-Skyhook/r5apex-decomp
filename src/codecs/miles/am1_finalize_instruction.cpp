// Source Engine codecs/miles: Miles_FinalizeInstruction implementation.
#include "tier0/platform.h"

namespace
{
struct Instruction
{
    int operation;
    int operand;
    u64 payload;
};
struct Generator
{
    u8 reserved[0x4400];
    Instruction* instructions;
    u32 count;
    u8 padding[0x1c];
    u32 first;
};
struct Compiler
{
    void* methods;
    Generator* generator;
};
extern "C" void Finish_1410856E0(Generator*);
}

// @decomp va=0x141078d40 symbol=Miles_FinalizeInstruction_141078D40 status=cleaned name=Miles_FinalizeInstruction subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_FinalizeInstruction_141078D40(Compiler* compiler)
{
    Generator* generator = compiler->generator;
    const u32 index = generator->count - 1;
    if (generator->first <= index)
    {
        Instruction& instruction = generator->instructions[index];
        if (instruction.operation == 0x29 || instruction.operation == 0x26)
        {
            instruction.operation = 0x65;
            generator = compiler->generator;
        }
    }

    Finish_1410856E0(generator);
}
