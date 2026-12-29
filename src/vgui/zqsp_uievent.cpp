#include "tier0/platform.h"

namespace
{
struct Event
{
    int type, tick;
    int data, data2, data3;
};
struct Surface
{
    byte pad[0x118];
    void* window;
};
struct Input { void** methods; };
extern "C" Input* Input_14D4109E8;
extern "C" Input* System_14D40B350;
extern "C" bool Enabled_14171BC8F;
extern "C" void* Context_14D4109E0;

template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Input* self, Args... args)
{
    using Fn = Ret (*)(Input*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}

static FORCEINLINE bool IsKey(int code)
{
    return (code >= 0 && code <= 107) || (code >= 115 && code <= 308);
}
static FORCEINLINE bool IsMouse(int code)
{
    return code >= 108 && code <= 114;
}
}

// @decomp va=0x14053c6d0 symbol=DispatchUIEvent_14053C6D0 status=cleaned name=DispatchUIEvent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool DispatchUIEvent_14053C6D0(Surface* self, const Event& event)
{
    switch (event.type)
    {
    case 0:
        if (IsKey(event.data2))
            return Call<0x298, bool>(Input_14D4109E8, event.data2);
        if (IsMouse(event.data2))
            return Call<0x278, bool>(Input_14D4109E8, event.data2);
        return false;
    case 1:
        if (IsKey(event.data2))
            return Call<0x2b0, bool>(Input_14D4109E8, event.data2);
        if (IsMouse(event.data2))
            return Call<0x288, bool>(Input_14D4109E8, event.data2);
        return false;
    case 2:
        if (IsMouse(event.data2))
            return Call<0x280, bool>(Input_14D4109E8, event.data2);
        return false;
    case 3:
        if (event.data == 1)
            return Call<0x290, bool>(Input_14D4109E8, event.data3);
        if (event.data == 0)
            return Call<0x270, bool>(Input_14D4109E8, event.data2, event.data3, false);
        if (event.data >= 2)
            return Call<0x2c0, bool>(Input_14D4109E8, event.data - 2, event.data2);
        return false;
    case 102:
        return Call<0x2c8, bool>(Input_14D4109E8, 0, event.data);
    case 203:
        Call<0x2a0, void>(Input_14D4109E8, event.data);
        return true;
    case 202:
        Call<0x2a8, void>(Input_14D4109E8, u16(event.data));
        return true;
    case 201:
        if (!self->window)
            return false;
        if (Enabled_14171BC8F)
            Call<0x60, void>(System_14D40B350, self->window, Context_14D4109E0);
        else
            Call<0x60, void>(System_14D40B350, self->window, static_cast<void*>(nullptr));
        return true;
    case 205:
        Call<0xc8, void>(Input_14D4109E8, s64(event.data));
        return true;
    case 200:
        Call<0x270, bool>(Input_14D4109E8, event.data, event.data2, false);
        return true;
    case 204:
        Call<0x130, void>(Input_14D4109E8);
        return true;
    case 206:
        Call<0x138, void>(Input_14D4109E8);
        return true;
    case 207:
        Call<0x178, void>(Input_14D4109E8);
        return true;
    case 208:
        Call<0x148, void>(Input_14D4109E8);
        return true;
    case 209:
        Call<0x150, void>(Input_14D4109E8);
        return true;
    case 210:
        Call<0x158, void>(Input_14D4109E8);
        return true;
    case 211:
        Call<0x160, void>(Input_14D4109E8);
        return true;
    case 212:
        Call<0x168, void>(Input_14D4109E8);
        return true;
    case 213:
        Call<0x170, void>(Input_14D4109E8);
        return true;
    case 214:
        Call<0x180, void>(Input_14D4109E8);
        return true;
    case 100:
    case 103:
        return true;
    default:
        return false;
    }
}
