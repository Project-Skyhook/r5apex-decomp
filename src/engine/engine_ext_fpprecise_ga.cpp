// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine engine: Host_CountRealTimePackets implementation.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <math.h>

namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};
}

namespace
{
struct PacketStats
{
    char pad[20];
    int delayed;
};

struct ClientSlot
{
    PacketStats* stats;
    char pad[8];
    int state;
    char reserved[0x1ec];
    bool fake;
    char tail[0x4a2bf];

    bool IsActive() const
    {
        if (state < 2)
            return false;
        return !fake;
    }
};
static_assert(sizeof(ClientSlot) == 0x4a4c0, "Client stride");

extern "C"
{
    double Plat_FloatTime_140466C00();
    extern double g_LastPacketCheck_14171A4E8;
    extern int g_ServerState_16073AE08;
    extern int g_MaxClients_16073B1BC;
    extern ClientSlot g_Clients_16073B5A0[];
    extern CRITICAL_SECTION g_PacketLock_1634E13A8;
}
}

// @decomp va=0x140309fc0 symbol=Host_CountRealTimePackets status=cleaned name=Host_CountRealTimePackets subsys=engine_core
extern "C" __declspec(noinline) void Host_CountRealTimePackets()
{
    static ConVarRef timescale("host_timescale");
    if (float(fabs(double(1.0f - timescale.variable->value))) > 0.01f || GetSystemMetrics(SM_REMOTESESSION))
        return;

    double now = Plat_FloatTime_140466C00();
    if (g_LastPacketCheck_14171A4E8 > 0 && now - g_LastPacketCheck_14171A4E8 > 0.06f && now - g_LastPacketCheck_14171A4E8 >= 0.11f && g_ServerState_16073AE08 != 3)
    {
        int active = 0;
        for (int i = 0; i < g_MaxClients_16073B1BC; ++i)
            if (g_Clients_16073B5A0[i].IsActive())
                ++active;
        if (active > 0)
        {
            for (int i = 0; i < g_MaxClients_16073B1BC; ++i)
            {
                PacketStats* stats = g_Clients_16073B5A0[i].stats;
                if (stats)
                    ++stats->delayed;
            }
            EnterCriticalSection(&g_PacketLock_1634E13A8);
            LeaveCriticalSection(&g_PacketLock_1634E13A8);
        }
    }
    g_LastPacketCheck_14171A4E8 = now;
}
