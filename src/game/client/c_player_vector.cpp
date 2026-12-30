#include "mathlib/vector.h"

namespace { struct Adjustment { bool changed; u8 reserved[7]; }; }

extern "C" float Adjust_1406714B0(float, float, float, bool*);
extern "C" float Normalize_140702090(float);

// @decomp va=0x1406715f0 symbol=AdjustPlayerVector_1406715F0 status=cleaned name=AdjustPlayerVector subsys=client_entities
extern "C" DECOMP_NOINLINE void AdjustPlayerVector_1406715F0(Vector& value, Adjustment adjustment, const Vector& first, const Vector& second)
{
    adjustment.changed = false;
    float x = Adjust_1406714B0(value.x, first.x, second.x, &adjustment.changed);
    value.x = x;
    value.y = Adjust_1406714B0(value.y, first.y, second.y, &adjustment.changed);
    value.z = Adjust_1406714B0(value.z, first.z, second.z, &adjustment.changed);
    if (adjustment.changed)
        value.x = Normalize_140702090(x);
}
