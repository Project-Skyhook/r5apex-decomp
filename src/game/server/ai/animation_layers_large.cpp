// Server AI animation layer update helper.
#include "game/server/animation_layer.h"
#include "tier0/pointer_bits.h"

namespace AILayers
{
using ServerOverlay::Layer;
struct NPC
{
    char pad[0x58];
    short index;
    char pad2[0x11f0 - 0x5a];
    int count;
    int pad3;
    Layer layers[10];
    char pad4[12];
    int activity[10];
};
}
using namespace AILayers;

// @decomp va=0x140eb9c10 symbol=AI_UpdateAnimationLayers_140EB9C10 status=cleaned name=AI_UpdateAnimationLayers subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_UpdateAnimationLayers_140EB9C10(NPC* self)
{
    NPC* actor = PointerOps::ThroughSimd(self);
    for (int i = 0; i < actor->count; ++i)
    {
        if (self->activity[i] == -1)
            continue;
        Layer* layers = actor->layers;
        int slot = i != -1 ? i : 0;
        ServerOverlay::NetworkStateChanged(reinterpret_cast<u8*>(actor));
        ServerOverlay::InitLayer_140B424B0(&layers[slot], i, reinterpret_cast<u8*>(actor));
    }
}
