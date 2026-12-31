// @decomp-ltcg
#include "vscript/script_numeric.h"

namespace
{
using ScriptNumeric::Value;

struct SQTableNode
{
    Value val;   // +0x00
    Value key;   // +0x10
    s32      next;  // +0x20
    s32      order; // +0x24
};
static_assert(sizeof(SQTableNode) == 0x28, "SQTableNode size");

struct SQTable
{
    u8           pad00[0x48];
    SQTableNode* nodes;      // +0x48
    s32          numOfNodes; // +0x50
    u8           pad54[0x08];
    s32          firstOrder; // +0x5c
};

static FORCEINLINE void AssignValue(Value* dst, const Value* src)
{
    if (src->type & 0x08000000u)
        ++src->object->refs;
    ScriptNumeric::ReplaceSlot(*dst, *src);
}
}

// @decomp va=0x140b37900 symbol=SQTable_Next_140B37900 status=cleaned name=SQTable::Next subsys=particles
extern "C" DECOMP_NOINLINE s32 SQTable_Next_140B37900(SQTable* tbl, const Value* refPos, Value* outKey, Value* outVal)
{
    s32 nextIdx;
    if (refPos->type == 0x1000001u)
    {
        nextIdx = tbl->firstOrder;
    }
    else
    {
        s32 idx = (refPos->type != 0x05000002u) ? 0 : refPos->integer;
        nextIdx = static_cast<u16>(tbl->nodes[idx].order);
        if (nextIdx == idx)
            goto finished;
    }
    if (nextIdx == -1)
        goto finished;
    {
        SQTableNode* node = &tbl->nodes[nextIdx];
        AssignValue(outKey, &node->key);
        AssignValue(outVal, &node->val);
        return nextIdx;
    }
finished:
    return -1;
}
