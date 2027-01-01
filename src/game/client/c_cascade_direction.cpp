// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/server/angle_vectors.h"

namespace
{
struct CascadeLight
{
    byte reserved[0xa0c];
    Vector direction;
    byte reserved2[0xa2e - 0xa18];
    bool dirty;
};
}

// @decomp va=0x1406335e0 symbol=SetCascadeDirection_1406335E0 status=cleaned name=SetCascadeDirection subsys=client_entities
extern "C" DECOMP_NOINLINE void SetCascadeDirection_1406335E0(CascadeLight* light, float pitch, float yaw)
{
    Vector angles{pitch, yaw, 0.0f};
    Vector direction;
    AngleVectors_14042C150(angles, direction);
    light->direction.x = direction.x;
    light->direction.y = direction.y;
    light->direction.z = direction.z;
    light->dirty = true;
}
