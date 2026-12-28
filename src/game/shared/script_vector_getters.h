#pragma once

#include "vscript/script_numeric.h"

namespace ScriptVector
{
struct Position
{
    float x, y, z;
};

struct VectorValue
{
    u32 type;
    float x, y, z;
};

using namespace ScriptNumeric;

static FORCEINLINE int PushVectorResult(VM* vm, const Position* value)
{
    // Copy the first two lanes together and preserve the third as raw bits.
    Position copy;
    *reinterpret_cast<double*>(&copy) = *reinterpret_cast<const double*>(value);
    *reinterpret_cast<volatile u32*>(&copy.z) = *reinterpret_cast<const u32*>(&value->z);
    const __m128 xy = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(&copy)));

    VectorValue result;
    result.type = 0x40000;
    result.y = copy.y;
    result.x = _mm_cvtss_f32(xy);
    static_cast<volatile VectorValue&>(result).z = copy.z;
    const Value& raw = reinterpret_cast<const Value&>(result);
    return Push(vm, raw);
}

static FORCEINLINE const Position* VectorArg(const Value& arg)
{
    return reinterpret_cast<const Position*>(reinterpret_cast<const u8*>(&arg) + 4);
}

static FORCEINLINE int IntegerArg(const Value& arg)
{
    return arg.type == 0x05000002 ? arg.integer : int(arg.number);
}

static FORCEINLINE float FloatArg(const Value& arg)
{
    return arg.type == 0x05000004 ? arg.number : float(arg.integer);
}

template<Position* (*Read)(void*, Position*)>
static FORCEINLINE int GetVector(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;

    Position temp;
    Position* value = Read(entity, &temp);
    return PushVectorResult(vm, value);
}
}
