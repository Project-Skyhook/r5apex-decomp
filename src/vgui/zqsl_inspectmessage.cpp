#include "tier0/platform.h"

namespace
{
struct Client
{
    struct Methods
    {
        void* slots[24];
        const char* (*GetName)(Client*);
        const char* (*GetClassName)(Client*);
    }* methods;
};
struct Panel
{
    byte reserved[64];
    Client* client;
    FORCEINLINE void Inspect()
    {
        client->methods->GetName(client);
        client->methods->GetClassName(client);
    }
};
struct KeyValuesSystem
{
    struct Methods
    {
        void* slots[4];
        const char* (*GetName)(KeyValuesSystem*, int);
    }* methods;
};
extern "C" KeyValuesSystem g_Keys_141F105C0;
extern "C" int Compare_1411C3A50(const char*, const char*);
struct Message
{
    byte reserved[3];
    byte low;
    byte reserved2[38];
    u16 high;
};
static FORCEINLINE const char* Name(const Message* message)
{
    if (message)
        return g_Keys_141F105C0.methods->GetName(&g_Keys_141F105C0, message->low | (message->high << 8));
    return "";
}
}

// @decomp va=0x140522180 symbol=InspectMessage_140522180 status=cleaned name=vgui__CMessageListener__InspectMessage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void InspectMessage_140522180(void*, Panel* target, Panel* sender, const Message* message)
{
    if (target)
        target->Inspect();
    if (sender)
        sender->Inspect();
    if (!Compare_1411C3A50(Name(message), "KeyFocusTicked") ||
        !Compare_1411C3A50(Name(message), "MouseFocusTicked") ||
        !Compare_1411C3A50(Name(message), "CursorMoved") ||
        !Compare_1411C3A50(Name(message), "CursorEntered") ||
        !Compare_1411C3A50(Name(message), "CursorExited") ||
        !Compare_1411C3A50(Name(message), "MouseCaptureLost") ||
        !Compare_1411C3A50(Name(message), "MousePressed") ||
        !Compare_1411C3A50(Name(message), "MouseReleased"))
        return;
    Name(message);
}
