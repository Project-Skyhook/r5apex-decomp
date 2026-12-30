#include "tier0/platform.h"

extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void StopAnim1_140DDC2F0(u8*, int);
extern "C" void ResetEntityValue_140DDC3D0(u8*);
extern "C" void ResetLinkedPlayer(u8*, int);
extern "C" void DetachLinkedPlayer(u8*, int);
extern "C" void StopGrappleAnimation_140F9CD60(u8*);

// @decomp va=0x140ddc7a0 size=177 symbol=StopPlayingAnimation_140DDC7A0 status=cleaned name=sub_140ddc7a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void StopPlayingAnimation_140DDC7A0(u8* player)
{
    if (!player || !reinterpret_cast<bool (*)(u8*)>((*reinterpret_cast<void***>(player))[0x2e8 / 8])(player))
    {
        DevWarning_8ddb70("StopPlayingAnimation(): Given entity is not a player\n");
        return;
    }

    s32 state = *reinterpret_cast<s32*>(player + 0x6914);
    if (state == 0)
    {
        DevWarning_8ddb70("StopPlayingAnimation(): Given player is not currently playing an animation\n");
        return;
    }
    switch (state)
    {
    case 1: StopAnim1_140DDC2F0(player, 0); return;
    case 2: ResetEntityValue_140DDC3D0(player); return;
    case 3: ResetLinkedPlayer(player, 0); return;
    case 4: DetachLinkedPlayer(player, 0); return;
    case 5: StopGrappleAnimation_140F9CD60(player); return;
    }
}
