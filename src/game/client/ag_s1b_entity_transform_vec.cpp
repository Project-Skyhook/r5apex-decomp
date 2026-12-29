// Client entities: entity right/up basis vector helpers from entity angles.
#include "tier0/platform.h"

namespace EntityTransformVec
{
struct Vector3
{
    float x;
    float y;
    float z;
};

struct C_BaseEntityVtbl
{
    u8 m_pad00[0x4B8];
    bool (*IsPlayer)(void* self);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;
    u8 m_pad08[0x1EB4];
    Vector3 m_vecAngles; // +0x1EBC
    u8 m_pad1EC8[0x1BCA];
    bool m_bFlag3A92;    // +0x3A92
    bool m_bFlag3A93;    // +0x3A93
};

extern "C" void Entity_GetAngles_140856C10(C_BaseEntity* self, Vector3* outAngles);
extern "C" void AngleVectors_14042C3A0(const Vector3* angles, Vector3* forward, Vector3* right, Vector3* up);

template<bool WantUp>
static DECOMP_FORCEINLINE Vector3* GetBasisVector(C_BaseEntity* self, Vector3* out)
{
    Vector3 angles;
    if (self && self->vtbl->IsPlayer(self) && self->m_bFlag3A92 &&
        self->vtbl->IsPlayer(self) && self->m_bFlag3A93)
    {
        Entity_GetAngles_140856C10(self, &angles);
    }
    else
    {
        angles = self->m_vecAngles;
    }

    if (WantUp)
        AngleVectors_14042C3A0(&angles, nullptr, nullptr, out);
    else
        AngleVectors_14042C3A0(&angles, nullptr, out, nullptr);
    return out;
}
} // namespace EntityTransformVec

using namespace EntityTransformVec;

// @decomp va=0x140858f00 symbol=Entity_GetRightVector_140858F00 status=cleaned name=C_BaseEntity::GetRightVector_140858F00 subsys=client_entities
extern "C" DECOMP_NOINLINE Vector3* Entity_GetRightVector_140858F00(C_BaseEntity* self, Vector3* out)
{
    return GetBasisVector<false>(self, out);
}

// @decomp va=0x140858f90 symbol=Entity_GetUpVector_140858F90 status=cleaned name=C_BaseEntity::GetUpVector_140858F90 subsys=client_entities
extern "C" DECOMP_NOINLINE Vector3* Entity_GetUpVector_140858F90(C_BaseEntity* self, Vector3* out)
{
    return GetBasisVector<true>(self, out);
}
