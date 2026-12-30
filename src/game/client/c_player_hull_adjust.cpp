// @decomp-flags /fp:precise /favor:AMD64
#include "game/client/entity_root_parent.h"
#include "mathlib/vector.h"

namespace
{
struct Movement { void* methods; u8* volatile player; u8* move; };
extern "C" float C_Player_vfunc275(u8*);
extern "C" void UpdateHull_14081F070(Movement*, int);
}

// @decomp va=0x140821180 symbol=AdjustMovementHull_140821180 status=cleaned name=AdjustMovementHull subsys=client_entities
extern "C" DECOMP_NOINLINE void AdjustMovementHull_140821180(Movement* movement)
{
    *reinterpret_cast<u32*>(movement->player + 0x98) &= ~2u;
    *reinterpret_cast<int*>(movement->player + 0x262c) = 3;
    float speed = C_Player_vfunc275(movement->player);
    *reinterpret_cast<float*>(movement->player + 0x1eb0) = speed;
    movement->player[0x2634] = 0;
    u8* player = movement->player;
    u32 handle = *reinterpret_cast<u32*>(player + 0x3dc);
    if (handle != ~0u)
    {
        EntSlot& slot = g_entList_141f33f58[u16(handle)];
        if (slot.serial == handle >> 16 && slot.ent)
            return;
    }
    float fraction = *reinterpret_cast<float*>(player + 0x3090);
    if (!(fraction <= 0.0f))
        return;
    const Vector& low = *reinterpret_cast<Vector*>(player + 0x2638);
    const Vector& high = *reinterpret_cast<Vector*>(player + 0x2644);
    const Vector& newLow = *reinterpret_cast<Vector*>(player + 0x2650);
    const Vector& newHigh = *reinterpret_cast<Vector*>(player + 0x265c);
    Vector delta;
    delta.x = (newHigh.x - newLow.x) - (high.x - low.x);
    delta.y = (newHigh.y - newLow.y) - (high.y - low.y);
    delta.z = (newHigh.z - newLow.z) - (high.z - low.z);
    if (fraction == 0.0f)
    {
        delta.x *= 0.5f;
        delta.y *= 0.5f;
        delta.z *= 0.5f;
    }
    Vector& position = *reinterpret_cast<Vector*>(movement->move + 0x118);
    position.x += delta.x;
    position.y += delta.y;
    position.z += delta.z;
    player[0x2634] = 1;
    UpdateHull_14081F070(movement, 0);
}
