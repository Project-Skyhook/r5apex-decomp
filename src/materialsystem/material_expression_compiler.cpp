#include "tier0/platform.h"

namespace
{
struct Operand
{
    unsigned type, offset;
    u64 value;
};
struct Evaluator
{
    byte code[0x400];
    Operand operands[29];
    byte operators[260];
    unsigned offset, operatorCount, operandCount;
};
struct Rule
{
    byte types, opcode, alternateTypes, alternateOpcode;
};
extern "C" const Rule g_Rules_14171BAE0[];
extern "C" void Emit_1404387D0(Evaluator*, byte, unsigned, unsigned, unsigned);
}

// @decomp va=0x140438a60 symbol=MaterialExpr_ApplyOperator status=cleaned name=MaterialExpr::ApplyOperator subsys=rendering
extern "C" DECOMP_NOINLINE bool MaterialExpr_ApplyOperator(Evaluator* e)
{
    byte op = e->operators[--e->operatorCount];
    if (op == 28)
        return false;
    unsigned count = 1;
    unsigned types = e->operands[e->operandCount - 1].type;
    unsigned key = (types & 3) << 2;
    if (op >= 3)
    {
        ++count;
        unsigned second = e->operands[e->operandCount - 2].type;
        key |= (second & 3) << 4;
        types |= second << 8;

        if (op >= 23)
        {
            ++count;
            unsigned third = e->operands[e->operandCount - 3].type;
            key |= (third & 3) << 6;
            types |= third << 16;
        }
    }
    const Rule& rule = g_Rules_14171BAE0[op];
    int result;
    if (rule.types >= key)
    {
        Emit_1404387D0(e, rule.opcode, rule.types, key, types);
        result = rule.types & 3;
    }
    else if (rule.alternateTypes >= key)
    {
        Emit_1404387D0(e, rule.alternateOpcode, rule.alternateTypes, key, types);
        result = rule.alternateTypes & 3;
    }
    else
        return false;
    e->operandCount += 1 - count;
    Operand& top = e->operands[e->operandCount - 1];
    top.type = result;
    top.offset = e->offset;
    return true;
}
