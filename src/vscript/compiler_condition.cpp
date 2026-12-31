// @decomp-flags /GA
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Compiler;
struct Type
{
    int kind;
    int reserved;
    u32 objectType;
};
struct Node
{
    u8 reserved[0x10];
    Type* type;
};
extern "C" const char* DescribeType_140B2D120(const Type*);
extern "C" __declspec(noreturn) void NodeError_141068FD0(Compiler*, const Node*, const char*, ...);
}

// @decomp va=0x1410764b0 symbol=SQCompiler_EnsureConditionCanBeFalse_1410764B0 status=cleaned name=SQCompiler::EnsureConditionalExpressionNodeCanEverBeFalse subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_EnsureConditionCanBeFalse_1410764B0(Compiler* compiler, const Node* expression)
{
    const Type* type = expression->type;
    switch (type->kind)
    {
    case 0:
    {
        u32 objectType = type->objectType;
        if (objectType == 0 || objectType == 0x0a400000)
            return;
        u8 isOptional;
        _addcarry_u8(0, static_cast<u8>(objectType >> 24) & 1, 0, &isOptional);
        if (isOptional)
            return;
        break;
    }
    case 4:
    case 5:
        return;
    }
    NodeError_141068FD0(compiler, expression, "Expression of type \"%s\" may not be used as a condition because it is always true", DescribeType_140B2D120(type));
}
