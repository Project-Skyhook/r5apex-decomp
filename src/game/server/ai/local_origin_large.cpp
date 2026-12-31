// Server AI local origin query helper.
// @decomp-flags /fp:precise /Os
#include "mathlib/vector.h"

namespace AILocalOrigin
{
static FORCEINLINE void CopyOrigin(Vector& dst, const Vector& src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

struct Entity;
extern void Update_140D00790(Entity*);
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
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0x5a50 - 0x45c];
    Handle reference;
    Vector cached;

    const Vector& position()
    {
        if (static_cast<byte>(flags >> 11) & 1)
            Update_140D00790(this);
        return origin;
    }
};
extern Vector* Local_140C1C150(Vector*, Entity*, const Vector&);
}
using namespace AILocalOrigin;

// @decomp va=0x140e900e0 symbol=AI_LocalOrigin_140E900E0 status=cleaned name=AI_LocalOrigin subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* AI_LocalOrigin_140E900E0(Entity* self, Vector* __restrict output)
{
    const Vector& v = self->position();
    Vector temp;
    if (auto entity = self->reference.get())
        CopyOrigin(self->cached, *Local_140C1C150(&temp, entity, v));
    else
        CopyOrigin(self->cached, v);
    *output = self->cached;
    return output;
}
