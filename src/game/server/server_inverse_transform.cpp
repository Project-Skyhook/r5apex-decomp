#include "mathlib/vector.h"

namespace
{
struct Transform
{
    float m[3][4];
};
extern "C" Transform* GetTransform_140B72D70(void*, Transform*);
extern "C" bool IsRotated_140B75320(void*);
}

// @decomp va=0x140b38220 symbol=ServerInverseRotate_140B38220 status=cleaned name=ServerInverseRotate subsys=particles
extern "C" DECOMP_NOINLINE Vector* ServerInverseRotate_140B38220(u8* self, const Vector* input, Vector* out)
{
    if (!IsRotated_140B75320(self))
    {
        out->x = input->x;
        out->y = input->y;
        out->z = input->z;
    }
    else
    {
        Transform matrix;
        auto& m = GetTransform_140B72D70(self, &matrix)->m;
        out->x = m[0][0] * input->x + m[1][0] * input->y + m[2][0] * input->z;
        out->y = m[0][1] * input->x + m[1][1] * input->y + m[2][1] * input->z;
        out->z = m[0][2] * input->x + m[1][2] * input->y + m[2][2] * input->z;
    }
    return out;
}
