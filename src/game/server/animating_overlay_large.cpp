// Server CBaseAnimatingOverlay constructor and animation layer setup.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerOverlay
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}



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
extern "C" u8* BaseInit_140CC4A10(u8*);
extern "C" void InitLayer_140B424B0(Layer*, int, u8*);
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
