#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
// @decomp-flags /d2SSAOptimizerCFG-
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <immintrin.h>

namespace SpawnPath
{
struct Slot { byte* entity; u32 serial; byte reserved[36]; };
extern Slot slots_14241F1A8[];
struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

struct Vector { float x, y, z; };
struct Path { Vector start, end; };
extern byte teamSpawn_14289A758;
extern byte baseEntity_142895798;
extern byte* DynamicCast_14119FA5C(byte*, int, void*, void*, int);
extern void CalcAbsPosition_140D00790(byte*);
extern void CalcAbsVelocity_140D00F10(byte*);
extern unsigned teamOffset_1423880E0;
extern byte* leadTime_1427A95D8;
extern int teamIndices_14131BA38[];

static FORCEINLINE void Position(byte* entity, Vector& out)
{
    if (byte(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    const Vector& v = *reinterpret_cast<Vector*>(entity + 0x450);
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
}
}
using namespace SpawnPath;

// @decomp va=0x140e16cd0 symbol=ComputeSpawnPath_140E16CD0 status=cleaned name=ComputeSpawnPath subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ComputeSpawnPath_140E16CD0(byte* player, Path* path, int* teamIndex)
{
    Handle& spawn = *reinterpret_cast<Handle*>(player + 0x6d7c);
    byte* point = IndexOps::ThroughCarry(spawn.value) != ~0u && spawn.Get() ? DynamicCast_14119FA5C(spawn.Get(), 0, &baseEntity_142895798, &teamSpawn_14289A758, 0) : nullptr;
    int team;
    float endZ;
    if (point)
    {
        using Team = int (*)(byte*);
        team = (*reinterpret_cast<Team**>(point))[280](point);
        Position(PointerOps::ThroughSimd(point), path->start);
        path->end.x = path->start.x;
        _ReadBarrier();
        path->end.y = path->start.y;
        _ReadBarrier();
        endZ = path->start.z;
    }
    else if (!player[0x499])
    {
        team = *reinterpret_cast<int*>(*reinterpret_cast<byte**>(player + 0x5f08) + teamOffset_1423880E0);
        player = PointerOps::ThroughSimd(player);
        Position(player, path->start);
        float sy = path->start.y;
        float sz = path->start.z;
        float sx = path->start.x;
        if (byte(*reinterpret_cast<u32*>(player + 0x230) >> 12) & 1)
        {
            CalcAbsVelocity_140D00F10(player);
            sy = path->start.y;
            sz = path->start.z;
            sx = path->start.x;
        }
        Vector velocity = *reinterpret_cast<Vector*>(player + 0x3dc);
        velocity.z = 0;
        float time = *reinterpret_cast<float*>(leadTime_1427A95D8 + 0x68);
        Vector delta = { velocity.x * time, velocity.y * time, velocity.z * time };
        Vector end = { delta.x + sx, delta.y + sy, delta.z + sz };
        endZ = end.z;
        path->end.x = end.x;
        path->end.y = end.y;
    }
    else
        return false;
    path->end.z = endZ;
    *teamIndex = teamIndices_14131BA38[team];
    return *teamIndex >= 0;
}
