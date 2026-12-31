#include "tier0/platform.h"

namespace
{
struct Input
{
    struct Methods
    {
        void* reserved[24];
        void (*ReadPosition)(Input*, int*, int*);
        void* reservedC8[51];
        void (*ApplyPosition)(Input*, int, int);
    }* methods;
};
extern "C" Input g_Input_1641E58D0;
extern "C" bool g_Dragging_14D410873;
}

// @decomp va=0x140528490 symbol=RefreshInputPosition_140528490 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RefreshInputPosition_140528490(void* self)
{
    [self]()
    {
        (void)self;
        if (g_Dragging_14D410873)
            return;

        Input* input = &g_Input_1641E58D0;
        int x, y;
        input->methods->ReadPosition(input, &x, &y);
        input->methods->ApplyPosition(input, x, y);
    }();
}
