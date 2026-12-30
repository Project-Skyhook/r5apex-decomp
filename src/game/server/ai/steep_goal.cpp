// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include "game/server/entity_handle_lookup.h"

extern "C" void UpdateAbsPosition_140D00790(u8*);

static FORCEINLINE const Vector& Origin(u8* entity)
{
    u8 flags = u8(*reinterpret_cast<u32*>(entity + 0x230) >> 11);
    if (flags & 1)
        UpdateAbsPosition_140D00790(entity);
    return *reinterpret_cast<Vector*>(entity + 0x450);
}

// @decomp va=0x140f0fa50 symbol=AI_IsSteepGoal_140F0FA50 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_IsSteepGoal_140F0FA50(u8* self)
{
    auto* nav = *reinterpret_cast<u8**>(self + 0x40);
    auto* goal = *reinterpret_cast<Vector**>(nav + 0x10);
    if (goal)
    {
        const Vector& origin = Origin(*reinterpret_cast<u8**>(self + 8));
        const float z = origin.z - goal->z;
        const float x = origin.x - goal->x;
        const float y = origin.y - goal->y;
        return z * z > (y * y + x * x) * 0.25f;
    }
    return false;
}
