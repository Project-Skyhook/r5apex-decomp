// Server get down vector, read player vector, read server value, and related helpers.
#include "vscript/script_instance.h"

namespace ScriptView
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct VectorValue { unsigned type; float x, y, z; };
extern void Vector_140BF6D60(void*, Vector*, byte*);
extern int Resolve_140C61770(int);
struct Server
{
    struct Methods
    {
        void* slots[142];
        int (*query)(Server*, u16);
        void* reserved[56];
        float (*time)(Server*, int);
    }* methods;
};
extern Server* server_14D4EC388;
extern double Now_140466C00();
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

// @decomp va=0x140e6ab20 symbol=GetDownVector_140E6AB20 status=cleaned name=GetDownVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetDownVector_140E6AB20(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    VectorValue value;
    value.type = 0x40000;
    value.x = value.y = 0;
    value.z = -1;
    return Push(vm, reinterpret_cast<const Value&>(value));
}

// @decomp va=0x140e6bc30 symbol=ReadPlayerVector_140E6BC30 status=cleaned name=ReadPlayerVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int ReadPlayerVector_140E6BC30(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Vector result;
    Vector_140BF6D60(entity, &result, static_cast<byte*>(entity) + 0x5e60);
    return PushVector(vm, result);
}

// @decomp va=0x140e6fdf0 symbol=ReadServerValue_140E6FDF0 status=cleaned name=ReadServerValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int ReadServerValue_140E6FDF0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto index = *reinterpret_cast<u16*>(static_cast<byte*>(receiver) + 0x58);
    Value value;
    value.tag = 0x5000002;
    std::memset(&value.object, 0, sizeof(value.object));
    value.integer = server_14D4EC388->methods->query(server_14D4EC388, index);
    return Push(vm, value);
}

// @decomp va=0x140e76360 symbol=GetInvalidIndex_140E76360 status=cleaned name=GetInvalidIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetInvalidIndex_140E76360(VM* vm)
{
    return GetInt(vm, [](void*) { return -1; });
}

// @decomp va=0x140e6e180 symbol=ReadElapsedTime_140E6E180 status=cleaned name=ReadElapsedTime subsys=server_and_world
extern "C" DECOMP_NOINLINE int ReadElapsedTime_140E6E180(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    short index = *reinterpret_cast<short*>(static_cast<byte*>(receiver) + 0x58);
    Value value;
    value.tag = 0x5000004;
    std::memset(&value.object, 0, sizeof(value.object));
    value.number = float(Now_140466C00() - server_14D4EC388->methods->time(server_14D4EC388, index - 1));
    return Push(vm, value);
}
