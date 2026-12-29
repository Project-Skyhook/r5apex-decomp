// Source Engine codecs/miles: Miles_ExpressionHasSideEffects and Miles_RequireSideEffects implementations.
#include "tier0/platform.h"

namespace
{
struct Compiler;
struct Node
{
    int kind;
    int flags;
    int childCount;
    u8 reserved[0x24];
    Node* children[1];
};
struct NodeProperties
{
    u8 hasSideEffects;
    u8 flags;
};
extern "C" const NodeProperties NodeProperties_1413201D1[];
extern "C" __declspec(noreturn) void NodeError_141068FD0(Compiler*, const Node*, const char*, ...);
}

// @decomp va=0x14107a5c0 symbol=Miles_ExpressionHasSideEffects_14107A5C0 status=cleaned name=Miles_ExpressionHasSideEffects subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_ExpressionHasSideEffects_14107A5C0(Compiler* compiler, const Node* node)
{
    if (NodeProperties_1413201D1[node->kind].hasSideEffects)
        return true;
    for (int index = 0; index < node->childCount; ++index)
    {
        if (Miles_ExpressionHasSideEffects_14107A5C0(compiler, node->children[index]))
            return true;
    }
    return false;
}

// @decomp va=0x14107e7c0 symbol=Miles_RequireSideEffects_14107E7C0 status=cleaned name=Miles_RequireSideEffects subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_RequireSideEffects_14107E7C0(Compiler* compiler, const Node* node)
{
    const int kind = node->kind;
    if (NodeProperties_1413201D1[kind].hasSideEffects || !kind)
        return;
    if (kind != 0x1a)
        NodeError_141068FD0(compiler, node, "Expression evaluates to a value that doesn't do anything");
    for (int index = 0; index < node->childCount; ++index)
        Miles_RequireSideEffects_14107E7C0(compiler, node->children[index]);
}
