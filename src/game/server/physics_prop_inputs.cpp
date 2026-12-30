#include "tier0/platform.h"

namespace
{
struct PhysicsObject
{
    struct Methods
    {
        void* pad[0xb8 / 8];
        void (*Wake)(PhysicsObject*);
        void (*Sleep)(PhysicsObject*);
    }* methods;
};

struct PhysicsProp
{
    byte pad[0x78];
    const char* classname;
    byte gap[0x3b8 - 0x80];
    PhysicsObject* physics;
};

extern "C" bool ClassMatches_140CE36B0(const char*, const char*);
extern "C" void EnableMotion_140DFF080(PhysicsProp*);
}

// @decomp va=0x140dff010 size=32 symbol=IsPhysicsOverride_140DFF010 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsPhysicsOverride_140DFF010(PhysicsProp* prop)
{
    const char* expected = "prop_physics_override";
    const char* name = prop->classname;
    if (name == expected)
        return true;
    if (!name)
        return false;
    return ClassMatches_140CE36B0(expected, name);
}

// @decomp va=0x140dff030 size=23 symbol=PhysicsProp_InputWake_140DFF030 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void PhysicsProp_InputWake_140DFF030(PhysicsProp* prop)
{
    if (PhysicsObject* physics = prop->physics)
        physics->methods->Wake(physics);
}

// @decomp va=0x140dff050 size=23 symbol=PhysicsProp_InputSleep_140DFF050 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void PhysicsProp_InputSleep_140DFF050(PhysicsProp* prop)
{
    if (PhysicsObject* physics = prop->physics)
        physics->methods->Sleep(physics);
}

// @decomp va=0x140dff070 size=5 symbol=PhysicsProp_InputEnableMotion_140DFF070 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void PhysicsProp_InputEnableMotion_140DFF070(PhysicsProp* prop)
{
    EnableMotion_140DFF080(prop);
}
