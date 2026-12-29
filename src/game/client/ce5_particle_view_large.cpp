// @decomp-flags /fp:precise
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystemQuery::vfunc_50 (UpdateParticleView).
// ---------------------------------------------------------------------------

namespace ParticleQueryView
{
struct Vector
{
    float x, y, z;
};
extern "C" Vector g_Origin_167215060;
static FORCEINLINE void CopyVector(Vector& v, const Vector& src = g_Origin_167215060)
{
    v.x = src.x;
    v.y = src.y;
    v.z = src.z;
}
struct Query
{
    byte data[0x98];
    Vector position, forward, right, up, velocity, view;
};
struct Entity;
struct Methods { void* reserved[151]; bool (*IsPlayer)(Entity*); };
struct Entity
{
    Methods* methods;
    byte data[0x1ebc-8];
    Vector angles;
    byte pad[0x3a92-0x1ec8];
    bool alternate, active;
};
struct Slot { Entity* entity; u32 serial; byte pad[20]; };
extern "C" Slot g_Entities_141F33F58[];

struct Handle
{
    union { u32 value; struct { u16 index, serial; }; };
    FORCEINLINE Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Slot& slot = g_Entities_141F33F58[index];
        return slot.serial == serial ? slot.entity : nullptr;
    }
};
extern "C" Handle g_LocalPlayer_14172E9CC;
extern "C" Vector g_View_164323548;
extern "C" Vector* GetPosition_14086BEA0(Entity*, Vector*);
extern "C" Vector* GetVelocity_140858710(Entity*, Vector*, bool);
extern "C" Vector* GetAngles_140856C10(Entity*, Vector*);
extern "C" void AngleVectors_14042C3A0(Vector*, Vector*, Vector*, Vector*);

// @decomp va=0x14083fa90 symbol=UpdateParticleView_14083FA90 status=cleaned name=C_ParticleSystemQuery::vfunc_50 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateParticleView_14083FA90(Query* q)
{
    Entity* player = g_LocalPlayer_14172E9CC.Get();
    if (player)
    {
        CopyVector(q->view, g_View_164323548);
        Vector temp;
        const int* src = reinterpret_cast<const int*>(GetPosition_14086BEA0(player, &temp));
        int* dst = reinterpret_cast<int*>(&q->position);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        GetVelocity_140858710(player, &temp, true);
        CopyVector(q->velocity, temp);
        if (player->methods->IsPlayer(player) && player->alternate &&
            player->methods->IsPlayer(player) && player->active)
            GetAngles_140856C10(player, &temp);
        else
            temp = player->angles;
        AngleVectors_14042C3A0(&temp, &q->forward, &q->right, &q->up);
    }
    else
    {
        CopyVector(q->position);
        CopyVector(q->forward);
        CopyVector(q->right);
        CopyVector(q->up);
        CopyVector(q->velocity);
        CopyVector(q->view);
    }
}
}
