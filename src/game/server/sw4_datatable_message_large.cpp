// Server script validate data table.
// @decomp-ltcg
#include "tier0/platform.h"

namespace DataTableMessage
{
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

static DECOMP_NOINLINE void SV_BroadcastMessage_140312760(void*, NetMessage* message, RecipientFilter* filter)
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

struct Message
{
    void* table;
    int group;
    bool reliable;
    void* channel;
    void* reserved;
    u64 id;
    char path[512];
};
struct SingleRecipient { void* table; int player; bool reliable; };
extern byte messageMethods_141344490[], filterMethods_141348D78[];
extern u64 AlignedKey_14046CD60(const char*);
extern u64 UnalignedKey_14046CD70(const char*);
extern byte* FindAsset_140442170(u64);
extern void Error_1408DDB70(const char*, ...);

static FORCEINLINE bool HasPrefix(const char* path)
{
    const char* prefix = "datatable/";
    intptr_t delta = intptr_t(path) - intptr_t(prefix);
    size_t n = 10;
    while (n--)
    {
        int a = prefix[delta];
        int b = *prefix++;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b)
                return false;
        }
        if (!a)
            break;
    }
    return true;
}

static FORCEINLINE void CopyPath(char* buffer, const char* name)
{
    size_t i = 0;
    while ((buffer[i] = name[i]) != 0)
    {
        if (++i == 512)
        {
            buffer[511] = 0;
            char* last = buffer + 510;
            u32 count = 0;
            while ((static_cast<byte>(*(last - count)) & 0xc0) == 0x80)
                ++count;
            char* lead = last - count;
            if (count != ((0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3))
                *lead = 0;
            break;
        }
    }
}

}
using namespace DataTableMessage;

// @decomp va=0x140e49040 symbol=Script_ValidateDataTable_140E49040 status=cleaned name=Script_ValidateDataTable subsys=server_and_world
extern "C" DECOMP_NOINLINE void Script_ValidateDataTable_140E49040(byte* player, const char* name)
{
    using IsPlayer = bool (*)(byte*);
    if (!player || !(*reinterpret_cast<IsPlayer**>(player))[93](player))
    {
        Error_1408DDB70("%s has no player", "Script_ValidateDataTable");
        return;
    }
    Message message;
    message.group = 0;
    message.reliable = true;
    message.channel = nullptr;
    message.id = 0;
    message.path[0] = 0;
    message.table = messageMethods_141344490;
    if (HasPrefix(name))
    {
        auto key = ((uintptr_t(name) & 3) ? UnalignedKey_14046CD70 : AlignedKey_14046CD60)(name);
        if (key)
        {
            if (byte* asset = FindAsset_140442170(key))
            {
                CopyPath(message.path, name);
                message.id = *reinterpret_cast<u64*>(asset + 0x18);
                SingleRecipient filter;
                filter.table = filterMethods_141348D78;
                filter.player = *reinterpret_cast<short*>(player + 0x58);
                filter.reliable = true;
                SV_BroadcastMessage_140312760(nullptr, reinterpret_cast<NetMessage*>(&message),
                                              reinterpret_cast<RecipientFilter*>(&filter));
                return;
            }
        }
    }
    Error_1408DDB70("ValidateDataTable: Could not find data table %s", name);
}
