// Compute the total distance between adjacent points in a script array.
#include "vscript/script_numeric.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
using ScriptNumeric::Value;
using ScriptNumeric::RefCounted;

// The binding accepts array<vector>. Vector slots store three floats after the type.
struct VectorSlot
{
    u32 type;
    Vector point;
};

union StackSlot
{
    Value value;
    VectorSlot vector;
};

struct VM
{
    byte pad[0x58];
    Value* args;
    ScriptNumeric::SharedState* shared;
    byte reserved[0x10];
    u32 top;
    byte gap[0xc];
    StackSlot* stack;
};

static_assert(sizeof(StackSlot) == sizeof(Value), "Script stack slot size");

extern "C" Value g_SqZeroInt_142348B20;
extern "C" int Next_141065D70(VM* vm);
extern "C" void DevWarning_8ddb70(const char* fmt, ...);
extern "C" void sq_pushfloat(VM* vm, float value);

static FORCEINLINE void PushSlot(VM* vm, const Value& val)
{
    const u32 index = vm->top++;
    Value& slot = vm->stack[index].value;
    if (val.type & 0x08000000)
        ++val.object->refs;
    ReplaceSlot(slot, val);
}

static FORCEINLINE void PopTwo(VM* vm)
{
    for (int i = 0; i < 2; ++i)
    {
        const u32 index = vm->top - 1;
        vm->top = index;
        Value& slot = vm->stack[index].value;
        u32 isRef = slot.type & 0x08000000u;
        slot.tag = 0x01000001;
        if (isRef)
        {
            RefCounted* old = slot.object;
            slot.object = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            slot.object = nullptr;
        }
    }
}

static FORCEINLINE void ReadTopVec(VM* vm, Vector& v)
{
    const VectorSlot& slot = vm->stack[vm->top - 1].vector;
    if (slot.type == 0x00040000)
    {
        v.x = slot.point.x;
        v.y = slot.point.y;
        v.z = slot.point.z;
    }
}
}

// @decomp va=0x1408b5990 symbol=ScriptGetPathLength status=cleaned name=ScriptGetPathLength subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptGetPathLength(VM* vm)
{
    PushSlot(vm, vm->args[1]);
    PushSlot(vm, g_SqZeroInt_142348B20);

    if (Next_141065D70(vm) < 0)
    {
        DevWarning_8ddb70("array<vector> points can't be size 0.");
        return -1;
    }

    Vector prev;
    ReadTopVec(vm, prev);
    PopTwo(vm);

    float total = 0.0f;
    while (Next_141065D70(vm) >= 0)
    {
        Vector cur;
        ReadTopVec(vm, cur);
        Vector d;
        d.x = cur.x - prev.x;
        d.y = cur.y - prev.y;
        d.z = cur.z - prev.z;
        prev = cur;
        const float distSq = d.x * d.x + d.y * d.y + d.z * d.z;
        total += _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(distSq)));
        PopTwo(vm);
    }

    PopTwo(vm);
    sq_pushfloat(vm, total);
    return 1;
}
