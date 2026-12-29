// Server script getters for entity collision mins and maxs.
#include "game/shared/script_vector_getters.h"

using namespace ScriptVector;

extern "C" void GetBounds_140B74A20(u8*, Position*, Position*);

// @decomp va=0x140d1b0b0 symbol=SQ_CollisionMaxs_140D1B0B0 status=cleaned name=SQ_CollisionMaxs subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CollisionMaxs_140D1B0B0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position point;
    Value result;
    Position& other = reinterpret_cast<Position&>(result);
    GetBounds_140B74A20(static_cast<u8*>(entity) + 0x328, &other, &point);
    VectorValue& vector = reinterpret_cast<VectorValue&>(result);
    vector.type = 0x40000;
    vector.x = point.x;
    vector.y = point.y;
    vector.z = point.z;
    return Push(vm, result);
}

// @decomp va=0x140d1b180 symbol=SQ_CollisionMins_140D1B180 status=cleaned name=SQ_CollisionMins subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CollisionMins_140D1B180(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position point;
    Value result;
    Position& other = reinterpret_cast<Position&>(result);
    GetBounds_140B74A20(static_cast<u8*>(entity) + 0x328, &point, &other);
    VectorValue& vector = reinterpret_cast<VectorValue&>(result);
    vector.type = 0x40000;
    vector.x = point.x;
    vector.y = point.y;
    vector.z = point.z;
    return Push(vm, result);
}
