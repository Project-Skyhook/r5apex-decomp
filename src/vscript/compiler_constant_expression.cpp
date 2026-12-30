// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Compiler
{
    byte mode;
};
struct Node
{
    int kind;
    int flags;
    int childCount;
    byte reserved[0x24];
    Node* children[1];
};

extern "C" Node* ParseExpression_141070DE0(Compiler*);
extern "C" Node* SQ_FoldAstRecursive_M(Compiler*, Node*, Node*);
extern "C" __declspec(noreturn) void SQCompiler_ErrorAtNode(Compiler*, const Node*, const char*, ...);
extern "C" Node g_ConstContext_1423CB088;

extern "C"
{
static DECOMP_NOINLINE Node* FindError_141076760(Compiler* compiler, Node* node)
{
    for (int index = 0; index < node->childCount; ++index)
    {
        Node* child = node->children[index];
        if (child->kind == 5)
            continue;
        Node* result = FindError_141076760(compiler, child);
        if (result)
            return result;
    }
    return nullptr;
}
}
}

// @decomp va=0x1410767c0 symbol=SQCompiler_ParseConstExpr_1410767C0 status=cleaned name=SQCompiler::ParseConstExpr subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* SQCompiler_ParseConstExpr_1410767C0(Compiler* compiler, byte mode)
{
    compiler->mode = mode;
    Node* expr = ParseExpression_141070DE0(compiler);
    Node* result = SQ_FoldAstRecursive_M(compiler, expr, &g_ConstContext_1423CB088);
    if (result->kind != 5)
    {
        Node* bad = FindError_141076760(compiler, result);
        if (!bad)
            bad = result;
        SQCompiler_ErrorAtNode(compiler, bad, "Expected constant expression");
    }
    return result;
}
