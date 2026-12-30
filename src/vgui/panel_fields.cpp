#include "tier0/platform.h"

// @decomp va=0x1404a2330 size=8 symbol=Frame_GetClassName status=cleaned
extern "C" DECOMP_NOINLINE const char* Frame_GetClassName()
{
    return "Frame";
}

// @decomp va=0x1404e3580 size=8 symbol=TextEntry_GetScrollBarName status=cleaned
extern "C" DECOMP_NOINLINE const char* TextEntry_GetScrollBarName()
{
    return "ScrollBar";
}

// @decomp va=0x1404bedb0 size=8 symbol=Panel_Field204 status=cleaned
extern "C" DECOMP_NOINLINE void* Panel_Field204(byte* self)
{
    return self + 0x204;
}

// @decomp va=0x1404bedc0 size=8 symbol=Panel_Field20C status=cleaned
extern "C" DECOMP_NOINLINE void* Panel_Field20C(byte* self)
{
    return self + 0x20c;
}

// @decomp va=0x1404bedd0 size=8 symbol=Panel_Field214 status=cleaned
extern "C" DECOMP_NOINLINE void* Panel_Field214(byte* self)
{
    return self + 0x214;
}

// @decomp va=0x1404bede0 size=8 symbol=Panel_Field21C status=cleaned
extern "C" DECOMP_NOINLINE void* Panel_Field21C(byte* self)
{
    return self + 0x21c;
}

// @decomp va=0x1404bedf0 size=8 symbol=Panel_Field224 status=cleaned
extern "C" DECOMP_NOINLINE void* Panel_Field224(byte* self)
{
    return self + 0x224;
}

// @decomp va=0x1404bee00 size=8 symbol=Panel_Field22C status=cleaned
extern "C" DECOMP_NOINLINE void* Panel_Field22C(byte* self)
{
    return self + 0x22c;
}

// @decomp va=0x1404a2340 size=8 symbol=Frame_Field3A0 status=cleaned
extern "C" DECOMP_NOINLINE void* Frame_Field3A0(byte* self)
{
    return self + 0x3a0;
}

// @decomp va=0x1404a2350 size=8 symbol=Frame_Field3A8 status=cleaned
extern "C" DECOMP_NOINLINE void* Frame_Field3A8(byte* self)
{
    return self + 0x3a8;
}

// @decomp va=0x1404e3590 size=8 symbol=TextEntry_Field2A2 status=cleaned
extern "C" DECOMP_NOINLINE void* TextEntry_Field2A2(byte* self)
{
    return self + 0x2a2;
}

// @decomp va=0x1404e35a0 size=8 symbol=TextEntry_Field2A4 status=cleaned
extern "C" DECOMP_NOINLINE void* TextEntry_Field2A4(byte* self)
{
    return self + 0x2a4;
}

// @decomp va=0x1404e6190 size=8 symbol=Panel_Field3A5 status=cleaned
extern "C" DECOMP_NOINLINE void* Panel_Field3A5(byte* self)
{
    return self + 0x3a5;
}

// @decomp va=0x1404e6180 size=7 symbol=Panel_GetValue35C status=cleaned
extern "C" DECOMP_NOINLINE int Panel_GetValue35C(const byte* self)
{
    return *reinterpret_cast<const int*>(self + 0x35c);
}

namespace
{
struct PanelOrder { byte pad[0x18]; float priority; int order; };
}

// @decomp va=0x140527830 size=36 symbol=ComparePanelOrder status=cleaned
extern "C" DECOMP_NOINLINE bool ComparePanelOrder(const PanelOrder* a, const PanelOrder* b)
{
    if (a->priority > b->priority)
        return true;
    if (b->priority > a->priority)
        return false;
    return a->order > b->order;
}
