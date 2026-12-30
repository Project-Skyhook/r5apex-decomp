#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct NPC
{
    byte pad[0x5a38];
    u32 conditions;
    byte beforeTask[0x5f30 - 0x5a3c];
    void* task;
    int state;
    byte beforeTime[0x10];
    float start;
    float end;
};
extern "C" void FinishTask_140EFD7E0(void*, float);
}

// @decomp va=0x140ec0780 symbol=ClearTask_140EC0780 status=cleaned subsys=ai_and_nav
extern "C" void ClearTask_140EC0780(NPC* self)
{
    void* old = self->task;
    self->task = nullptr;
    FinishTask_140EFD7E0(old, 0.0f);
    self->state = 0;
    self->start = 0;
    self->end = 0;
    _ReadWriteBarrier();
    self->conditions &= ~0x10u;
}
