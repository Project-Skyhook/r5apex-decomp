// Server is locked by master and send proxy team player.
#include <intrin.h>
#include "tier0/platform.h"

namespace EntityActions
{
struct Entity;
struct Methods
{
    void* reserved[0x7b8 / 8];
    void (*Changed)(Entity*, int*);
};
struct Entity
{
    Methods* methods;
    char pad[0x50];
    short index;
    char extra[0x432];
    int health;
};
struct Toggle
{
    char pad[0xb60];
    unsigned activator;
    char more[0x24];
    const char* master;
};
struct Team { char pad[0xb30]; Entity** players; };
struct Slot { Entity* entity; unsigned serial; char pad[36]; };
extern Slot slots_14241F1A8[];
extern bool IsMasterTriggered_140E38EB0(const char*, Entity*);
}
using namespace EntityActions;

// @decomp va=0x140e10970 symbol=IsLockedByMaster_140E10970 status=cleaned name=IsLockedByMaster subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsLockedByMaster_140E10970(Toggle* self)
{
    if (self->master)
    {
        _ReadWriteBarrier();
        unsigned handle = self->activator;
        Entity* activator;
        if (handle != ~0u && slots_14241F1A8[u16(handle)].serial == handle >> 16)
            activator = slots_14241F1A8[u16(handle)].entity;
        else
            activator = nullptr;
        if (!IsMasterTriggered_140E38EB0(self->master, activator))
            return true;
    }
    return false;
}

// @decomp va=0x140e12050 symbol=SendProxyTeamPlayer_140E12050 status=cleaned name=SendProxyTeamPlayer subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendProxyTeamPlayer_140E12050(void*, void*, Team* team, int* result, int i)
{
    short index = team->players[i]->index;
    *result = index != -1 ? index : 0;
}
