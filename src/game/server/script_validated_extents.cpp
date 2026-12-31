// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "vscript/script_numeric.h"
#include "tier0/dbg.h"

namespace
{
struct VectorSlot
{
    u32 type;
    float x, y, z;
};

static_assert(sizeof(VectorSlot) == sizeof(ScriptNumeric::Value), "Vector slot size");
}

// @decomp va=0x140cb25c0 size=225 symbol=SQ_GetValidatedExtents status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 SQ_GetValidatedExtents(ScriptNumeric::VM* v, s32, float* out)
{
    const auto* obj = reinterpret_cast<const VectorSlot*>(&v->args[3]);
    float x, y, z;
    if (obj->type == 0x40000u)
    {
        x = obj->x;
        out[0] = x;
        y = obj->y;
        out[1] = y;
        z = obj->z;
        out[2] = z;
    }
    else
    {
        y = out[1];
        x = out[0];
        z = out[2];
    }

    // Keep the squared components grouped for the magnitude test.
    const float magSq = (((x * x)) + (y * y)) + (z * z);
    if (magSq > 9000000.0f)
    {
        DevWarning_8ddb70(
            "Extents magnitude (%f) is too big. Max magnitude is %f",
            static_cast<double>(_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(magSq)))),
            3000.0);
        return 0;
    }

    if (0.0f >= x || 0.0f >= y || 0.0f >= z)
    {
        DevWarning_8ddb70(
            "Extents elements (%f, %f, %f) must all be greater than zero",
            static_cast<double>(x),
            static_cast<double>(y),
            static_cast<double>(z));
        return 0;
    }
    return 1;
}
