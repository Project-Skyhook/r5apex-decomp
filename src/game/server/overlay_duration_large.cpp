// Server CBaseAnimatingOverlay layer remaining duration query.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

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
extern "C" void LoadModel_140B4F170(u8*);
extern "C" float Duration_140CC5940(u8*, u8*, int);
struct ModelInfo
{
    virtual void Unknown() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelInfo* g_models_14D4EC360;

static FORCEINLINE u8* Header(u8* entity)
{
    if (!*reinterpret_cast<u64*>(entity + 0xfd8) && g_models_14D4EC360->GetModel(*reinterpret_cast<short*>(entity + 0xde)))
        LoadModel_140B4F170(entity);
    u8* header = *reinterpret_cast<u8**>(entity + 0xfd8);
    return header && *reinterpret_cast<void**>(header + 8) ? header : nullptr;
}

static FORCEINLINE float PlaybackRate(const Layer& layer)
{
    return reinterpret_cast<float*>(layer.owner + 0x1474)[layer.layerIndex];
}
}
using namespace ServerOverlay;

// @decomp va=0x140cce400 symbol=GetLayerRemainingDuration_140CCE400 status=cleaned name=GetLayerRemainingDuration subsys=server_and_world
extern "C" DECOMP_NOINLINE float GetLayerRemainingDuration_140CCE400(u8* entity, int layer)
{
    if (layer < 0 || layer >= *reinterpret_cast<int*>(entity + 0x11f0) || !(entity + 0x13b5)[layer])
        return 0.0f;
    int index = layer != -1 ? layer : 0;
    const Layer& current = reinterpret_cast<Layer*>(entity + 0x11f8)[index];
    if (PlaybackRate(current) == 0.0f)
    {
        int sequence = reinterpret_cast<int*>(entity + 0x13e4)[layer];
        return Duration_140CC5940(entity, Header(entity), sequence);
    }
    float cycle = reinterpret_cast<float*>(entity + 0x1408)[layer];
    int sequence = reinterpret_cast<int*>(entity + 0x13e4)[layer];
    float duration = Duration_140CC5940(entity, Header(entity), sequence);
    return (1.0f - cycle) * duration / PlaybackRate(current);
}
