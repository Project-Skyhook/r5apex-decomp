#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    void** methods;
    byte pad[0x78 - 8];
    const char* classname;
};

struct NetworkProperty
{
    void* methods;
    Entity* entity;
    byte gap[8];
    short edictIndex;
};

struct EdictList
{
    byte pad[0x40];
    u16 flags[65536];
    byte gap[0x3c040 - 0x20040];
    Entity* entities[65536];
};

struct Globals
{
    byte pad[0x78];
    EdictList* edicts;
};

struct Server
{
    void** methods;
};

extern "C" void DevMsg_8ddc70(const char*, ...);
extern "C" Globals* g_pGlobals_14D4EC368;
extern "C" Server* g_engine_14D4EC388;
extern "C" const char g_empty_141324120[];
}

// @decomp va=0x140e06100 size=149 symbol=AttachEdict_140E06100 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool AttachEdict_140E06100(NetworkProperty* self, short index)
{
    if (index == -1)
    {
        using CreateEdict = short (*)(Server*, int);
        Server* server = g_engine_14D4EC388;
        index = reinterpret_cast<CreateEdict>(server->methods[0x98 / 8])(server, -1);
        if (index == -1)
        {
            const char* name = self->entity->classname;
            DevMsg_8ddc70("AttachEdict - CreateEdict failed.", name ? name : g_empty_141324120);
            return false;
        }
    }

    Entity* entity = self->entity;
    _ReadBarrier();
    Globals* globals = g_pGlobals_14D4EC368;
    self->edictIndex = index;
    EdictList* list = globals->edicts;
    list->entities[index] = entity;
    list->flags[index] = entity ? 1 : 0;

    using OnAttach = void (*)(Entity*);
    reinterpret_cast<OnAttach>(entity->methods[0xa8 / 8])(entity);
    return true;
}
