#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct Player;
struct Input
{
    union
    {
        u32 id;
        struct { u16 reserved; u16 shortId; };
    };
    byte gap[0x14];
    u32 flags;
};
extern "C" Vector g_PlayerEventData_167215060;
extern "C" void TriggerAndFinish_140CD8070(Player*, void*);
extern "C" void ApplyPlayerEvent_140CC5440(Player*, const Vector*);
extern "C" void BaseAnimEvent_140CDF0E0(Player*, Input*, int);
}

// @decomp va=0x140dd4d40 symbol=PlayerDispatchAnimEvent_140DD4D40 status=cleaned name=CPlayer::vfunc_288 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PlayerDispatchAnimEvent_140DD4D40(Player* self, Input* input, int layer)
{
    const u32 flags = input->flags;
    const s32 id = (flags & 0x400) ? input->shortId : input->id;
    if ((flags & 0x401) == 0x401)
    {
        switch (id)
        {
        case 8:
        case 9:
        case 16:
        case 18:
        case 47:
        case 51:
        case 53:
        case 54:
        case 61:
            return;
        case 64:
            TriggerAndFinish_140CD8070(self, nullptr);
            return ApplyPlayerEvent_140CC5440(self, &g_PlayerEventData_167215060);
        default:
            break;
        }
    }
    return BaseAnimEvent_140CDF0E0(self, input, layer);
}
