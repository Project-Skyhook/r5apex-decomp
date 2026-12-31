#include "tier0/pointer_bits.h"
#include "vscript/script_type_names.h"
#include "vscript/script_numeric.h"

static DECOMP_NOINLINE const char* SQ_TypeName_140B2BD50(s32 nType)
{
    return ScriptNative::TypeName(nType);
}

namespace ScriptExpressions
{
using namespace ScriptNumeric;
struct Compiler;
struct Node
{
    u8 reserved[0x18];
    Value constant;
};

extern "C" __declspec(noreturn) void NodeError_141068FD0(Compiler*, const Node*, const char*, ...);

// @decomp va=0x141079940 symbol=SQCompiler_GetExpNodeObjectAsFloat_141079940 status=cleaned name=SQCompiler::GetExpNodeObjectAsFloat subsys=audio_and_miles
extern "C" DECOMP_NOINLINE float SQCompiler_GetExpNodeObjectAsFloat_141079940(Compiler* compilerInput, const Node* node)
{
    auto* nodeRef = PointerOps::ThroughCarry(node);
    auto* compiler = PointerOps::ThroughSimd(compilerInput);
    const u32 type = node->constant.type;
    switch (type)
    {
    case 0x5000002:
        return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(nodeRef->constant.integer)));
    case 0x5000004:
        return nodeRef->constant.number;
    default:
        NodeError_141068FD0(compiler, node, "Expected float, found %s", SQ_TypeName_140B2BD50(type));
    }
}
}

namespace
{
using namespace ScriptNumeric;

extern "C" void SQ_ToString_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_RaiseError_1410833A0(VM*, const char*, ...);

}

// @decomp va=0x141061510 symbol=SQVM_GetArgChecked_141061510 status=cleaned name=SQVM_GetArgChecked subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool SQVM_GetArgChecked_141061510(VM* vm, s32 index, u32 expectedType, Value** output)
{
    Value* argument;
    if (index >= 0)
        argument = &vm->args[static_cast<s64>(index) - 1];
    else
        argument = &vm->stack[vm->top + static_cast<u32>(index)];
    *output = argument;
    if (argument->type != expectedType)
    {
        Value rendered;
        rendered.tag = 0x01000001;
        std::memset(&rendered.object, 0, sizeof(rendered.object));
        SQ_ToString_14109AED0(vm, argument, &rendered);
        const char* description = rendered.stringObject + 0x40;
        const char* expected = SQ_TypeName_140B2BD50(expectedType);
        SQ_RaiseError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, description);
        if ((rendered.type & 0x08000000) && --rendered.object->refs == 0)
            rendered.object->Release();
        return false;
    }
    return true;
}

namespace
{
struct Compiler
{
    byte reserved[0x38b];
    u8 requireType;
    u8 typeResolved;
};
struct Type
{
    u32 kind;
    u32 reserved;
    u32 id;
};
struct Operand
{
    byte reserved[0x10];
    Type* type;
};

extern "C" const char* SQ_ExpectedType_140B2D120(const Type*);
extern "C" __declspec(noreturn) void SQCompiler_Error_141068FD0(Compiler*, const Operand*, const char*, ...);
}

// @decomp va=0x141079ad0 symbol=SQCompiler_EnforceType_Flexible_141079AD0 status=cleaned name=SQCompiler::EnforceType_Flexible subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_EnforceType_Flexible_141079AD0(
    Compiler* self, const byte* node, s32 opIdx, const char* opName)
{
    const Operand* operand = *reinterpret_cast<Operand* const*>(node + static_cast<s64>(opIdx) * static_cast<s64>(sizeof(Operand*)) + 0x30);
    const Type* typeInfo = operand->type;
    if (typeInfo->kind == 0)
    {
        const u32 t = typeInfo->id;
        if (t == 0)
        {
            if (self->requireType != 0)
            {
                const char* found = SQ_ExpectedType_140B2D120(typeInfo);
                const char* exp = SQ_TypeName_140B2BD50(0x5000002);
                SQCompiler_Error_141068FD0(
                    self, operand,
                    "Expected type \"%s\" as operand %d of \"%s\"; found type \"%s\"",
                    exp, opIdx + 1, opName, found);
            }
            self->typeResolved = 0;
            return;
        }
        if (t == 0x5000002)
            return;
    }
    const char* found = SQ_ExpectedType_140B2D120(typeInfo);
    const char* exp = SQ_TypeName_140B2BD50(0x5000002);
    SQCompiler_Error_141068FD0(
        self, operand,
        "Expected type \"%s\" as operand %d of \"%s\"; found type \"%s\"",
        exp, opIdx + 1, opName, found);
}
