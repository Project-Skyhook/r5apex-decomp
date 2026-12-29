// @decomp-flags /fp:precise
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GrappleExtractDecal.
// ---------------------------------------------------------------------------

namespace GrappleDecal
{
struct Player;
struct Entity;
struct Vector { float x, y, z; };
struct Methods
{
    void* reserved[134];
    void (*AddDecal)(Entity*, Entity*, Vector*, Vector*, Vector*, u16, int, int, int, Player*, u64);
};
struct Entity { Methods* methods; };
struct Trace
{
    Vector start;
    float pad0;
    Vector end;
    float pad1;
    Vector normal;
    float pad2;
    float fraction;
    byte reserved[0x14];
    byte surface;
    byte pad3;
    u16 flags;
    byte pad4[0x14];
    Entity* hit;
    int group;
    int hitbox;
    byte tail[0x110];
};
struct Grapple
{
    byte header[0x48];
    bool active;
    byte reserved[2];
    bool detached;
    byte data[0x44];
    bool attached;
};
struct Player
{
    byte header[0x197];
    bool local;
    byte reserved[0x2770 - 0x198];
    Grapple grapple;
};
extern "C" bool g_Enable_1423312F8;
extern "C" void GetTrace_1409D10F0(Grapple*, Player*, Trace*);
extern "C" void TraceHeight_1408AF220(Vector*, float, float, Trace*);
extern "C" int DecalIndex_1405B9410(const char*);

static FORCEINLINE void Add(Player* player, Trace& tr)
{
    int decal = DecalIndex_1405B9410("grapple_extract");
    Entity* hit = tr.hit;
    if (hit && !(tr.flags & 0x84) && tr.fraction != 1.f)
        hit->methods->AddDecal(hit, hit, &tr.start, &tr.end, &tr.normal, tr.surface, tr.hitbox, 2, decal, player, 0x400);
}

// @decomp va=0x14086c060 symbol=GrappleExtractDecal_14086C060 status=cleaned name=GrappleExtractDecal subsys=client_entities
extern "C" DECOMP_NOINLINE void GrappleExtractDecal_14086C060(Player* player)
{
    if (player->grapple.detached || !g_Enable_1423312F8 || !player->grapple.attached || !player->grapple.active)
        return;

    Trace tr;
    GetTrace_1409D10F0(&player->grapple, player, &tr);
    if (player->local)
    {
        Trace local;
        TraceHeight_1408AF220(&tr.end, tr.end.z, tr.end.z + 100.f, &local);
        if (local.fraction != 1.f)
            Add(player, local);
    }
    else
        Add(player, tr);
}
}
