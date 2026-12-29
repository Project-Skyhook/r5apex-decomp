// Computes entity forward vector from computed or cached angles.
#include "tier0/platform.h"

namespace EntityForwardVecImpl
{
struct Vector3
{
    float x, y, z;
};

struct C_BaseEntityVtbl
{
    u8 m_pad00[0x4B8];
    bool (*HasCustomAngles)(void* self);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;
    u8 m_pad08[0x1EB4];
    Vector3 m_vecCachedAngles; // +0x1EBC
    u8 m_pad1EC8[0x1BCA];
    u8 m_bFlag3A92;            // +0x3A92
    u8 m_bFlag3A93;            // +0x3A93
};

extern "C" void Entity_ComputeAngles_140856C10(C_BaseEntity* self, Vector3* outAngles);
extern "C" void AngleVectors_14042C150(const Vector3* angles, Vector3* outForward);
} // namespace EntityForwardVecImpl

using namespace EntityForwardVecImpl;

// @decomp va=0x140858e70 symbol=Entity_GetForwardVec_140858E70 status=cleaned name=sub_140858e70 subsys=client_entities
extern "C" DECOMP_NOINLINE Vector3* Entity_GetForwardVec_140858E70(C_BaseEntity* self, Vector3* outForward)
{
    Vector3 angles;
    if (self && self->vtbl->HasCustomAngles(self) && self->m_bFlag3A92 &&
        self->vtbl->HasCustomAngles(self) && self->m_bFlag3A93)
    {
        Entity_ComputeAngles_140856C10(self, &angles);
    }
    else
    {
        angles = self->m_vecCachedAngles;
    }

    AngleVectors_14042C150(&angles, outForward);
    return outForward;
}
