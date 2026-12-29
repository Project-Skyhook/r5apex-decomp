// @decomp-flags /fp:strict
// @decomp-remove-flag /fp:fast
// Source Engine particles: entity origin offset helper.
#include "tier0/platform.h"

namespace AgW4nPartB5E7C0
{
struct Vector
{
    f32 x, y, z;
};

struct EntB5E
{
    void** vtbl;
    u8 pad08[0x308 - 0x08];
    u8 moveType308;     // +0x308
    u8 pad309[0x3E8 - 0x309];
    Vector origin3E8;   // +0x3E8
};

extern "C"
{
    extern Vector g_VecOrigin_167215060;
    void SetAbsOrigin_140D026B0(EntB5E* self, const Vector* pos);
}
} // namespace AgW4nPartB5E7C0

using namespace AgW4nPartB5E7C0;

// @decomp va=0x140b5e7c0 size=251 status=cleaned symbol=Ent_OffsetOrigin_140B5E7C0 name=sub_140b5e7c0 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_OffsetOrigin_140B5E7C0(EntB5E* self, const Vector* delta)
{
    if (g_VecOrigin_167215060.x == delta->x &&
        g_VecOrigin_167215060.y == delta->y &&
        g_VecOrigin_167215060.z == delta->z)
        return;

    if (self->moveType308 == 7)
    {
        EntB5E* children[1024];
        s32 count = reinterpret_cast<s32 (*)(EntB5E*, EntB5E**, s32)>(
            self->vtbl[0x5B8 / 8])(self, children, 1024);
        for (s32 i = 0; i < count; ++i)
        {
            EntB5E* c = children[i];
            reinterpret_cast<void (*)(EntB5E*, s32, const Vector*)>(
                c->vtbl[0x150 / 8])(c, 0, delta);
        }
        return;
    }

    Vector newPos;
    f32 dy = delta->y;
    f32 oy = self->origin3E8.y;
    newPos.x = dy + self->origin3E8.x;
    newPos.y = oy + delta->z;
    newPos.z = delta->x + self->origin3E8.z;
    SetAbsOrigin_140D026B0(self, &newPos);
}
