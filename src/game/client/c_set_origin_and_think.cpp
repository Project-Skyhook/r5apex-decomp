// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:strict
#include "tier0/platform.h"

namespace
{
struct Vec3 { f32 x, y, z; };
struct ClientEntity
{
    struct Vtbl
    {
        u8 pad00[0x3a0];
        void (*SetNextThink)(ClientEntity*, f32);
    }* vtbl;
    u8 pad08[0x134 - 0x08];
    Vec3 vec134;
    u8 pad140[0xa10 - 0x140];
    Vec3 vecA10;
};

struct ThinkDelay
{
    u8 pad00[0x68];
    f32 delay;
};

struct Globals
{
    u8 pad00[0x10];
    f32 curtime;
};
static_assert(offsetof(ClientEntity, vec134) == 0x134 && offsetof(ClientEntity, vecA10) == 0xa10, "Entity origin offsets");
static_assert(offsetof(ClientEntity::Vtbl, SetNextThink) == 0x3a0, "Client entity think slot");

extern "C" ThinkDelay* g_pThinkDelay_1422C83B8;
extern "C" Globals* g_pGlobals_14171F448;
}

// @decomp va=0x1406de510 symbol=ClientEntity_SetOriginAndThink_1406DE510 status=cleaned name=SetOriginAndThink subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEntity_SetOriginAndThink_1406DE510(ClientEntity* self, const Vec3* pos)
{
    self->vecA10.x = pos->x;
    self->vecA10.y = pos->y;
    self->vecA10.z = pos->z;
    const float x = pos->x;
    const float y = pos->y;
    const float z = pos->z;
    auto* methods = self->vtbl;
    self->vec134.x = x;
    self->vec134.y = y;
    self->vec134.z = z;
    methods->SetNextThink(self, g_pThinkDelay_1422C83B8->delay + g_pGlobals_14171F448->curtime);
}
