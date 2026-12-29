// Source Engine networksystem: PrintToClient implementation.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>

struct PrintMessage
{
    void* vtable;
    int group;
    bool reliable;
    void* channel;
    u64 reserved;
    const char* text;
    char storage[1024];
};

struct ClientSlot { byte data[0x4a4c0]; };

extern "C" char g_PrintText_16992D4B0[1024];
extern "C" ClientSlot g_Clients_16073B200[];
extern "C" void* g_PrintVTable_141344810[];
extern "C" bool SendMessage_140302BC0(ClientSlot*, PrintMessage*, bool, bool, bool);

// @decomp va=0x140314440 symbol=PrintToClient_140314440 status=cleaned name=PrintToClient subsys=network
extern "C" DECOMP_NOINLINE void PrintToClient_140314440(void*, short index, const char* format, ...)
{
    auto& text = g_PrintText_16992D4B0;
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (count < 0 || count >= 1024)
        text[sizeof(text) - 1] = 0;

    if (!text[0] || static_cast<unsigned short>(index - 1) >= 128)
        return;
    ClientSlot* client = &g_Clients_16073B200[index - 1];
    if (client)
    {
        PrintMessage message;
        message.vtable = g_PrintVTable_141344810;
        message.reliable = true;
        message.group = 0;
        message.channel = nullptr;
        message.reserved = 0;
        message.text = text;
        SendMessage_140302BC0(client, &message, false, false, false);
    }
}
