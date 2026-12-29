// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine vgui: CSystem::RunFrame implementation.
#include "tier0/platform.h"
#include <stdlib.h>

namespace
{
struct System
{
    struct Methods
    {
        void* reserved[5];
        double (*GetTime)(System*);
        int (*GetTimeMillis)(System*);
    }* methods;
    bool trackCursor;
    byte fields[0x17];
    double activityTime;
    int lastX;
    int lastY;
    double frameTime;
};
struct Input
{
    struct Methods
    {
        void* reserved[8];
        void (*GetCursorPosition)(Input*, int*, int*);
    }* methods;
};
extern "C" Input g_Input_1641E58D0;
}

// @decomp va=0x140511be0 symbol=RunSystemFrame_140511BE0 status=cleaned name=CSystem::RunFrame subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RunSystemFrame_140511BE0(System* self)
{
    self->frameTime = self->methods->GetTime(self);
    if (self->trackCursor)
    {
        int x, y;
        g_Input_1641E58D0.methods->GetCursorPosition(&g_Input_1641E58D0, &x, &y);
        if (abs(x - self->lastY - self->lastX + y) > 50)
        {
            const double time = self->methods->GetTimeMillis(self);
            self->lastX = x;
            self->lastY = y;
            self->activityTime = time / 1000.0;
        }
    }
}
