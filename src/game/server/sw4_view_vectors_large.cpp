// Server get view up, get view right, and get view forward.
#include "vscript/script_instance.h"

namespace ScriptView
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct VectorValue { unsigned type; float x, y, z; };
extern void GetAngles_140BE0A20(void*, Vector*);
extern void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);
extern void Forward_14042C150(const Vector&, Vector*);

static FORCEINLINE int PushVector(VM* vm, const Vector& direction)
{
    VectorValue value;
    value.x = direction.x;
    value.y = direction.y;
    value.z = direction.z;
    value.type = 0x40000;
    return Push(vm, reinterpret_cast<const Value&>(value));
}
}
using namespace ScriptView;

// @decomp va=0x140e76420 symbol=GetViewUp_140E76420 status=cleaned name=GetViewUp subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetViewUp_140E76420(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Vector direction;
    {
        Vector angles;
        GetAngles_140BE0A20(receiver, &angles);
        AngleVectors_14042C3A0(angles, nullptr, nullptr, &direction);
    }
    return PushVector(vm, direction);
}

// @decomp va=0x140e76500 symbol=GetViewRight_140E76500 status=cleaned name=GetViewRight subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetViewRight_140E76500(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Vector direction;
    {
        Vector angles;
        GetAngles_140BE0A20(receiver, &angles);
        AngleVectors_14042C3A0(angles, nullptr, &direction, nullptr);
    }
    return PushVector(vm, direction);
}

// @decomp va=0x140e765e0 symbol=GetViewForward_140E765E0 status=cleaned name=GetViewForward subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetViewForward_140E765E0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Vector direction;
    {
        Vector angles;
        GetAngles_140BE0A20(receiver, &angles);
        Forward_14042C150(angles, &direction);
    }
    return PushVector(vm, direction);
}
