// @decomp-ltcg
// Tokenizes and dispatches a client string command, ignoring demorestart and enforcing flags.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" {
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

}
struct Message { byte header[32]; const char* text; };
struct Client { byte header[8]; int slot; u16 user; };
struct Command
{
    int source, count;
    u64 offset;
    char text[1024];
    const char* args[64];
    FORCEINLINE const char* Name() const { return count > 0 ? args[0] : ""; }
};
struct ConsoleCommand
{
    struct Methods
    {
        void* reserved;
        bool (*IsCommand)(ConsoleCommand*);
        bool (*HasFlag)(ConsoleCommand*, int);
    }* methods;
};
struct Console
{
    struct Methods
    {
        void* reserved[14];
        ConsoleCommand* (*Find)(Console*, const char*);
    }* methods;
};
struct Game
{
    struct Methods
    {
        void* reserved[6];
        void (*CommandForUser)(Game*, int, Command*);
        void* gap[7];
        void (*SetClient)(Game*, int);
    }* methods;
};
struct Option { byte reserved[108]; int value; };
extern "C" {
extern const char* g_Commands_141300D00[];
extern Console* g_Console_14D40B348;
extern Option* g_override_1418450E8;
extern bool g_exempt_14B37B885;
extern Game* g_Game_14B383428;
void InitCommand_14046F570(Command*);
bool Tokenize_14046F5F0(Command*, const char*);
void Dispatch_14020E950(int, ConsoleCommand*, Command*);
void Execute_14020EB20(int, Command*, bool, int);
}
}

// @decomp va=0x140306450 symbol=ClientStringCommand_140306450 status=cleaned name=CClient::ProcessStringCmd subsys=network
extern "C" DECOMP_NOINLINE bool ClientStringCommand_140306450(Client* client, Message* msg)
{
    const char* text = msg->text;
    if (!text || !*text || !Compare_140466D30(text, "demorestart"))
        return true;
    Command args;
    InitCommand_14046F570(&args);
    args.source = -1;
    args.count = 0;
    args.offset = 0;
    args.text[0] = 0;
    if (!Tokenize_14046F5F0(&args, text) || !args.count)
        return true;
    {
        for (size_t i = 0; g_Commands_141300D00[i]; ++i)
        {
            if (!Compare_140466D30(args.Name(), g_Commands_141300D00[i]))
            {
                Execute_14020EB20(1, &args, false, client->slot);
                return true;
            }
        }
        ConsoleCommand* cmd = g_Console_14D40B348->methods->Find(g_Console_14D40B348, args.Name());
        if (cmd && cmd->methods->IsCommand(cmd) && cmd->methods->HasFlag(cmd, 4))
        {
            if (!cmd->methods->HasFlag(cmd, 0x4000) || g_override_1418450E8->value || g_exempt_14B37B885)
            {
                g_Game_14B383428->methods->SetClient(g_Game_14B383428, client->slot);
                Dispatch_14020E950(1, cmd, &args);
            }
        }
        else
            g_Game_14B383428->methods->CommandForUser(g_Game_14B383428, client->user, &args);
    }
    return true;
}

