// Server CBaseAnimatingOverlay layer removal helper.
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
extern "C" void InitLayer_140B424B0(Layer*, int, u8*);
extern "C" void SetOrder_140B43B40(u8*, int, int);
extern "C" u8* g_debug_1423A56B8;

static FORCEINLINE int LayerOrder(u8* entity, s64 index)
{
    const Layer& layer = reinterpret_cast<Layer*>(entity + 0x11f8)[index != -1 ? index : 0];
    return reinterpret_cast<int*>(layer.owner + 0x14bc)[layer.layerIndex];
}
}
using namespace ServerOverlay;

// @decomp va=0x140ccee70 symbol=BaseAnimatingOverlay_RemoveLayer_140CCEE70 status=cleaned name=BaseAnimatingOverlay_RemoveLayer subsys=server_and_world
extern "C" DECOMP_NOINLINE void BaseAnimatingOverlay_RemoveLayer_140CCEE70(u8* entity, int layer)
{
    int& count = *reinterpret_cast<int*>(entity + 0x11f0);
    if (layer >= 0 && layer < count && entity[0x13b5 + layer])
    {
        int i = 0;
        if (count > 0)
        {
            s64 k = 0;
            for (; i < count; ++i, ++k)
            {
                if (entity[0x13b5 + k])
                {
                    int order = LayerOrder(entity, k);
                    if (order != 9 && order > LayerOrder(entity, layer))
                        SetOrder_140B43B40(entity, i, order - 1);
                }
            }
        }
        Layer* layers = reinterpret_cast<Layer*>(entity + 0x11f8);
        int index = layer != -1 ? layer : 0;
        NetworkStateChanged(entity);
        InitLayer_140B424B0(&layers[index], layer, entity);
        if (*reinterpret_cast<int*>(g_debug_1423A56B8 + 0x6c))
        {
            using Update = void (*)(u8*);
            (*reinterpret_cast<Update**>(entity))[0x230 / 8](entity);
        }
    }
}
