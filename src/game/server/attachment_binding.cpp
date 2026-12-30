#include "game/server/entity_handle_cast.h"
#include "game/server/entity_slot_handle.h"

namespace
{
struct Binding
{
    byte pad[0xb14];
    ServerHandles::SlotHandle target;
    byte gap[0x50];
    const char* name;
    int index;
};
struct Animating
{
    struct Methods
    {
        void* reserved[0x1b0 / 8];
        int (*Lookup)(Animating*, const char*);
    }* methods;
};

static FORCEINLINE Animating* GetAnimating(Binding* self)
{
    byte* entity = self->target.Resolve();
    using Get = Animating* (*)(byte*);
    return (*reinterpret_cast<Get**>(entity))[0x188 / 8](entity);
}
extern "C" const char empty_141324120[];
}

// @decomp va=0x140e2c0b0 size=277 symbol=ResolveAttachment_140E2C0B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResolveAttachment_140E2C0B0(Binding* self)
{
    if (!ServerHandles::ResolveEntity<byte>(self->target.index))
        return;
    self->index = 0;
    if (self->name && GetAnimating(self))
    {
        Animating* model = GetAnimating(self);
        self->index = model->methods->Lookup(model, self->name ? self->name : empty_141324120);
    }
}
