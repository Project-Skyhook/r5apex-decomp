// Server animation overlay and player sequence reset helpers.
#include "game/server/animation_layer.h"

namespace ServerOverlay
{
extern "C" void BaseReset_140CC9710(u8*);
extern "C" void LoadModel_140B4F170(u8*);
extern "C" int SelectSequence_140CC53A0(u8*, int);
extern "C" void SetSequence_140B4E7C0(u8*, int);
extern "C" void Update_140B468C0(u8*);
extern "C" void Finish_140CFA4A0(u8*, int, int);

struct ModelInfo
{
    virtual void Unknown() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelInfo* g_models_14D4EC360;

static FORCEINLINE void ResetLayers(u8* entity)
{
    BaseReset_140CC9710(entity);
    for (int i = 0; i < *reinterpret_cast<int*>(entity + 0x11f0); ++i)
    {
        Layer* layers = reinterpret_cast<Layer*>(entity + 0x11f8);
        int index = i != -1 ? i : 0;
        NetworkStateChanged(reinterpret_cast<u8*>(layers) - 0x11f8);
        InitLayer_140B424B0(&layers[index], i, entity);
    }
}
}
using namespace ServerOverlay;

// @decomp va=0x140cce110 symbol=BaseAnimatingOverlay_Reset_140CCE110 status=cleaned name=BaseAnimatingOverlay_Reset subsys=server_and_world
extern "C" DECOMP_NOINLINE void BaseAnimatingOverlay_Reset_140CCE110(u8* entity)
{
    ResetLayers(entity);
}

// @decomp va=0x140dbbf60 symbol=ResetOverlaySequence_140DBBF60 status=cleaned name=CPlayer::ResetOverlaySequence subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetOverlaySequence_140DBBF60(u8* entity)
{
    ResetLayers(entity);
    u8*& header = *reinterpret_cast<u8**>(entity + 0xfd8);
    if (!header && g_models_14D4EC360->GetModel(*reinterpret_cast<short*>(entity + 0xde)))
        LoadModel_140B4F170(entity);
    _ReadWriteBarrier();
    if (header && *reinterpret_cast<void**>(header + 8))
    {
        int sequence = SelectSequence_140CC53A0(entity, 2);
        SetSequence_140B4E7C0(entity, sequence < 0 ? 0 : sequence);
    }
    if (entity[0xdc0])
        Update_140B468C0(entity);
    Finish_140CFA4A0(entity, 2, 0);
}
