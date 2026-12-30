#include <intrin.h>
#include "tier0/platform.h"

namespace PlayerViewOffset
{
struct Player_ViewOffsetEntityData
{
    void* methods;
    int viewOffsetEntityHandle;
    float lerpInDuration;
    float lerpOutDuration;
};
extern "C" void* g_ViewOffsetMethods_1414f1850[];

// @decomp va=0x140bde5d0 symbol=PlayerViewOffsetEntityData_Init status=cleaned name=Player_ViewOffsetEntityData::Player_ViewOffsetEntityData subsys=particles
extern "C" Player_ViewOffsetEntityData* PlayerViewOffsetEntityData_Init(Player_ViewOffsetEntityData* self)
{
    self->methods = g_ViewOffsetMethods_1414f1850;
    _WriteBarrier();
    self->viewOffsetEntityHandle = -1;
    self->lerpInDuration = 0.0f;
    self->lerpOutDuration = 0.0f;
    return self;
}
}
