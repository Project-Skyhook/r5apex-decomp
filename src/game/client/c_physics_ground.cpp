#include "game/client/entity_root_parent.h"

namespace
{
struct Entity
{
    void** methods;
    byte pad[0x118 - 8];
    u32 parent;
    byte pad11c[0x452 - 0x11c];
    u8 attachment[2];
    byte pad454[0x520 - 0x454];
    bool clientOnly;
    byte pad521[0x778 - 0x521];
    void* physics;
};
extern "C" void SetParent_14061AE90(Entity*, Entity*, int, int);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140a871a0 symbol=Client_AttachBodyToGround_140A871A0 status=cleaned name=Client_AttachBodyToGround subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Client_AttachBodyToGround_140A871A0(Entity* self, Entity* ground)
{
    using Query = void* (*)(Entity*);
    using Wake = void (*)(void*);
    if (ground && reinterpret_cast<Query>(ground->methods[0x548 / 8])(ground))
    {
        void* obj = self->physics;
        if (obj)
            (*reinterpret_cast<Wake**>(obj))[23](obj);
        return;
    }
    Entity* current = ground;
    do
    {
        if (current == self)
            return;
        u32 handle = current->parent;
        if (handle == ~0u)
            break;
        current = reinterpret_cast<Entity*>(ResolveClientHandle(handle));
    } while (current);

    using IsLocal = bool (*)(Entity*);
    using Changed = void (*)(Entity*);
    bool local = false;
    if (!self)
        Warning_1408DDB70("IsClientOnly called on a null entity.\n");
    else
        local = self->clientOnly;
    if (!local && !reinterpret_cast<IsLocal>(self->methods[0x3c0 / 8])(self))
    {
        Warning_1408DDB70("You cannot change the parent of a server entity in client script");
        return;
    }
    self->attachment[0] = 0;
    self->attachment[1] = 0;
    SetParent_14061AE90(self, ground, 0, 0);
    reinterpret_cast<Changed>(self->methods[0x328 / 8])(self);
}
