#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Model
{
    unsigned short encodedType;
};
struct Shape;
struct Object
{
    struct Methods
    {
        void* reserved[0x100 / 8];
        unsigned (*GetFlags)(Object*);
        void (*SetFlags)(Object*, unsigned);
    }* methods;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        Model* (*GetModel)(ModelInfo*, int);
        void* pad10[3];
        Model* (*GetCollisionModel)(ModelInfo*, int);
        void* pad30;
        Shape* (*GetShape)(ModelInfo*, int);
        void* pad40[4];
        int (*Classify)(ModelInfo*, Model*);
        void* pad68[17];
        unsigned (*GetPhysicsFlags)(ModelInfo*, int);
    }* methods;
};
struct SurfaceProperties
{
    struct Methods
    {
        void* reserved[3];
        int (*Lookup)(SurfaceProperties*, const char*);
    }* methods;
};
struct Registry
{
    struct Methods
    {
        void* reserved[3];
        void (*Add)(Registry*, Object*, int);
    }* methods;
};
struct Parameters
{
    byte pad[0x400];
    char surface[0x20c];
    int index;
    byte pad610[8];
    byte properties[0x40];
};

static_assert(sizeof(Parameters) == 0x658, "Physics parameter layout");

extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" SurfaceProperties* g_SurfaceProperties_14171F278;
extern "C" Registry g_PhysicsRegistry_142392EE8;
extern "C" bool LoadParameters_140BD5E70(Parameters*, void*, Model*, int);
extern "C" Object* PhysicsCreateObject_140F63D30(Shape*, int, int, const void*, const void*, void*);
}

// @decomp va=0x140bd60b0 symbol=CreatePhysics_140BD60B0 status=matched name=CreatePhysics subsys=particles
extern "C" DECOMP_NOINLINE Object* CreatePhysics_140BD60B0(void* entity, int modelIndex, const void* origin, const void* angles, Parameters* parameters)
{
    Model* model = g_ModelInfo_14D4EC360->methods->GetCollisionModel(g_ModelInfo_14D4EC360, modelIndex);
    if (!model || !(model->encodedType & 0x7fff))
        return nullptr;
    Shape* shape = g_ModelInfo_14D4EC360->methods->GetShape(g_ModelInfo_14D4EC360, modelIndex);
    if (!shape)
        return nullptr;
    int surface = -1;
    Parameters fallback;
    if (!parameters)
    {
        parameters = &fallback;
        if (!LoadParameters_140BD5E70(parameters, entity, model, surface))
            return nullptr;
    }
    if (parameters->surface[0])
        surface = g_SurfaceProperties_14171F278->methods->Lookup(g_SurfaceProperties_14171F278, parameters->surface);
    Object* object = PhysicsCreateObject_140F63D30(shape, parameters->index, surface, origin, angles, parameters->properties);
    if (object)
    {
        ModelInfo::Methods* methods = g_ModelInfo_14D4EC360->methods;
        Model* mainModel = methods->GetModel(g_ModelInfo_14D4EC360, modelIndex);
        if (methods->Classify(g_ModelInfo_14D4EC360, mainModel) == 1)
        {
            unsigned flags = g_ModelInfo_14D4EC360->methods->GetPhysicsFlags(g_ModelInfo_14D4EC360, modelIndex);
            if (static_cast<byte>(flags) & 0x30)
                flags |= 1;
            if (flags != object->methods->GetFlags(object) && flags)
                object->methods->SetFlags(object, flags);
        }
        g_PhysicsRegistry_142392EE8.methods->Add(&g_PhysicsRegistry_142392EE8, object, modelIndex);
    }
    return object;
}




