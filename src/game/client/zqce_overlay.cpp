// Client entities: constructs and wires vtables for a client overlay object.
#include "tier0/platform.h"

namespace
{
using Method = void (*)();

struct AnimationLayer
{
    Method* methods;
    void* owner;
    int sequence;
    unsigned int flags;

};

struct OverlayEntity
{
    Method* methods;
    byte reserved08[8];
    Method* interfaces[4];
    byte reserved30[0x1300 - 0x30];
    int activeLayers;
    AnimationLayer layers[9];
};

extern "C" void* ConstructClient_1405EB5A0(void*);
extern "C" void InitLayer_1407C0AF0(OverlayEntity*, int, OverlayEntity*);
extern "C" bool g_ConstructingOverlay_14D413925;
extern "C" Method g_OverlayVTable_1413DC9F8[];
extern "C" Method g_OverlayVTable_1413D77C0[];
extern "C" Method g_OverlayVTable_1413E38B8[];
extern "C" Method g_OverlayVTable_1413DEF20[];
extern "C" Method g_OverlayVTable_1413DED90[];
extern "C" Method g_LayerVTable_1413CFA38[];

FORCEINLINE void InitializeLayer(AnimationLayer& layer)
{
    layer.methods = g_LayerVTable_1413CFA38;
    layer.owner = nullptr;
    layer.sequence = -1;
    layer.flags = 0;
}
}

// @decomp va=0x1405fcd60 symbol=InitOverlay_1405FCD60 status=cleaned name=InitOverlay subsys=client_entities
extern "C" DECOMP_NOINLINE void* InitOverlay_1405FCD60(void* __restrict storage)
{
    auto* entity = static_cast<OverlayEntity*>(storage);
    ConstructClient_1405EB5A0(entity);
    const bool wasConstructing = g_ConstructingOverlay_14D413925;
    entity->methods = g_OverlayVTable_1413DC9F8;

    entity->interfaces[0] = g_OverlayVTable_1413D77C0;
    g_ConstructingOverlay_14D413925 = true;
    entity->interfaces[1] = g_OverlayVTable_1413E38B8;
    entity->interfaces[2] = g_OverlayVTable_1413DEF20;
    entity->interfaces[3] = g_OverlayVTable_1413DED90;

    InitializeLayer(entity->layers[0]);
    InitializeLayer(entity->layers[1]);
    InitializeLayer(entity->layers[2]);
    InitializeLayer(entity->layers[3]);
    InitializeLayer(entity->layers[4]);
    InitializeLayer(entity->layers[5]);
    InitializeLayer(entity->layers[6]);
    InitializeLayer(entity->layers[7]);
    InitializeLayer(entity->layers[8]);

    entity->activeLayers = 2;
    for (int index = 0; index < 9; ++index)
        InitLayer_1407C0AF0(entity, index, entity);
    g_ConstructingOverlay_14D413925 = wasConstructing;
    return entity;
}

