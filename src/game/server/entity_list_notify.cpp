#include "tier0/platform.h"

namespace
{
struct Entity
{
    u8 reserved[0x58];
    short index;
};
struct Listener
{
    virtual void OnCreated(Entity*) = 0;
};
struct ServerList
{
    u8 reserved[0x380058];
    int highest;
    int count;
    int networked;
    int pad;
    Listener** listeners;
    u8 gap[0x10];
    int numListeners;
};
}

// @decomp va=0x140d37a80 size=137 symbol=ServerList_OnAddEntity status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerList_OnAddEntity(ServerList* self, Entity* entity, const u32& handle)
{
    int index = handle == ~0u ? 65535 : int(handle & 65535);
    ++self->count;
    if (index > self->highest)
        self->highest = index;
    if (entity->index != -1)
        ++self->networked;
    for (int i = self->numListeners - 1; i >= 0; --i)
        self->listeners[i]->OnCreated(entity);
}
