// Server CBaseAnimatingOverlay gesture addition and restart helpers.
// @decomp-flags /d2SSAOptimizer-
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
extern "C" int CreateLayer_140CCE580(u8*, int, int);
extern "C" int FindGesture_140CCEBD0(u8*, int);
extern "C" void AddGesture_140CCE310(u8*, int, bool, int);
extern "C" void SetCycle_140B43930(u8*, int, float);
extern "C" u8* g_debug_1423A56B8;
}
using namespace ServerOverlay;

// @decomp va=0x140cce1b0 symbol=AddGestureSequence_140CCE1B0 status=cleaned name=AddGestureSequence subsys=server_and_world
extern "C" DECOMP_NOINLINE int AddGestureSequence_140CCE1B0(u8* entity, int sequence, bool autoKill, int priority)
{
    int layer = CreateLayer_140CCE580(entity, sequence, priority);
    if (layer >= 0 && layer < *reinterpret_cast<int*>(entity + 0x11f0) && (entity + 0x13b5)[layer])
    {
        Layer* layers = reinterpret_cast<Layer*>(entity + 0x11f8);
        if (autoKill)
        {
            int index = layer == -1 ? 0 : layer;
            NetworkStateChanged(entity);
            layers[index].state |= 2;
        }
        else
        {
            int index = layer == -1 ? 0 : layer;
            NetworkStateChanged(entity);
            layers[index].state &= ~2;
        }
    }
    return layer;
}

// @decomp va=0x140ccec50 symbol=RestartGesture_140CCEC50 status=cleaned name=RestartGesture subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestartGesture_140CCEC50(u8* entity, int activity, bool, bool, int priority)
{
    int layer = FindGesture_140CCEBD0(entity, activity);
    if (layer == -1)
        return AddGesture_140CCE310(entity, activity, true, priority);
    if (*reinterpret_cast<int*>(g_debug_1423A56B8 + 0x6c))
    {
        using Update = void (*)(u8*);
        (*reinterpret_cast<Update**>(entity))[0x230 / 8](entity);
    }
    SetCycle_140B43930(entity, layer, 0.0f);
    NetworkStateChanged(entity);
    reinterpret_cast<Layer*>(entity + 0x11f8)[layer].high = 0;
}
