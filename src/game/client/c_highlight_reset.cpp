// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace
{
struct Transition
{
    u8 reserved[0x2d0];
    float valueA, valueB;
    float startA, startB;
    float stopA, stopB;
    float invalidateTime;
    byte pad1[4];
    float enterDuration, exitDuration;
    byte pad2[0x30c-0x2f8];
    int previousMode;
    int mode;
    byte pad3[0x320-0x314];
    int cache;
    byte pad4[0x380-0x324];
    bool active;
};
extern "C" void StopTransition_140841DA0(float, float*, float*, float*);
}

// @decomp va=0x140619b30 symbol=ResetHighlight_140619B30 status=cleaned name=ResetHighlight subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetHighlight_140619B30(Transition* self)
{
    self->exitDuration = 0.0f;
    self->invalidateTime = 0.0f;
    self->cache = 0;
    self->previousMode = self->mode = -1;
    StopTransition_140841DA0(0.0f, &self->valueA, &self->startA, &self->stopA);
    self->active = false;
    if (self->invalidateTime > 0.0f)
    {
        self->invalidateTime = 0.0f;
        self->cache = 0;
    }
    StopTransition_140841DA0(0.0f, &self->valueB, &self->startB, &self->stopB);
    self->active = false;
    if (self->invalidateTime > 0.0f)
    {
        self->invalidateTime = 0.0f;
        self->cache = 0;
    }
}
