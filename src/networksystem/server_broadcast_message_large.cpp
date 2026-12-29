// Source Engine networksystem: SV_BroadcastMessage implementation.
#include "tier0/platform.h"

struct RecipientFilter
{
    virtual ~RecipientFilter() {}
    virtual bool IsReliable() const = 0;
    virtual bool IsBroadcast() const = 0;
    virtual bool IsInitMessage() const = 0;
    virtual int GetRecipientCount() const = 0;
    virtual int GetRecipientIndex(int) const = 0;
    virtual bool IsRecipientReliable(int) const = 0;
};

struct NetMessage
{
    virtual ~NetMessage() {}
    virtual void SetChannel(void*) = 0;
    virtual void SetReliable(bool) = 0;
    virtual bool Process() = 0;
    virtual bool ReadFromBuffer(void*) = 0;
    virtual bool WriteToBuffer(void*) = 0;
    virtual bool IsReliable() const = 0;
};

struct ClientSlot
{
    byte pad[0x3b0];
    int signonState;
    byte reserved[0x4a4c0 - 0x3b4];
};

extern "C" byte g_SignonBuffer_16073AEF0[];
extern "C" ClientSlot g_Clients_16073B200[];
extern "C" int g_MaxClients_16073B1BC;
extern "C" bool WriteMessage_140350F50(NetMessage*, void*);
extern "C" void Warning_140295820(const char*, ...);
extern "C" bool SendMessage_140302BC0(ClientSlot*, NetMessage*, bool, bool, bool);

// @decomp va=0x140312760 symbol=SV_BroadcastMessage_140312760 status=cleaned name=SV_BroadcastMessage subsys=network
extern "C" DECOMP_NOINLINE void SV_BroadcastMessage_140312760(void*, NetMessage* message, RecipientFilter* filter)
{
    if (filter->IsInitMessage())
    {
        if (!WriteMessage_140350F50(message, g_SignonBuffer_16073AEF0))
            Warning_140295820("SV_BroadcastMessage: Init message would overflow signon buffer!\n");
        return;
    }

    message->SetReliable(filter->IsReliable());
    int count = filter->GetRecipientCount();
    for (int i = 0; i < count; ++i)
    {
        int slot = filter->GetRecipientIndex(i) - 1;
        if (slot < 0 || slot >= g_MaxClients_16073B1BC)
            continue;
        ClientSlot* client = &g_Clients_16073B200[slot];
        if (client->signonState < 3)
            continue;
        if (!SendMessage_140302BC0(client, message, filter->IsRecipientReliable(i), false, false))
            message->IsReliable();
    }
}
