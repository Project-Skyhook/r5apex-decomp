// Server CBaseAnimatingOverlay constructor and animation layer setup.
#include "game/server/animation_layer.h"

namespace ServerOverlay
{
extern "C" u8* BaseInit_140CC4A10(u8*);
extern "C" const u8 g_vtable_14150BEC8[];

static FORCEINLINE void Reset(Layer& slot)
{
    slot.active = 0;
    slot.state = 0;
    slot.layerIndex = -1;
    slot.sequence = -1;
    slot.value = 100.0f;
    slot.flags = 0;
    slot.index = -1;
    slot.low = 0;
    slot.high = 0;
    slot.owner = nullptr;
}
}
using namespace ServerOverlay;

// @decomp va=0x140ccdb60 symbol=BaseAnimatingOverlay_Constructor_140CCDB60 status=cleaned name=BaseAnimatingOverlay_Constructor subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* BaseAnimatingOverlay_Constructor_140CCDB60(u8* entity)
{
    BaseInit_140CC4A10(entity);
    *reinterpret_cast<const u8**>(entity) = g_vtable_14150BEC8;
    Layer* layers = reinterpret_cast<Layer*>(entity + 0x11f8);
    for (int i = 0; i < 9; ++i)
        Reset(layers[i]);
    *reinterpret_cast<int*>(entity + 0x11f0) = 2;
    for (int i = 0; i < 9; ++i)
    {
        int index = i != -1 ? i : 0;
        NetworkStateChanged(reinterpret_cast<u8*>(layers) - 0x11f8);
        InitLayer_140B424B0(&layers[index], i, entity);
    }
    return entity;
}
