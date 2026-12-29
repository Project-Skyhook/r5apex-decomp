// Source Engine particles/script expression tree evaluator (default /fp:fast).

#include "tier0/platform.h"

struct ExprNode
{
    s32 op;
    u32 pad_04;
    union
    {
        struct
        {
            s32 lhs;
            s32 rhs;
        };
        u8* ptr;
    };
};
static_assert(sizeof(ExprNode) == 0x10, "ExprNode size");

struct ExprGroupData
{
    u8  count;
    u8  pad_01[3];
    s16 childOffsets[1];
};

// Recursively evaluate a script expression node tree.
// @decomp va=0x140b2d1f0 symbol=ExprNode_Eval_140B2D1F0 status=cleaned name=sub_140b2d1f0 subsys=particles
extern "C" DECOMP_NOINLINE bool ExprNode_Eval_140B2D1F0(const ExprNode* node)
{
    for (;;)
    {
        switch (node->op)
        {
        case 0:
            return false;
        case 1:
        case 6:
            node += node->rhs;
            continue;
        case 3:
        case 4:
            node += node->lhs;
            continue;
        case 7:
            return ExprNode_Eval_140B2D1F0(node + node->lhs) || ExprNode_Eval_140B2D1F0(node + node->rhs);
        case 2:
            return *reinterpret_cast<const bool*>(node->ptr + 0x98);
        case 5:
        {
            if (ExprNode_Eval_140B2D1F0(node + reinterpret_cast<const ExprGroupData*>(node->ptr)->childOffsets[0]))
                return true;
            for (s32 i = 0; i < reinterpret_cast<const ExprGroupData*>(node->ptr)->count; ++i)
            {
                if (ExprNode_Eval_140B2D1F0(node + reinterpret_cast<const ExprGroupData*>(node->ptr)->childOffsets[i + 1]))
                    return true;
            }
            return false;
        }
        default:
            return false;
        }
    }
}
