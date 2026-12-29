// Source Engine game/shared: ScriptMissileVelocity implementation.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
#include <intrin.h>

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

struct Vector { float x, y, z; };
struct VectorValue { u32 type; Vector vector; };

extern "C" void UpdateVelocity_140D00F10(byte*);
extern "C" __declspec(noalias) void ComputeVelocity_140FCA990(byte*, Vector*, float, float, float*);

static FORCEINLINE float ReadNumber(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

// @decomp va=0x140fe0940 symbol=ScriptMissileVelocity_140FE0940 status=cleaned name=ScriptMissileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptMissileVelocity_140FE0940(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    float second = ReadNumber(vm->args[2]);
    float first = ReadNumber(vm->args[1]);
    byte* missile = static_cast<byte*>(receiver);
    Vector velocity;
    if (Resolve(*reinterpret_cast<u32*>(missile + 0x24c8)))
    {
        if (byte(*reinterpret_cast<u32*>(missile + 0x230) >> 12) & 1)
            UpdateVelocity_140D00F10(missile);
        velocity = *reinterpret_cast<Vector*>(missile + 0x3dc);
    }
    else
        ComputeVelocity_140FCA990(missile, &velocity, first, second, reinterpret_cast<float*>(missile + 0x24f4));

    VectorValue result;
    result.vector.x = velocity.x;
    result.vector.y = velocity.y;
    result.vector.z = velocity.z;
    result.type = 0x40000;
    return Push(vm, reinterpret_cast<Value&>(result));
}
