// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: C_PhysPropClientside::vfunc_261 (CreatePhysicsPropClone).
// ---------------------------------------------------------------------------

namespace
{
struct Vec
{
    float x;
    float y;
    float z;
};

struct PhysicsObject
{
    struct Methods
    {
        void* reserved[0x150 / 8];
        void (*SetVelocity)(PhysicsObject*, const Vec*, const Vec*);
    }* methods;
};

struct EntityNetwork
{
    struct Methods
    {
        void* reserved[2];
        void (*Release)(EntityNetwork*);
    }* methods;
};

struct PhysicsProp
{
    void* methods;
    unsigned handle;
    byte reservedBeforeNetwork[0x18 - 0x0c];
    EntityNetwork network;
    byte reservedBeforeModel[0x30 - 0x20];
    const char* modelName;
    byte reservedBeforeFlags[0x98 - 0x38];
    unsigned entityFlags;
    byte reservedBeforePosition[0x158 - 0x9c];
    Vec position;
    Vec angles;
    byte reservedBeforeRenderingMode[0x3e0 - 0x170];
    int renderingMode;
    byte reservedBeforeSource[0x43c - 0x3e4];
    unsigned source;
    byte reservedBeforeRenderEffect[0x4d8 - 0x440];
    int renderEffect;
    byte reservedBeforeRenderFlag[0x754 - 0x4dc];
    byte renderFlag;
    byte reservedBeforePhysics[0x778 - 0x755];
    PhysicsObject* physics;
    byte reservedBeforeSkin[0xe48 - 0x780];
    unsigned skin;
    byte reservedBeforeCollisionMode[0x1310 - 0xe4c];
    int collisionMode;
    byte reservedBeforePropFlags[0x1320 - 0x1314];
    unsigned propFlags;
    byte reservedBeforeParameters[0x1334 - 0x1324];
    unsigned parameterA;
    unsigned parameterB;
    unsigned parameterC;
};

struct RandomStream
{
    struct Methods
    {
        void* reserved[2];
        float (*Float)(RandomStream*, float, float);
    }* methods;
};

extern "C" RandomStream g_PhysicsRandom_141739BF8;
extern "C" PhysicsProp* AllocatePhysicsProp_1407388A0();
extern "C" const char* GetModelName_1407DBD40(PhysicsProp*);
extern "C" void SetPropTransform_14061F1A0(PhysicsProp*, const Vec*, const Vec*);
extern "C" bool InitializePhysicsProp_140738D30(PhysicsProp*);
extern "C" void SetPropSkin_1405F9DE0(PhysicsProp*, unsigned);
}

// @decomp va=0x1407395e0 symbol=CreatePhysicsPropClone_1407395E0 status=cleaned name=C_PhysPropClientside::vfunc_261 subsys=client_entities
extern "C" DECOMP_NOINLINE void CreatePhysicsPropClone_1407395E0(PhysicsProp* parent, const Vec* velocity)
{
    auto* clone = AllocatePhysicsProp_1407388A0();
    if (!clone)
        return;

    clone->propFlags = parent->propFlags & ~8u;
    clone->parameterA = parent->parameterA;
    clone->parameterB = parent->parameterB;
    clone->parameterC = parent->parameterC;
    clone->modelName = GetModelName_1407DBD40(parent);
    SetPropTransform_14061F1A0(clone, &parent->position, &parent->angles);
    clone->source = parent->handle;
    _ReadWriteBarrier();

    if (!clone->collisionMode)
        clone->collisionMode = 3;
    if (InitializePhysicsProp_140738D30(clone))
    {
        SetPropSkin_1405F9DE0(clone, parent->skin);
        const auto mode = parent->renderingMode;
        clone->renderingMode = mode;
        if (!mode)
        {
            clone->entityFlags &= ~0x800u;
            clone->renderFlag = static_cast<byte>(mode);
            if (clone->renderEffect != mode)
                clone->renderEffect = mode;
        }

        auto* physics = clone->physics;
        if (physics)
        {
            const float fraction = g_PhysicsRandom_141739BF8.methods->Float(
                &g_PhysicsRandom_141739BF8, -0.025f, 0.025f);
            const volatile Vec& original = *velocity;
            const float x = original.x;
            const float y = original.y;
            const float z = original.z;
            const Vec adjusted = {x * fraction + x, y * fraction + y, z * fraction + z};
            physics->methods->SetVelocity(physics, &adjusted, nullptr);
            return;
        }
    }

    clone->network.methods->Release(&clone->network);
}
