// @decomp-flags /fp:precise
// Sends round-robin datacenter pings from a random start index and updates selection status.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Center
{
    byte reserved[168];
    int attempts;
    int samples;
    float last;
};
struct Directory
{
    int count;
    Center entries[128];
};
struct Setting
{
    struct Methods
    {
        void* slots[15];
        void (*SetFloat)(Setting*, float);
    }* methods;
    byte pad[96];
    float number;
    int value;
};
struct RandomStream;
extern "C" Directory g_Directory_16068CCC0;
extern "C" byte g_Lock_160692708[];
extern "C" bool g_Ready_160692738;
extern "C" RandomStream g_Random_141731308;
extern "C" Setting* g_Attempts_14173AE98;
extern "C" Setting* g_Interval_141734298;
extern "C" Setting* g_BestLoss_141735CA8;
extern "C" double Plat_FloatTime();
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" int RandomInt_1405A0140(RandomStream*, int, int);
extern "C" float PacketLoss_1402461E0(int);
extern "C" void SendPing_140246590(int);
extern "C" void UpdateSelection_1402464A0(int);
extern "C" void Report_140234980(const char*);
extern "C" void Finish_140247520();
}

// @decomp va=0x140246eb0 symbol=PingCenters_140246EB0 status=cleaned name=Datacenter_PingCenters subsys=engine_core
extern "C" void PingCenters_140246EB0()
{
    Directory& dir = g_Directory_16068CCC0;
    if (!dir.count)
        return;
    float now = float(Plat_FloatTime());
    EnterCriticalSection(g_Lock_160692708);
    int sent = 0;
    float latest = 0;
    int start = RandomInt_1405A0140(&g_Random_141731308, 0, 0x7fffffff);
    start %= dir.count;
    for (int i = 0; i < dir.count; ++i)
    {
        int index = (i + start) % dir.count;
        Center& entry = dir.entries[index];
        if (entry.attempts >= g_Attempts_14173AE98->value)
            continue;
        float last = _mm_cvtss_f32(_mm_load_ss(&entry.last));
        if (!(latest > last))
            latest = _mm_cvtss_f32(_mm_load_ss(&entry.last));
        float elapsed = now - last;
        if (g_Interval_141734298->number > elapsed)
            continue;
        ++entry.attempts;
        entry.last = now;
        latest = now;
        SendPing_140246590(index);
        ++sent;
    }
    if (!sent && now > latest + 0.5f)
    {
        g_Ready_160692738 = false;
        for (int i = 0; i < dir.count; ++i)
            UpdateSelection_1402464A0(i);
        for (int i = 0; i < dir.count; ++i)
        {
            if (dir.entries[i].samples >= 0)
            {
                g_Ready_160692738 = true;
                goto finish;
            }
        }
        Report_140234980("noValidDatacenters:1|c\n");
        Finish_140247520();
    finish:
        float best = 100;
        for (int i = 0; i < dir.count; ++i)
        {
            if (dir.entries[i].samples)
            {
                float loss = float(_mm_cvtss_si32(_mm_set_ss(PacketLoss_1402461E0(i) * 100.0f)));
                best = loss < best ? loss : best;
            }
        }
        g_BestLoss_141735CA8->methods->SetFloat(g_BestLoss_141735CA8, best);
    }
    LeaveCriticalSection(g_Lock_160692708);
}
