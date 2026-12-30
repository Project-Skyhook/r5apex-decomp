#include "tier0/platform.h"

namespace
{
struct Instruction
{
    int operation;
    int displacement;
    u64 operands;
};
struct Generator
{
    byte pad[0x4390];
    u32* jumps;
    u32 jumpCount;
    byte reserved[0x64];
    Instruction* instructions;
    int count;
    u8 padding[0x1c];
    int nextLabel;
    u8 padding2[0xdc];
    bool hasLabel;
};
struct Compiler
{
    void* methods;
    Generator* volatile generator;
};
struct JumpList
{
    int count;
    u32 indices[1];
};
}

// @decomp va=0x14107e900 symbol=PatchJumpList_14107E900 status=cleaned name=PatchJumpList subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void PatchJumpList_14107E900(Compiler* compiler, const JumpList* jumps)
{
    s64 count = jumps->count;
    if (count > 0)
    {
        const u32* index = jumps->indices;
        do
        {
            Generator* generator = compiler->generator;
            const size_t instruction = *index++;
            const int next = generator->count;
            Instruction* instructions = generator->instructions;
            instructions[instruction].displacement = next - static_cast<int>(instruction) - 1;
        } while (--count);
    }
    Generator* generator = compiler->generator;
    generator->nextLabel = generator->count;
    generator->hasLabel = false;
}
