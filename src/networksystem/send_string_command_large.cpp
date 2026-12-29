// Source Engine networksystem: SendStringCommand implementation.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>

struct StringCommand
{
    void* vtable;
    int group;
    bool reliable;
    void* channel;
    byte reserved[8];
    int flags;
    const char* text;
    char storage[2048];
};

extern "C" void* g_StringCommandVTable_141344320[];
extern "C" bool SendMessage_140312470(void*, StringCommand*, bool, bool);

// @decomp va=0x1403123a0 symbol=SendStringCommand_1403123A0 status=cleaned name=SendStringCommand subsys=network
extern "C" DECOMP_NOINLINE void SendStringCommand_1403123A0(void* client, const char* format, ...)
{
    char text[256];
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (count < 0 || count >= 256)
        text[sizeof(text) - 1] = 0;

    StringCommand message;
    message.vtable = g_StringCommandVTable_141344320;
    message.group = 0;
    message.channel = nullptr;
    message.reliable = false;
    message.flags = 0;
    message.text = text;
    SendMessage_140312470(client, &message, false, false);
}
