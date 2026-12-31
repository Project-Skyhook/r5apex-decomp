#pragma once

#include "game/server/weapon_clip_network.h"

namespace ServerOverlay
{
struct Layer
{
    u8 active;
    int state;
    int layerIndex, sequence;
    float value;
    int flags;
    int index;
    int low, high;
    int reserved;
    u8* owner;
};
static_assert(sizeof(Layer) == 0x30, "Layer layout");
static_assert(offsetof(Layer, owner) == 0x28, "Layer owner offset");

extern "C" void InitLayer_140B424B0(Layer*, int, u8*);

static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    NetworkScript::MarkNetworkChange(entity + 0x58);
}
}
