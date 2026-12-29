// Source Engine networksystem: FadeClientVolume implementation.
#include "tier0/platform.h"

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

extern "C" ClientSlot g_Clients_16073B200[];
extern "C" void* g_PrintVTable_141344810[];
extern "C" bool SendMessage_140302BC0(ClientSlot*, PrintMessage*, bool, bool, bool);


extern "C" const char* Format_140210860(const char*, ...);

// @decomp va=0x1403141c0 symbol=FadeClientVolume_1403141C0 status=cleaned name=FadeClientVolume subsys=network
extern "C" DECOMP_NOINLINE void FadeClientVolume_1403141C0(void*, short index, float percent, float hold, float fadeOut, float fadeIn)
{
    ClientSlot* client = static_cast<unsigned short>(index - 1) >= 128 ? nullptr : &g_Clients_16073B200[index - 1];
    const char* text = Format_140210860("soundfade\t%.1f %.1f %.1f %.1f", percent, fadeOut, hold, fadeIn);
    PrintMessage message;
    message.vtable = g_PrintVTable_141344810;
    message.reliable = true;
    message.group = 0;
    message.channel = nullptr;
    message.reserved = 0;
    message.text = text;
    SendMessage_140302BC0(client, &message, false, false, false);
}
