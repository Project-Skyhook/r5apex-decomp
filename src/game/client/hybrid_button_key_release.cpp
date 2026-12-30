// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientSmallVguiLeaves
{
bool NotifyImages(u8*, s32, bool);
}

extern "C" int ButtonCode_RemapJoystick(int);
extern "C" void* g_Input_14D40B3B8;

namespace
{
FORCEINLINE bool IsArmed(const u8* self)
{
    u8 flags = self[0x320];
    flags >>= 5;
    _ReadBarrier();
    return (flags & 1) != 0;
}

template<int Slot, class Result, class... Args>
FORCEINLINE Result Call(void* panel, Args... args)
{
    using Method = Result (*)(void*, Args...);
    auto methods = *reinterpret_cast<Method**>(panel);
    return methods[Slot / 8](panel, args...);
}
}

// @decomp va=0x140945260 size=259 status=cleaned name=HybridButton::OnKeyCodeReleased subsys=hud_and_rui symbol=Button_OnKeyReleased_140945260
extern "C" DECOMP_NOINLINE void Button_OnKeyReleased_140945260(u8* self, s32 keyCode)
{
    if (Call<0x230, bool>(self) && self[0x488] &&
        ClientSmallVguiLeaves::NotifyImages(self, ButtonCode_RemapJoystick(keyCode), false))
        return;
    if (Call<0x930, bool>(self))
        Call<0x10, void>(g_Input_14D40B3B8, 0);
    if (*reinterpret_cast<int*>(self + 0x330) == 1)
        return;
    if (!Call<0x950, bool>(self, keyCode))
        return;
    if (!Call<0x8F8, bool>(self) && *reinterpret_cast<int*>(self + 0x330) == 0)
        return;

    if (Call<0x1F8, bool>(self))
    {
        void* capture = Call<0x30, void*>(g_Input_14D40B3B8);
        if (Call<0, void*>(self) == capture || IsArmed(self))
        {
            Call<0x938, void>(self);
            Call<0x28, void>(self);
            return;
        }
    }
    Call<0x8F0, void>(self, 0);
    Call<0x28, void>(self);
}
