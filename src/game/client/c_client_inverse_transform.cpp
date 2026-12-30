#include "mathlib/vector.h"

namespace
{
struct Transform
{
    float m[3][4];
};
extern "C" Transform* GetTransform_1407EF950(void*, Transform*);
extern "C" bool IsRotated_1407F16F0(void*);
}

// @decomp va=0x1407b9e10 symbol=ClientInverseRotate_1407B9E10 status=cleaned name=ClientInverseRotate subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* ClientInverseRotate_1407B9E10(u8* self, const Vector* input, Vector* out)
{
    if (!IsRotated_1407F16F0(self))
    {
        out->x = input->x;
        out->y = input->y;
        out->z = input->z;
    }
    else
    {
        Transform matrix;
        auto& m = GetTransform_1407EF950(self, &matrix)->m;
        out->x = m[0][0] * input->x + m[1][0] * input->y + m[2][0] * input->z;
        out->y = m[0][1] * input->x + m[1][1] * input->y + m[2][1] * input->z;
        out->z = m[0][2] * input->x + m[1][2] * input->y + m[2][2] * input->z;
    }
    return out;
}
