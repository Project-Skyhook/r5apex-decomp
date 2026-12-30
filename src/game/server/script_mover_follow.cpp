// @decomp-flags /fp:precise /d2SSAOptimizer-
#include <intrin.h>
#include "game/server/entity_handle_cast.h"
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "game/server/entity_handle_lookup.h"

namespace
{
struct Globals
{
    byte pad[0x78];
    short* flags;
};
struct Mover
{
    struct Methods
    {
        void* gap[0x258 / 8];
        Mover* (*AsScriptMover)(Mover*);
    }* methods;
    u32 handle;
    byte pad0C[0x58 - 12];
    short index;
    byte pad5A[0x310 - 0x5a];
    u32 parent;
    byte pad314[0x14dc - 0x314];
    int state;
    byte pad14E0[0x1550 - 0x14e0];
    u32 follow;
    float distance;
    byte pad1558[0x158c - 0x1558];
    int mode;
    byte pad1590[0x15cc - 0x1590];
    bool physics;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void UpdateMovement_140C217E0(Mover*, bool);
extern "C" const char* GetEntityName_140B61E30(Mover*);
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE byte* HasParent(const u32& h)
{
    return ServerHandles::ResolveEntity<byte>(h);
}

static FORCEINLINE void Changed(Mover* self)
{
    short i = self->index;
    if (i != -1)
        _InterlockedOr16(gpGlobals_14D4EC368->flags + i + 32, 0x200);
}
}

// @decomp va=0x140c242f0 size=529 symbol=ScriptMover_Follow status=cleaned subsys=server_and_world
extern "C" void ScriptMover_Follow(Mover* __restrict self, Mover* entity, float distance)
{
    const u32 parent = self->parent;
    if (HasParent(u32(parent)))
        return Warning_1408DDB70("Following another mover while parented is not supported\n");
    if (self->physics)
        return Warning_1408DDB70("This function is not valid with physics-movement script movers.\n");
    if (!entity)
        return Warning_1408DDB70("No entity given.\n");
    Mover* mover = entity->methods->AsScriptMover(entity);
    if (!mover)
        return Warning_1408DDB70("Given entity is not a script_mover.\n");
    if (HasParent(mover->parent))
        return Warning_1408DDB70("Following a mover (%s) that is not parented is not supported\n", GetEntityName_140B61E30(mover));
    volatile float test = distance;
    if ((*reinterpret_cast<volatile u32*>(&test) & 0x7f800000) == 0x7f800000)
        return Warning_1408DDB70("Follow distance is invalid.\n");

    Changed(self);
    self->follow = mover->handle;
    Changed(self);
    self->distance = distance;
    _ReadBarrier();
    Changed(self);
    self->state = 5;
    _ReadBarrier();
    Changed(self);
    self->mode = 4;
    UpdateMovement_140C217E0(self, true);
}
