// Source Engine engine: CStudioVCollide::deleting_destructor, CStudioPhysicsGeoms::deleting_destructor, and CStudioHWDataRef::DestroyStudioHardwareRef helpers.
#include "tier0/platform.h"

namespace
{
struct PhysicsServices
{
    struct Methods
    {
        void* reserved[14];
        void (*release)(PhysicsServices*, void*);
    }* methods;
};
extern "C" PhysicsServices* g_PhysicsServices_14D40B338;
extern "C" PhysicsServices* g_HardwareServices_14D40B330;
extern "C" void ReleaseGeometries_140A8CBF0(void*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void* g_CollideMethods_141324AD8[];
extern "C" void* g_PhysicsGeometryMethods_141324D30[];
extern "C" void* g_StudioHardwareMethods_141324A60[];
extern "C" void* g_StudioResourceMethods_141324D00[];

struct StudioCollide
{
    void** volatile methods;
    void* reserved;
    byte collision[0x20];
};
struct StudioGeometry
{
    void** volatile methods;
    void* reserved;
    void* geometries;
};
struct StudioHardwareRef
{
    void** volatile methods;
    void* reserved;
    byte storage[0x48];
};
}

// @decomp va=0x1401e3730 symbol=DestroyStudioCollision_1401E3730 status=cleaned name=CStudioVCollide::deleting_destructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* DestroyStudioCollision_1401E3730(StudioCollide* object, unsigned flags)
{
    object->methods = g_CollideMethods_141324AD8;
    g_PhysicsServices_14D40B338->methods->release(g_PhysicsServices_14D40B338, object->collision);
    object->methods = g_StudioResourceMethods_141324D00;
    if (flags & 1)
        SizedDelete_14117FCF0(object, sizeof(*object));
    return object;
}

// @decomp va=0x1401e3790 symbol=DestroyStudioGeometries_1401E3790 status=cleaned name=CStudioPhysicsGeoms::deleting_destructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* DestroyStudioGeometries_1401E3790(StudioGeometry* object, unsigned flags)
{
    object->methods = g_PhysicsGeometryMethods_141324D30;
    ReleaseGeometries_140A8CBF0(object->geometries);
    object->methods = g_StudioResourceMethods_141324D00;
    if (flags & 1)
        SizedDelete_14117FCF0(object, sizeof(*object));
    return object;
}

// @decomp va=0x1401e3930 symbol=DestroyStudioHardwareRef_1401E3930 status=cleaned name=CStudioHWDataRef::DestroyStudioHardwareRef subsys=engine_core
extern "C" DECOMP_NOINLINE void* DestroyStudioHardwareRef_1401E3930(StudioHardwareRef* object, unsigned flags)
{
    object->methods = g_StudioHardwareMethods_141324A60;
    g_HardwareServices_14D40B330->methods->release(g_HardwareServices_14D40B330, object->storage);
    object->methods = g_StudioResourceMethods_141324D00;
    if (flags & 1)
        SizedDelete_14117FCF0(object, sizeof(*object));
    return object;
}

