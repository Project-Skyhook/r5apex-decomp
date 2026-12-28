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
    Position copy = *value;
    VectorValue result;
    result.type = 0x40000;
    result.x = copy.x;
    result.y = copy.y;
    result.z = copy.z;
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
