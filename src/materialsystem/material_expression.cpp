// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <limits.h>
#include <math.h>

namespace
{
union Operand
{
    s32 integer;
    float number;
};

struct Expression
{
    const byte* code;
    u32 depth;
    Operand stack[1];

    FORCEINLINE const Operand& Pop()
    {
        --depth;
        return stack[depth];
    }

    template<typename T> FORCEINLINE T Read()
    {
        T value = *reinterpret_cast<const T*>(code);
        code += sizeof(T);
        return value;
    }
};
}

// @decomp va=0x140438020 symbol=MaterialExpr_LoadInt status=cleaned name=MaterialExpr::LoadInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_LoadInt(s32 value, Expression* expr)
{
    expr->stack[expr->depth++].integer = value;
    return expr->Read<s32>();
}

// @decomp va=0x140438040 symbol=MaterialExpr_PushInt status=cleaned name=MaterialExpr::PushInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_PushInt(s32 value, Expression* expr)
{
    expr->stack[expr->depth++].integer = *reinterpret_cast<const s32*>(expr->code);
    expr->code += sizeof(s32);
    return value;
}

// @decomp va=0x140438060 symbol=MaterialExpr_LoadIntRef status=cleaned name=MaterialExpr::LoadIntRef subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_LoadIntRef(s32 value, Expression* expr)
{
    expr->stack[expr->depth++].integer = value;
    return *expr->Read<const s32*>();
}

// @decomp va=0x140438080 symbol=MaterialExpr_PushIntRef status=cleaned name=MaterialExpr::PushIntRef subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_PushIntRef(s32 value, Expression* expr)
{
    expr->stack[expr->depth++].integer = *expr->Read<const s32*>();
    return value;
}

// @decomp va=0x1404380a0 symbol=MaterialExpr_ToBool status=cleaned name=MaterialExpr::ToBool subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_ToBool(s32 value, Expression* expr)
{
    return value != 0;
}

// @decomp va=0x1404380b0 symbol=MaterialExpr_NegateInt status=cleaned name=MaterialExpr::NegateInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_NegateInt(s32 value, Expression* expr)
{
    return -value;
}

// @decomp va=0x1404380c0 symbol=MaterialExpr_AddInt status=cleaned name=MaterialExpr::AddInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_AddInt(s32 value, Expression* expr)
{
    return expr->Pop().integer + value;
}

// @decomp va=0x1404380d0 symbol=MaterialExpr_SubtractInt status=cleaned name=MaterialExpr::SubtractInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_SubtractInt(s32 value, Expression* expr)
{
    return expr->Pop().integer - value;
}

// @decomp va=0x1404380e0 symbol=MaterialExpr_MultiplyInt status=cleaned name=MaterialExpr::MultiplyInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_MultiplyInt(s32 value, Expression* expr)
{
    return expr->Pop().integer * value;
}

// @decomp va=0x1404380f0 symbol=MaterialExpr_DivideInt status=cleaned name=MaterialExpr::DivideInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_DivideInt(s32 value, Expression* expr)
{
    s32 lhs = expr->Pop().integer;
    if (value)
        return lhs / value;
    return lhs < 0 ? INT_MIN : INT_MAX;
}

// @decomp va=0x140438110 symbol=MaterialExpr_ModuloInt status=cleaned name=MaterialExpr::ModuloInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_ModuloInt(s32 value, Expression* expr)
{
    s32 lhs = expr->Pop().integer;
    return value ? lhs % value : 0;
}

// @decomp va=0x140438130 symbol=MaterialExpr_ShiftLeft status=cleaned name=MaterialExpr::ShiftLeft subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_ShiftLeft(s32 value, Expression* expr)
{
    return expr->Pop().integer << value;
}

// @decomp va=0x140438140 symbol=MaterialExpr_ShiftRight status=cleaned name=MaterialExpr::ShiftRight subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_ShiftRight(s32 value, Expression* expr)
{
    return expr->Pop().integer >> value;
}

// @decomp va=0x140438150 symbol=MaterialExpr_Equal status=cleaned name=MaterialExpr::Equal subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_Equal(s32 value, Expression* expr)
{
    return expr->Pop().integer == value;
}

// @decomp va=0x140438170 symbol=MaterialExpr_NotEqual status=cleaned name=MaterialExpr::NotEqual subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_NotEqual(s32 value, Expression* expr)
{
    return expr->Pop().integer != value;
}

// @decomp va=0x140438190 symbol=MaterialExpr_Greater status=cleaned name=MaterialExpr::Greater subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_Greater(s32 value, Expression* expr)
{
    return expr->Pop().integer > value;
}

// @decomp va=0x1404381b0 symbol=MaterialExpr_Less status=cleaned name=MaterialExpr::Less subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_Less(s32 value, Expression* expr)
{
    return expr->Pop().integer < value;
}

// @decomp va=0x1404381d0 symbol=MaterialExpr_GreaterEqual status=cleaned name=MaterialExpr::GreaterEqual subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_GreaterEqual(s32 value, Expression* expr)
{
    return expr->Pop().integer >= value;
}

// @decomp va=0x1404381f0 symbol=MaterialExpr_LessEqual status=cleaned name=MaterialExpr::LessEqual subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_LessEqual(s32 value, Expression* expr)
{
    return expr->Pop().integer <= value;
}

// @decomp va=0x140438210 symbol=MaterialExpr_SelectInt status=cleaned name=MaterialExpr::SelectInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_SelectInt(s32 value, Expression* expr)
{
    s32 other = expr->Pop().integer;
    return expr->Pop().integer ? other : value;
}

// @decomp va=0x140438230 symbol=MaterialExpr_LogicalNot status=cleaned name=MaterialExpr::LogicalNot subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_LogicalNot(s32 value, Expression* expr)
{
    return !value;
}

// @decomp va=0x140438240 symbol=MaterialExpr_LogicalAnd status=cleaned name=MaterialExpr::LogicalAnd subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_LogicalAnd(s32 value, Expression* expr)
{
    return expr->Pop().integer && value;
}

// @decomp va=0x140438260 symbol=MaterialExpr_LogicalOr status=cleaned name=MaterialExpr::LogicalOr subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_LogicalOr(s32 value, Expression* expr)
{
    return expr->Pop().integer || value;
}

// @decomp va=0x140438280 symbol=MaterialExpr_BitNot status=cleaned name=MaterialExpr::BitNot subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_BitNot(s32 value, Expression* expr)
{
    return ~value;
}

// @decomp va=0x140438290 symbol=MaterialExpr_BitAnd status=cleaned name=MaterialExpr::BitAnd subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_BitAnd(s32 value, Expression* expr)
{
    return expr->Pop().integer & value;
}

// @decomp va=0x1404382a0 symbol=MaterialExpr_BitOr status=cleaned name=MaterialExpr::BitOr subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_BitOr(s32 value, Expression* expr)
{
    return expr->Pop().integer | value;
}

// @decomp va=0x1404382b0 symbol=MaterialExpr_MinInt status=cleaned name=MaterialExpr::MinInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_MinInt(s32 value, Expression* expr)
{
    s32 lhs = expr->Pop().integer;
    return lhs <= value ? lhs : value;
}

// @decomp va=0x1404382d0 symbol=MaterialExpr_MaxInt status=cleaned name=MaterialExpr::MaxInt subsys=rendering
extern "C" DECOMP_NOINLINE s32 MaterialExpr_MaxInt(s32 value, Expression* expr)
{
    s32 lhs = expr->Pop().integer;
    return lhs >= value ? lhs : value;
}

// @decomp va=0x1404382f0 symbol=MaterialExpr_LoadFloat status=cleaned name=MaterialExpr::LoadFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_LoadFloat(float value, Expression* expr)
{
    expr->stack[expr->depth++].number = value;
    return expr->Read<float>();
}

// @decomp va=0x140438310 symbol=MaterialExpr_PushFloat status=cleaned name=MaterialExpr::PushFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_PushFloat(float value, Expression* expr)
{
    expr->stack[expr->depth++].number = *reinterpret_cast<const float*>(expr->code);
    expr->code += sizeof(float);
    return value;
}

// @decomp va=0x140438330 symbol=MaterialExpr_LoadFloatRef status=cleaned name=MaterialExpr::LoadFloatRef subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_LoadFloatRef(float value, Expression* expr)
{
    expr->stack[expr->depth++].number = value;
    return *expr->Read<const float*>();
}

// @decomp va=0x140438350 symbol=MaterialExpr_PushFloatRef status=cleaned name=MaterialExpr::PushFloatRef subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_PushFloatRef(float value, Expression* expr)
{
    expr->stack[expr->depth++].number = *expr->Read<const float*>();
    return value;
}

// @decomp va=0x140438370 symbol=MaterialExpr_NegateFloat status=cleaned name=MaterialExpr::NegateFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_NegateFloat(float value, Expression* expr)
{
    return -value;
}

// @decomp va=0x140438380 symbol=MaterialExpr_AddFloat status=cleaned name=MaterialExpr::AddFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_AddFloat(float value, Expression* expr)
{
    return expr->Pop().number + value;
}

// @decomp va=0x140438390 symbol=MaterialExpr_SubtractFloat status=cleaned name=MaterialExpr::SubtractFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_SubtractFloat(float value, Expression* expr)
{
    return expr->Pop().number - value;
}

// @decomp va=0x1404383b0 symbol=MaterialExpr_MultiplyFloat status=cleaned name=MaterialExpr::MultiplyFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_MultiplyFloat(float value, Expression* expr)
{
    return expr->Pop().number * value;
}

// @decomp va=0x1404383c0 symbol=MaterialExpr_DivideFloat status=cleaned name=MaterialExpr::DivideFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_DivideFloat(float value, Expression* expr)
{
    float lhs = expr->Pop().number;
    if (value == 0.0f)
        return lhs < 0.0f ? -INFINITY : INFINITY;
    return lhs / value;
}

// @decomp va=0x140438400 symbol=MaterialExpr_SelectFloat status=cleaned name=MaterialExpr::SelectFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_SelectFloat(float value, Expression* expr)
{
    float other = expr->Pop().number;
    return expr->Pop().integer ? other : value;
}

// @decomp va=0x140438420 symbol=MaterialExpr_MinFloat status=cleaned name=MaterialExpr::MinFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_MinFloat(float value, Expression* expr)
{
    float lhs = expr->Pop().number;
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(lhs), _mm_set_ss(value)));
}

// @decomp va=0x140438440 symbol=MaterialExpr_MaxFloat status=cleaned name=MaterialExpr::MaxFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_MaxFloat(float value, Expression* expr)
{
    float lhs = expr->Pop().number;
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(lhs), _mm_set_ss(value)));
}

// @decomp va=0x140438460 symbol=MaterialExpr_LerpFloat status=cleaned name=MaterialExpr::LerpFloat subsys=rendering
extern "C" DECOMP_NOINLINE float MaterialExpr_LerpFloat(float value, Expression* expr)
{
    float end = expr->Pop().number;
    float start = expr->Pop().number;
    float delta = end - start;
    if (value < 0.5f)
        return start + delta * value;
    return end - (1.0f - value) * delta;
}
