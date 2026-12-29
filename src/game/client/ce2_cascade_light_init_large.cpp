#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: InitLight.
// ---------------------------------------------------------------------------

namespace
{
struct Entity
{
    void* table;
    void* reserved;
    void* interfaces[4];
    byte pad[0x742 - 0x30];
    u16 symbol;
    byte extra[0xa00 - 0x744];
};
extern "C" void InitBase_1406161B0(Entity*);
extern "C" void* g_Table_1413CD498[];
extern "C" void* g_Table_1413DB5A0[];
extern "C" void* g_Table_1413DB010[];
extern "C" void* g_Table_1413CA780[];
extern "C" void* g_Table_1413EA460[];
struct Light : Entity
{
    float direction[3];
    byte pad[12];
    float shadowDirection[3];
    float sunScale, skyScale;
    unsigned flags, color;
    byte gap[0xb38 - 0xa34];
    void *sun, *sky;
};
}

// @decomp va=0x1406333f0 symbol=InitLight_1406333F0 status=cleaned name=InitLight subsys=client_entities
extern "C" DECOMP_NOINLINE Light* InitLight_1406333F0(Light* self)
{
    InitBase_1406161B0(self);
    self->table = g_Table_1413CD498;
    self->interfaces[0] = g_Table_1413DB5A0;
    self->interfaces[1] = g_Table_1413DB010;
    self->interfaces[2] = g_Table_1413CA780;
    self->interfaces[3] = g_Table_1413EA460;
    self->direction[0] = self->direction[1] = 0;
    self->direction[2] = -1;
    _ReadWriteBarrier();
    self->shadowDirection[0] = self->shadowDirection[1] = 0;
    self->shadowDirection[2] = -1;
    self->skyScale = self->sunScale = 1;
    self->flags = 0xff000100;
    _ReadWriteBarrier();
    self->sun = nullptr;
    self->sky = nullptr;
    self->color = 0xffffff;
    return self;
}
