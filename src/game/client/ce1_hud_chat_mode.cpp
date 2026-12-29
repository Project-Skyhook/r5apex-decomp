#include "tier0/platform.h"

namespace
{
struct HudChat
{
    struct Methods
    {
        void* reserved[40];
        bool (*IsActive)(HudChat*);
    }* methods;
    byte reserved08[0x330 - 8];
    HudChat* next;
};
extern "C" HudChat* g_HudChatList_14D415190;
extern "C" void SetChatMode_1406F4320(HudChat*, int);
extern "C" void OpenChatInput_1406F4150(HudChat*, int, bool);
}

// @decomp va=0x1405cd180 symbol=OpenActiveHudChat_1405CD180 status=matched name=sub_1405cd180 subsys=client_entities
extern "C" DECOMP_NOINLINE void OpenActiveHudChat_1405CD180(void*, int mode)
{
    for (HudChat* chat = g_HudChatList_14D415190; chat; chat = chat->next)
    {
        if (chat->methods->IsActive(chat))
        {
            SetChatMode_1406F4320(chat, mode);
            OpenChatInput_1406F4150(chat, 1, true);
            break;
        }
    }
}
