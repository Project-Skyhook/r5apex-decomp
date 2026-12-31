#include <intrin.h>
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Globals { byte pad[0x28]; float gameTime; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void TouchBase_140CF8940(u8*, u8*, void*);
}

// @decomp va=0x140e277a0 size=159 status=cleaned subsys=server_and_world symbol=Player_OnTouch_140E277A0
extern "C" DECOMP_NOINLINE void Player_OnTouch_140E277A0(u8* self, u8* other, void* arg)
{
    const u64 bits = *reinterpret_cast<const u32*>(self + 0xCB0);
    _ReadWriteBarrier();
    if ((bits & 0x10000ull) == 0)
    {
        using IsPlayerFn = bool (__fastcall*)(u8*);
        if ((*reinterpret_cast<IsPlayerFn**>(other))[0x2E8 / 8](other))
        {
            u8* pl = (*reinterpret_cast<IsPlayerFn**>(other))[0x2E8 / 8](other) ? other : nullptr;
            float ft = gpGlobals_14D4EC368->gameTime;
            float t = *reinterpret_cast<float*>(pl + 0x15B4);
            if (ft >= t && (ft - t) <= 0.1f)
            {
                using HitFn = void (__fastcall*)(u8*, u8*);
                (*reinterpret_cast<HitFn**>(self))[0x418 / 8](self, other);
            }
        }
    }
    TouchBase_140CF8940(self, other, arg);
}
