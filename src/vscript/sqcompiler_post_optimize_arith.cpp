#include "tier0/pointer_bits.h"
#include <intrin.h>
namespace
{
struct Type
{
    int kind;
    int flags;
    unsigned id;
};

struct Node
{
    int kind;
    char gap[12];
    Type* type;
    char pad[0x10];
    int op;
    Node* operands[2];
};

extern "C" __declspec(noreturn)
void CompileError_141068FB0(void*, const char*, ...);
}

// @decomp va=0x141079e10 symbol=SQCompiler_PostOptimizeArithNode_141079E10 status=cleaned name=SQCompiler::PostOptimizeArithNode_r subsys=vscript
extern "C" __declspec(noinline) void SQCompiler_PostOptimizeArithNode_141079E10(void* compiler, Node* node, int op, int inverse, int side, Node* (*rawTerms)[32], int* volatile rawCounts)
{
    auto* counts = rawCounts;

    auto* terms = PointerOps::ThroughCarry(rawTerms);
    for (int i = 0; i < 2; ++i)
    {
        Node* child = node->operands[i];
        int group = i && node->op != op ? side ^ 1 : side;
        if (child->kind == 3 && child->op == 0x2e && op == 0x43)
        {
            child = child->operands[0];
            group ^= 1;
        }
        int count = counts[group];
        if (count >= 32)
            CompileError_141068FB0(compiler, "Too many arithmetic nodes to optimize (internal compiler error)");
        if (child->kind == 3 && (child->op == op || child->op == inverse)
            && child->type->kind == 0
            && ((child->type->id & 0x04000000) ? child->op != 0x46 || child->type->id != 0x05000002 : child->type->id == 0x00040000))
        {
            SQCompiler_PostOptimizeArithNode_141079E10(compiler, child, op, inverse, group, terms, counts);
        }
        else
        {
            terms[group][count] = child;
            counts[group] = count + 1;
        }
    }
}
