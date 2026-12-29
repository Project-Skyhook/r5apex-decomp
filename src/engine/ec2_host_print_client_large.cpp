// Source Engine engine: Host_Status_PrintClient implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Channel
{
    byte reserved[0xe0];
    double connected;
    int rate;
    byte data[0x110];
    float latency;
    byte flow[0xc3c];
    float loss;
    byte stats[0xc70];
    byte address[32];
};
struct Client
{
    byte reserved[16];
    int slot;
    u16 id;
    char name[0x38a];
    Channel* channel;
    size_t data;
    int state;
};
using Print = void (*)(const char*, ...);
extern "C" double g_Time_14B37C838;
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" const char* Address_140479A80(const void*, bool);

static FORCEINLINE const char* FormatTime(int seconds)
{
    static char text_16992CA30[64];
    int minutes = seconds / 60;
    int hours = 0;
    if (minutes > 0)
    {
        seconds -= minutes * 60;
        hours = minutes / 60;
    }
    if (hours > 0)
    {
        unsigned reduced;
        _addcarry_u32(0, minutes, hours * -60, &reduced);
        minutes = reduced;
        Format_14047CBE0(text_16992CA30, sizeof(text_16992CA30), "%2i:%02i:%02i", hours, minutes, seconds);
    }
    else
        Format_14047CBE0(text_16992CA30, sizeof(text_16992CA30), "%02i:%02i", minutes, seconds);
    return text_16992CA30;
}
}

// @decomp va=0x14023b760 symbol=HostStatusPrintClient_14023B760 status=cleaned name=Host_Status_PrintClient subsys=engine_core
extern "C" DECOMP_NOINLINE void HostStatusPrintClient_14023B760(Client* client, bool showAddress, Print print)
{
    Channel* channel = client->channel;
    const char* status = "challenging";
    if (client->state == 8)
        status = "active";
    else if (client->state >= 3)
        status = "spawning";
    else if (client->state >= 2)
        status = "connecting";

    if (channel)
    {
        float elapsed = float(g_Time_14B37C838 - channel->connected);
        int rate = channel->rate;
        float loss = channel->loss;
        float latency = channel->latency;
        print("# %i \"%s\" %s %i %i %s %d", client->slot + 1, client->name,
            FormatTime(int(elapsed > 0 ? elapsed : 0)), int(latency * 1000.0f),
            int(loss * 100.0f), status, rate);
        if (showAddress)
            print(" %s", Address_140479A80(channel->address, false));
    }
    else
        print("#%2i \"%s\" %s", client->slot + 1, client->name, status);
    print("\n");
}

