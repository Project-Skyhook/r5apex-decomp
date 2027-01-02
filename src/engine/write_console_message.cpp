// @decomp-ltcg
#include <intrin.h>
#include <stdio.h>
#include "tier1/utlvector.h"
#include <cstdarg>
#include <malloc.h>
#include <cstring>

namespace
{
struct SocketAddress
{
    u16 family;
    u16 port;
    u32 flow;
    byte ip[16];
    u32 scope;
};
struct Address
{
    int type;
    byte ip[16];
    u16 port;
    byte reserved;
    byte flags;
};
struct Client
{
    u64 socket;
    byte pad[0x80c - 8];
    bool active;
    bool closing;
};
struct Connection
{
    u64 socket;
    Address address;
    Client* client;
};
struct Listener
{
    virtual bool Accept(u64, Address*) = 0;
    virtual void Connected(u64, Address*, Client**) = 0;
};
struct LogTarget
{
    void** methods;
    Listener* listener;
    CUtlVector<Connection> connections;
    u64 socket;
};
static_assert(sizeof(Connection) == 40, "Connection stride");

extern "C"
{
__declspec(dllimport) u64 accept(u64, SocketAddress*, int*);
__declspec(dllimport) int send(u64, const char*, int, int);
__declspec(dllimport) int closesocket(u64);
__declspec(dllimport) int WSAGetLastError();
bool ConfigureSocket_1402DAA10(LogTarget*, u64);
int NetAddrSlot40_AddToTail(CUtlVector<Connection>*);
extern LogTarget* g_LogTarget_14B37D970;
}
static FORCEINLINE void CheckListener(LogTarget* target)
{
    if (target->socket == ~0ull)
        return;
    SocketAddress from{};
    int size = sizeof(from);
    u64 socket = accept(target->socket, &from, &size);
    if (socket == ~0ull)
    {
        WSAGetLastError();
        return;
    }
    if (!ConfigureSocket_1402DAA10(target, socket))
    {
        closesocket(socket);
        return;
    }

    Address address{};
    std::memset(address.ip, 0, sizeof(address.ip));
    address.flags = 0;
    if (from.family == 23 || from.family == 2)
    {
        address.type = 2;
        std::memcpy(address.ip, from.ip, 16);
        address.port = from.port;
    }
    else
    {
        address.type = 0;
        std::memset(address.ip, 0, sizeof(address.ip));
        address.port = 0;
        address.flags = 0;
    }
    if (target->listener && !target->listener->Accept(socket, &address))
    {
        closesocket(socket);
        return;
    }
    int index = NetAddrSlot40_AddToTail(&target->connections);
    auto& connection = target->connections[index];
    connection.socket = socket;
    connection.address = address;
    connection.client = nullptr;
    Client* client = nullptr;
    if (target->listener)
        target->listener->Connected(socket, &address, &client);
    connection.client = client;
}
}

extern "C"
{
static DECOMP_NOINLINE void WriteLogOutput_14025A9F0(const char*, const char* text)
{
    LogTarget* target = g_LogTarget_14B37D970;
    CheckListener(target);
    int count = target->connections.Count();
    if (!count)
        return;

    char* buffer = static_cast<char*>(_alloca(2 * strlen(text) + 1));
    char* out = buffer;
    while (*text)
    {
        if (*text == '\n')
            *out++ = '\r';
        *out++ = *text++;
    }
    *out = 0;
    for (int i = 0; i < count; ++i)
    {
        Client* client = target->connections[i].client;
        if (client && client->active && !client->closing)
            send(client->socket, buffer, int(out - buffer), 0);
    }
}
}

extern "C" u64* PrintfOptions_1401B5A00();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);
extern "C" byte g_DebugOutput_14B37BE4A;
extern "C" byte g_LogOutput_14B37D969;
extern "C" void WriteDebugOutput_140211360(const char*);

// @decomp va=0x140211680 symbol=WriteConsoleMessage_140211680 status=cleaned name=WriteConsoleMessage subsys=engine_core
extern "C" DECOMP_NOINLINE void WriteConsoleMessage_140211680(const char* category, const char* format, ...)
{
    const char* saved = format;
    _ReadBarrier();
    char text[4096];
    va_list args;
    va_start(args, format);
    const int raw = Vsnprintf_1411ABF48(*PrintfOptions_1401B5A00() | 1, text, sizeof(text), saved, nullptr, args);
    va_end(args);
    const int length = raw < 0 ? -1 : raw;
    if (static_cast<unsigned>(length) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    if (g_DebugOutput_14B37BE4A)
        WriteDebugOutput_140211360(text);
    if (g_LogOutput_14B37D969 && g_LogTarget_14B37D970)
        WriteLogOutput_14025A9F0(category, text);
}
