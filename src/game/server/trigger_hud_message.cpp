#include "tier0/platform.h"

extern "C" bool PreTrigger_140D69590(u8*, u8*);
extern "C" void HudMsg_140E382E0(u8*, u8*, const char*);

// @decomp va=0x140d69780 size=157 status=cleaned symbol=TriggerHudMessage_140D69780 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerHudMessage_140D69780(u8* self, u8* other)
{
    if (!PreTrigger_140D69590(self, other))
        return;
    if (self[0x5B4] & 1)
    {
        const char* msg = *reinterpret_cast<const char**>(self + 0xB30);
        if (!msg)
            msg = "";
        HudMsg_140E382E0(nullptr, self + 0xB38, msg);
    }
    else
    {
        if (!other)
            return;
        using BoolFn = bool (__fastcall*)(u8*);
        if (!(*reinterpret_cast<BoolFn**>(other))[0x358 / 8](other))
            return;
        const char* msg = *reinterpret_cast<const char**>(self + 0xB30);
        if (!msg)
            msg = "";
        u8* player = (*reinterpret_cast<BoolFn**>(other))[0x2E8 / 8](other) ? other : nullptr;
        HudMsg_140E382E0(player, self + 0xB38, msg);
    }
}
