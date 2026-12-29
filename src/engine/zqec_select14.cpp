// Engine core: selects the best datacenter index based on latency and selection state.
#include "tier0/platform.h"

namespace
{
struct DataCenter
{
    char display[64], name[64];
    byte reserved[28];
    int minimum;
    int index;
    int average;
    byte tail[12];
};
static_assert(sizeof(DataCenter) == 180, "Datacenter stride");
struct Directory
{
    int count;
    DataCenter entries[128];
};
struct Setting
{
    byte pad[108];
    int value;
};
extern "C" Directory g_Directory_16068CCC0;
extern "C" byte g_Selection_160692739;
extern "C" Setting* g_PingStep_14173ADF8;
extern "C" Setting* g_UseLoss_14173F708;
extern "C" float PacketLoss_1402461E0(int);
extern "C" void Append_140269CF0(char*, size_t*, const char*, ...);
}

// @decomp va=0x140246260 symbol=SelectBestDatacenter_140246260 status=cleaned name=SelectBestDatacenter subsys=engine_core
extern "C" DECOMP_NOINLINE int SelectBestDatacenter_140246260(int first, int second, int)
{
    if (first == second)
        return first;
    if (second <= -1)
    {
        g_Selection_160692739 = 1;
        return first;
    }

    char message[1024];
    size_t position = 0;
    DataCenter& a = g_Directory_16068CCC0.entries[first];
    DataCenter& b = g_Directory_16068CCC0.entries[second];
    Append_140269CF0(message, &position, "%s [%d] '%s' vs [%d] '%s'", "SelectBestDatacenter", first, a.name, second, b.name);
    unsigned avgA = unsigned(a.average > -1 ? unsigned(a.average) : ~0u) / g_PingStep_14173ADF8->value;
    unsigned avgB = unsigned(b.average > -1 ? unsigned(b.average) : ~0u) / g_PingStep_14173ADF8->value;
    Append_140269CF0(message, &position, " avg: %d (%lu) > %d (%lu)", a.average, avgA, b.average, avgB);
    if (avgA > avgB)
    {
        g_Selection_160692739 = 2;
        return second;
    }
    float lossA = PacketLoss_1402461E0(first);
    float lossB = PacketLoss_1402461E0(second);
    Append_140269CF0(message, &position, " loss: %f < %f", lossA, lossB);
    if (g_UseLoss_14173F708->value && lossA > lossB)
    {
        g_Selection_160692739 = 4;
        return second;
    }
    Append_140269CF0(message, &position, " min: %d < %d", a.minimum, b.minimum);
    if (a.minimum > -1 && a.minimum < b.minimum)
    {
        g_Selection_160692739 = 3;
        return first;
    }
    return second;
}

