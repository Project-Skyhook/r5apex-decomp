#include "mathlib/vmatrix.h"

extern "C" void UpdateAbsPosition_14061F810(u8*);

// @decomp va=0x140905070 symbol=GetEntityTop_140905070 status=cleaned name=GetEntityTop subsys=client_entities
extern "C" DECOMP_NOINLINE Vector GetEntityTop_140905070(u8* entity)
{
    using Origin = const Vector* (*)(u8*);
    using Bounds = void (*)(u8*, Vector*, Vector*);
    alignas(16) Vector origin = *(*reinterpret_cast<Origin**>(entity))[8](entity);
    Vector mins, maxs;
    auto* renderable = entity + 0x10;
    (*reinterpret_cast<Bounds**>(renderable))[0x98 / 8](renderable, &mins, &maxs);
    UpdateAbsPosition_14061F810(entity);
    auto& matrix = reinterpret_cast<matrix3x4_t*>(entity + 0x870)->m_flMatVal;
    origin.x += maxs.z * matrix[0][2];
    origin.y += maxs.z * matrix[1][2];
    origin.z += maxs.z * matrix[2][2];
    return origin;
}
