// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" void DevMsg_1408DDC70(const char* fmt, ...);
extern "C" void PlayerViewReset_140DBC6C0(void* player);

// @decomp va=0x140dd4670 symbol=CPlayer_SetViewPlayer_140DD4670 status=cleaned name=sub_140dd4670 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetViewPlayer_140DD4670(u8* self, u16 target)
{
    if (static_cast<u16>(target - 1) <= 0x7f)
    {
        u16 edict = *reinterpret_cast<u16*>(self + 0x58);
        if (target != edict)
        {
            s32 idx = 0;
            if (static_cast<s16>(edict) != -1) idx = static_cast<s16>(edict);
            u8* eng = g_pEngineServer_14D4EC388;
            float replayTime = (*reinterpret_cast<float (**)(u8*, s32)>(*reinterpret_cast<u8**>(eng) + 0x1b0))(eng, idx);
            if (replayTime == 0.0f)
            {
                DevMsg_1408DDC70("Cannot set a player as a view player if not watching a replay.");
                return;
            }
        }
    }
    s32 state = *reinterpret_cast<s32*>(self + 0x6280);
    if (state == 5 || state == 6 || state == 2)
        PlayerViewReset_140DBC6C0(self);
    u8* eng = g_pEngineServer_14D4EC388;
    (*reinterpret_cast<void (**)(u8*, u16, u16)>(*reinterpret_cast<u8**>(eng) + 0x110))(
        eng, *reinterpret_cast<u16*>(self + 0x58), target);
}
