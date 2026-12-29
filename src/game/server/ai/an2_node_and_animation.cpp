// Server AI get navigation target node and select animation reset schedule.
#include "tier0/platform.h"

namespace
{
struct Node
{
    byte pad[0x4c];
};
struct Tile
{
    byte base[0x58];
    Node* nodes;
    byte pad[0x20];
};
struct NavMesh
{
    byte base[16];
    Tile* tiles;
    byte pad[0x84 - 0x18];
    unsigned tileBits;
    unsigned nodeBits;
};
struct NavigationQuery
{
    byte base[0x30];
    NavMesh* mesh;
};
struct Navigator
{
    byte base[0x18];
    unsigned mode;
};
struct NPC
{
    byte base[0x5b8];
    float animationRate;
    byte animationState[0xdc0 - 0x5bc];
    bool holdAnimation;
    byte pad[0x5a38 - 0xdc1];
    unsigned conditions;
    byte scheduleState[0x5a6c - 0x5a3c];
    int state;
    byte navState[0x5c28 - 0x5a70];
    Navigator* navigator;
    byte queryState[8];
    NavigationQuery* query;
    byte targetState[0x5fd8 - 0x5c40];
    unsigned target;
};
}
extern "C" void UpdateAnimation_140BCF0E0(NPC*, int);

// @decomp va=0x140ec09f0 symbol=GetNavigationTargetNode status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Node* GetNavigationTargetNode(NPC* self)
{
    const unsigned target = self->target;
    if (target)
    {
        const NavMesh* mesh = self->query->mesh;
        if (mesh && ((1u << self->navigator->mode) & 0xe1))
        {
            const unsigned nodeBits = mesh->nodeBits;
            const u64 tile = (u64{target} >> static_cast<byte>(nodeBits)) & ((1u << mesh->tileBits) - 1);
            const u64 node = u64{target} & ((1u << nodeBits) - 1);
            return &mesh->tiles[tile].nodes[node];
        }
    }
    return nullptr;
}

// @decomp va=0x140ed6770 symbol=SelectAnimationResetSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectAnimationResetSchedule(NPC* self)
{
    if (!(static_cast<byte>(self->conditions >> 26) & 1))
        return 0;
    const int state = self->state;
    if (state == 7 || (state == 6 && self->holdAnimation) || state == 4)
        return 0;

    self->animationRate = 1.0f;
    UpdateAnimation_140BCF0E0(self, 0);
    return 75;
}
