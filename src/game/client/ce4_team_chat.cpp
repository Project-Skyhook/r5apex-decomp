#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SendTeamChatMessage.
// ---------------------------------------------------------------------------

namespace
{
struct Engine;
struct EngineMethods
{
    void* reserved[0x860 / 8];
    bool (*CanSendChat)(Engine*, int);
    void (*SendChat)(Engine*, const char*, int, bool);
    void* reservedAfterChat[(0xa18 - 0x870) / 8];
    void (*FilterChat)(Engine*, const char*, int, int, char*, int, void*);
};

struct Engine
{
    EngineMethods* methods;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" void ChatWarning_1408DDB70(const char*, ...);
}

// @decomp va=0x140772c40 symbol=SendTeamChatMessage_140772C40 status=cleaned name=SendTeamChatMessage subsys=client_entities
extern "C" DECOMP_NOINLINE void SendTeamChatMessage_140772C40(const char* message)
{
    if (!message || !*message)
    {
        ChatWarning_1408DDB70("SendTeamChatMessage: Empty or null string given.\n");
        return;
    }

    if (g_Engine_14D415040->methods->CanSendChat(g_Engine_14D415040, 1))
    {
        char filtered[256];
        filtered[0] = '\0';
        g_Engine_14D415040->methods->FilterChat(
            g_Engine_14D415040, message, 0, 0, filtered, sizeof(filtered), nullptr);
        g_Engine_14D415040->methods->SendChat(g_Engine_14D415040, filtered, 1, true);
    }
}
