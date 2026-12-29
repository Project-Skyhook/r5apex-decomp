#include "tier0/platform.h"
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

// ---------------------------------------------------------------------------
// Source Engine client entities: SetAmbientRadius, SetAmbientController.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct AmbientEntity
{
    struct Methods
    {
        void* reserved[8];
        const Vector3* (*Origin)(AmbientEntity*);
    }* methods;
    byte reserved08[0xa00 - 8];
    float radius;
    byte reservedA04[0x24];
    unsigned controller;
};

struct ControllerEntity
{
    byte reserved[8];
    unsigned reference;
};

extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1405e2f00 symbol=SetAmbientRadius_1405E2F00 status=cleaned name=SetAmbientRadius subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAmbientRadius_1405E2F00(AmbientEntity* entity, float radius)
{
    if (radius < 0.0f)
        return Warning_1408DDB70("Negative radius set for AmbientGeneric at ( %g %g %g ).\n",
            entity->methods->Origin(entity)->x, entity->methods->Origin(entity)->y, entity->methods->Origin(entity)->z);

    entity->radius = radius;
}

// @decomp va=0x1405e2f90 symbol=SetAmbientController_1405E2F90 status=cleaned name=SetAmbientController subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAmbientController_1405E2F90(AmbientEntity* entity, const ControllerEntity* controller)
{
    if (!controller)
        return Warning_1408DDB70("Invalid entity set as CodeValue controller entity for AmbientGeneric at ( %g %g %g ).\n",
            entity->methods->Origin(entity)->x, entity->methods->Origin(entity)->y, entity->methods->Origin(entity)->z);

    entity->controller = controller->reference;
}


