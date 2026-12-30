#include "tier0/platform.h"

namespace
{
struct PanelOffsetVtbl
{
    u8 m_pad00[0x3B8];
    void (*SetOffset)(void* self, u16 id, float value);
};

struct PanelOffset
{
    PanelOffsetVtbl* vtbl;
};

extern "C" void Panel_GetSizes_140755750(void*, void*, float*, float*);
}

// @decomp va=0x140755d90 symbol=Panel_ApplyHalfOffset_140755D90 status=cleaned name=Panel_ApplyHalfOffset subsys=client_entities
extern "C" DECOMP_NOINLINE void Panel_ApplyHalfOffset_140755D90(PanelOffset* self, u16 idA, u16 idB, void* ctx, void* arg)
{
    float second;
    {
        float x, y;
        Panel_GetSizes_140755750(ctx, arg, &x, &y);
        self->vtbl->SetOffset(self, idA, x * 0.5f);
        second = -0.5f * y;
    }
    self->vtbl->SetOffset(self, idB, second);
}
