// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
constexpr int MaxAnimationLayers = 9;

struct NetworkOverlayFrame
{
    byte reserved[8];
    u8 active[MaxAnimationLayers];
    byte reservedAfterActive[3];
    float startTime[MaxAnimationLayers];
    float startCycle[MaxAnimationLayers];
    float playbackRate[MaxAnimationLayers];
    int modelIndex[MaxAnimationLayers];
    int sequence[MaxAnimationLayers];
    float weight[MaxAnimationLayers];
    int order[MaxAnimationLayers];
    float animationTime[MaxAnimationLayers];
    float fadeInDuration[MaxAnimationLayers];
    float fadeOutDuration[MaxAnimationLayers];
};

struct NetworkAnimationBase
{
    byte reserved[0x14];
    bool paused;
};

struct NetworkAnimationFrame
{
    byte reserved[0x80];
    NetworkAnimationBase* base;
    NetworkOverlayFrame* overlay;
};

struct ClientAnimatingOverlay;
struct LayerProxy
{
    u64 reserved;
    ClientAnimatingOverlay* owner;
    int index;
};

struct ModelInterface
{
    struct Methods
    {
        void* reserved[11];
        void* (*GetModel)(ModelInterface*);
    }* methods;
};

struct ClientAnimatingOverlay
{
    struct Methods
    {
        void* reserved[0x4b8 / 8];
        bool (*UsesExtendedLayers)(ClientAnimatingOverlay*);
    }* methods;
    byte reserved[8];
    ModelInterface modelInterface;
    byte reserved18[0xd8 - 0x18];
    NetworkAnimationFrame* previousPacket;
    NetworkAnimationFrame* currentPacket;
    byte reservedE8[0x7c8 - 0xe8];
    float animationTime;
    byte reserved7CC[0xee8 - 0x7cc];
    bool suppressInvalidation;
    byte reservedEE9[0xff0 - 0xee9];
    bool skipUnchangedSequences;
    byte reservedFF1[0x10e0 - 0xff1];
    void* studioHeader;
    byte reserved10E8[0x1308 - 0x10e8];
    LayerProxy overlays[MaxAnimationLayers];
    byte reserved13E0[0x1424 - 0x13e0];
    u8 active[MaxAnimationLayers];
    byte reservedAfterActive[3];
    float startTime[MaxAnimationLayers];
    float startCycle[MaxAnimationLayers];
    float playbackRate[MaxAnimationLayers];
    int modelIndex[MaxAnimationLayers];
    int sequence[MaxAnimationLayers];
    float weight[MaxAnimationLayers];
    int order[MaxAnimationLayers];
    float layerAnimationTime[MaxAnimationLayers];
    float fadeInDuration[MaxAnimationLayers];
    float fadeOutDuration[MaxAnimationLayers];
    float cycle[MaxAnimationLayers];
};

static_assert(sizeof(LayerProxy) == 0x18, "Layer proxy layout");
static_assert(offsetof(NetworkOverlayFrame, sequence) == 0xa4, "Network overlay layout");
static_assert(offsetof(ClientAnimatingOverlay, overlays) == 0x1308, "Overlay proxy array layout");
static_assert(offsetof(ClientAnimatingOverlay, cycle) == 0x1598, "Client overlay frame layout");

extern "C" void UpdateBaseAnimation_1405F65F0(ClientAnimatingOverlay*);
extern "C" void LockStudioHeader_1407CA870(ClientAnimatingOverlay*);
extern "C" void SetOverlaySequence_1407C0F60(ClientAnimatingOverlay*, int, int);
extern "C" void SetOverlayPlaybackRate_1407C1120(ClientAnimatingOverlay*, int, float);
extern "C" float EvaluateAnimationCycle_1407CA060(ClientAnimatingOverlay*, float, float, float, float, int, bool);
extern "C" void SetOverlayWeight_1407BFCF0(LayerProxy*, float);
extern "C" void InvalidateAnimation_1407D7E40(ClientAnimatingOverlay*, int);

static FORCEINLINE void CopyOverlayFloat(LayerProxy& proxy, float (ClientAnimatingOverlay::*field)[MaxAnimationLayers], float value)
{
    auto* owner = proxy.owner;
    float& current = (owner->*field)[proxy.index];
    if (current != value)
    {
        current = value;
        owner = proxy.owner;
        if (!owner->suppressInvalidation)
            InvalidateAnimation_1407D7E40(owner, 8);
    }
}
}

// @decomp va=0x140601640 symbol=ApplyNetworkAnimationOverlays_140601640 status=cleaned name=ApplyNetworkAnimationOverlays subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyNetworkAnimationOverlays_140601640(ClientAnimatingOverlay* self)
{
    UpdateBaseAnimation_1405F65F0(self);
    if (!self->studioHeader)
    {
        ModelInterface* model = &self->modelInterface;
        if (model->methods->GetModel(model))
            LockStudioHeader_1407CA870(self);
        if (!self->studioHeader)
            return;
    }

    const int layerCount = self->methods->UsesExtendedLayers(self) ? MaxAnimationLayers : 2;
    for (int i = 0; i < layerCount; ++i)
    {
        const u8 active = self->currentPacket->overlay->active[i];
        if (self->active[i] != active)
        {
            self->active[i] = active;
            if (!self->suppressInvalidation)
                InvalidateAnimation_1407D7E40(self, 8);
        }
        if (!self->active[i])
            continue;

        if (self->skipUnchangedSequences &&
            self->previousPacket->overlay->sequence[i] == self->currentPacket->overlay->sequence[i])
            continue;

        const int sequence = self->currentPacket->overlay->sequence[i];
        SetOverlaySequence_1407C0F60(self, i, sequence);

        const float playbackRate = self->currentPacket->overlay->playbackRate[i];
        SetOverlayPlaybackRate_1407C1120(self, i, playbackRate);

        const auto* packet = self->currentPacket;
        const float startCycle = packet->overlay->startCycle[i];
        const float startTime = packet->overlay->startTime[i];
        self->cycle[i] = EvaluateAnimationCycle_1407CA060(
            self, self->animationTime, startCycle, startTime, playbackRate, sequence, packet->base->paused);
        LayerProxy& proxy = self->overlays[i];
        self->startTime[i] = startTime;
        self->startCycle[i] = startCycle;

        const float weight = self->currentPacket->overlay->weight[i];
        if (proxy.owner->weight[proxy.index] != weight)
            SetOverlayWeight_1407BFCF0(&self->overlays[i], weight);

        const auto* orderPacket = self->currentPacket;
        const int orderIndex = proxy.index;
        auto* owner = proxy.owner;
        _ReadBarrier();
        const int networkOrder = orderPacket->overlay->order[i];
        const int order = _mm_cvttss_si32(_mm_set_ss(static_cast<float>(networkOrder)));
        const int oldOrder = owner->order[orderIndex];
        if (oldOrder != order)
        {
            owner->order[orderIndex] = order;
            if (oldOrder == MaxAnimationLayers || order == MaxAnimationLayers)
                InvalidateAnimation_1407D7E40(proxy.owner, 0x10);
        }

        const auto* modelPacket = self->currentPacket;
        const int modelLayer = proxy.index;
        owner = proxy.owner;
        const int modelIndex = modelPacket->overlay->modelIndex[i];
        auto& currentModel = owner->modelIndex[modelLayer];
        if (currentModel != modelIndex)
            currentModel = modelIndex;

        CopyOverlayFloat(proxy, &ClientAnimatingOverlay::layerAnimationTime,
            self->currentPacket->overlay->animationTime[i]);
        CopyOverlayFloat(proxy, &ClientAnimatingOverlay::fadeInDuration,
            self->currentPacket->overlay->fadeInDuration[i]);
        CopyOverlayFloat(self->overlays[i], &ClientAnimatingOverlay::fadeOutDuration,
            self->currentPacket->overlay->fadeOutDuration[i]);
    }
}
