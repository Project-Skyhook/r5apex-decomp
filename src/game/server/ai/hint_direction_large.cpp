// Server AI hint direction query helper.
#include "tier0/platform.h"

namespace AIHintDirection
{
struct Entity;
struct Entry { Entity* ptr; unsigned serial; byte pad[36]; };
extern Entry entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = entries_14241F1A8[static_cast<unsigned short>(value)];
        return entry.serial == (value >> 16) ? entry.ptr : nullptr;
    }
};
struct Vector { float x, y, z; };
struct Matrix
{
    float m[3][4];
    Vector rotate(const Vector& v) const
    {
        return {
            v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0],
            v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1],
            v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2]
        };
    }
};
struct Entity
{
    byte pad[0x1470];
    Matrix frame;
};
struct Hint
{
    byte pad[0xb60];
    Handle parent;
    byte pad2[0x14];
    Vector direction;
};
}
using namespace AIHintDirection;

// @decomp va=0x140efd320 symbol=AI_HintDirection_140EFD320 status=cleaned name=AI_HintDirection subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* AI_HintDirection_140EFD320(Hint* self, Vector* output)
{
    *output = self->direction;
    if (self->parent.get())
    {
        Vector result = self->parent.get()->frame.rotate(*output);
        output->x = result.x;
        output->y = result.y;
        output->z = result.z;
    }
    return output;
}
