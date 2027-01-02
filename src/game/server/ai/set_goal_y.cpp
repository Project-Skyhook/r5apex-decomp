#include "mathlib/vector.h"

extern "C" void SetGoal_140D02300(void*, const Vector*);

// @decomp va=0x140f04f10 symbol=AI_SetGoalY_140F04F10 status=cleaned subsys=ai_and_nav
extern "C" void AI_SetGoalY_140F04F10(u8* self)
{
    u8* ent = *reinterpret_cast<u8**>(self + 8);
    const float height = *reinterpret_cast<const float*>(self + 0x9c);
    Vector point = *reinterpret_cast<const Vector*>(ent + 0x560);
    point.y = height;

    Vector moved = point;
    SetGoal_140D02300(ent, &moved);
}
