#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct Entity;
struct Methods
{
    void* reserved[0x88 / 8];
    bool (*Contains)(Entity*, const Vector*);
    void* pad90[(0x2e8 - 0x90) / 8];
    bool (*IsPlayer)(Entity*);
    void* pad2f0[(0x898 - 0x2f0) / 8];
    void (*Notify)(Entity*, Entity*, int);
};
struct Entity
{
    Methods* methods;
    byte base[0x230 - 8];
    u32 flags;
    byte gap[0x3dc - 0x234];
    Vector position;
};
extern "C" void UpdatePosition_140D00F10(Entity*);
}

// @decomp va=0x140d52480 symbol=CheckEntityPosition_140D52480 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CheckEntityPosition_140D52480(Entity* self, Entity* other)
{
    if (!other)
        return true;
    if (!other->methods->IsPlayer(other))
        return true;
    if (static_cast<byte>(other->flags >> 12) & 1)
        UpdatePosition_140D00F10(other);
    const bool result = self->methods->Contains(self, &other->position);
    if (!result)
        self->methods->Notify(self, other, 0);
    return result;
}
