// Source Engine: Drains pending weapon requests and resolves target entity handles.
#include "tier0/platform.h"

namespace
{
struct Slot
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" Slot g_Entities_141F33F58[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle != ~0u)
    {
        unsigned index = handle & 0xFFFF;
        if (g_Entities_141F33F58[index].serial == (handle >> 16))
            return g_Entities_141F33F58[index].entity;
    }
    return nullptr;
}

struct Request
{
    unsigned handle;
    int type;
    byte data[0xA8];
};
extern "C" Request g_Requests_16570D758[];
extern "C" int g_RequestCount_16570D750;
extern "C" byte g_Lock_16432BFC8[];
extern "C" void (*Enter_1412969C0)(byte*);
extern "C" void (*Leave_1412969B0)(byte*);
extern "C" void Update_1409FFD00(byte*, byte*);
extern "C" void Clear_140646800(byte*, int);
}

// @decomp va=0x1409ffe80 symbol=Weapon_ProcessRequests_1409FFE80 status=cleaned name=Weapon_ProcessRequests subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ProcessRequests_1409FFE80()
{
    for (int i = 0; i < g_RequestCount_16570D750; ++i)
    {
        auto& request = g_Requests_16570D758[i];
        switch (request.type)
        {
        case 0:
            if (*reinterpret_cast<int*>(request.data + 0x7C))
            {
                Enter_1412969C0(g_Lock_16432BFC8);
                Clear_140646800(request.data, -1);
                Leave_1412969B0(g_Lock_16432BFC8);
            }
            break;
        case 1:
            Update_1409FFD00(request.data, Resolve(request.handle));
            break;
        }
    }
    g_RequestCount_16570D750 = 0;
}
