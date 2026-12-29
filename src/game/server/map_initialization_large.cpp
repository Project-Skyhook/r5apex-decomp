// Server datamap lazy initialization entry point for entity class hierarchies.
#include "tier0/platform.h"

namespace
{
struct Map
{
    byte pad[0x18];
    Map* base;
    byte fields[0x40];
    bool initialized;
    void (*initialize)();
};

extern "C" void InitializeBase_140716330(Map*);

static FORCEINLINE void Initialize(Map& map)
{
    if (!map.initialized)
    {
        map.initialize();
        map.initialized = true;
    }
    if (map.base)
        InitializeBase_140716330(map.base);
}

extern "C" Map g_Map_1423A29D0;
extern "C" Map g_Map_1427C3F70;
extern "C" Map g_Map_1427C3FF0;
extern "C" Map g_Map_14239E5B0;
extern "C" Map g_Map_14239E530;
extern "C" Map g_Map_1423A2C40;
extern "C" Map g_Map_14239EC10;
extern "C" Map g_Map_1423C9A40;
extern "C" Map g_Map_14241EC20;
extern "C" Map g_Map_14241ECA0;
extern "C" Map g_Map_14241EEA0;
extern "C" Map g_Map_14241ED20;
extern "C" Map g_Map_14241EE20;
extern "C" Map g_Map_14241EDA0;
extern "C" Map g_Map_1427BC400;
extern "C" Map g_Map_1427BC280;
extern "C" Map g_Map_1427BC300;
extern "C" Map g_Map_1427BC780;
extern "C" Map g_Map_1427D6810;
extern "C" Map g_Map_1427D6790;
extern "C" Map g_Map_1427D6DE0;
extern "C" Map g_Map_1427BC600;
extern "C" Map g_Map_1427BC480;
extern "C" Map g_Map_1427BC500;
extern "C" Map g_Map_1427BC380;
extern "C" Map g_Map_1427BC580;
extern "C" Map g_Map_1427BC680;
extern "C" Map g_Map_1427BC700;
extern "C" Map g_Map_14236D7B0;
extern "C" Map g_Map_142392920;
extern "C" Map g_Map_142391D40;
extern "C" Map g_Map_1427D1340;
extern "C" Map g_Map_1427D0FC0;
extern "C" Map g_Map_1427D11C0;
extern "C" Map g_Map_1427D1140;
extern "C" Map g_Map_1427D1040;
extern "C" Map g_Map_1427D12C0;
extern "C" Map g_Map_1427D1240;
extern "C" Map g_Map_1427D13C0;
extern "C" Map g_Map_1427D4840;
extern "C" Map g_Map_1427D10C0;
extern "C" Map g_Map_142388610;
extern "C" Map g_Map_1427BC800;
extern "C" Map g_Map_142327230;
extern "C" Map g_Map_141F257B0;
extern "C" Map g_Map_141F309D0;
extern "C" Map g_Map_141F29420;
extern "C" Map g_Map_141F2E810;
extern "C" Map g_Map_1422B4510;
extern "C" Map g_Map_141F11F50;
extern "C" Map g_Map_141F1D1D0;
extern "C" Map g_Map_141F25C90;
extern "C" Map g_Map_141F29640;
extern "C" Map g_Map_141F29760;
extern "C" Map g_Map_141F2F8C0;
extern "C" Map g_Map_141F2BCF0;
extern "C" Map g_Map_141F336F0;
extern "C" Map g_Map_141F1F790;
extern "C" Map g_Map_141F1F350;
extern "C" Map g_Map_1422CB060;
extern "C" Map g_Map_1422C6130;
extern "C" Map g_Map_1422D7C90;
extern "C" Map g_Map_142336BB0;
}

// @decomp va=0x140d38d20 symbol=InitializeServerMaps_140D38D20 status=cleaned name=ServerDataMaps::InitializeAll subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitializeServerMaps_140D38D20()
{
    Initialize(g_Map_1423A29D0);
    Initialize(g_Map_1427C3F70);
    Initialize(g_Map_1427C3FF0);
    Initialize(g_Map_14239E5B0);
    Initialize(g_Map_14239E530);
    Initialize(g_Map_1423A2C40);
    Initialize(g_Map_14239EC10);
    Initialize(g_Map_1423C9A40);
    Initialize(g_Map_14241EC20);
    Initialize(g_Map_14241ECA0);
    Initialize(g_Map_14241EEA0);
    Initialize(g_Map_14241ED20);
    Initialize(g_Map_14241EE20);
    Initialize(g_Map_14241EDA0);
    Initialize(g_Map_1427BC400);
    Initialize(g_Map_1427BC280);
    Initialize(g_Map_1427BC300);
    Initialize(g_Map_1427BC780);
    Initialize(g_Map_1427D6810);
    Initialize(g_Map_1427D6790);
    Initialize(g_Map_1427D6DE0);
    Initialize(g_Map_1427BC600);
    Initialize(g_Map_1427BC480);
    Initialize(g_Map_1427BC500);
    Initialize(g_Map_1427BC380);
    Initialize(g_Map_1427BC580);
    Initialize(g_Map_1427BC680);
    Initialize(g_Map_1427BC700);
    Initialize(g_Map_14236D7B0);
    Initialize(g_Map_142392920);
    Initialize(g_Map_142391D40);
    Initialize(g_Map_1427D1340);
    Initialize(g_Map_1427D0FC0);
    Initialize(g_Map_1427D11C0);
    Initialize(g_Map_1427D1140);
    Initialize(g_Map_1427D1040);
    Initialize(g_Map_1427D12C0);
    Initialize(g_Map_1427D1240);
    Initialize(g_Map_1427D13C0);
    Initialize(g_Map_1427D4840);
    Initialize(g_Map_1427D10C0);
    Initialize(g_Map_142388610);
    Initialize(g_Map_1427BC800);
    Initialize(g_Map_142327230);
    Initialize(g_Map_141F257B0);
    Initialize(g_Map_141F309D0);
    Initialize(g_Map_141F29420);
    Initialize(g_Map_141F2E810);
    Initialize(g_Map_1422B4510);
    Initialize(g_Map_141F11F50);
    Initialize(g_Map_141F1D1D0);
    Initialize(g_Map_141F25C90);
    Initialize(g_Map_141F29640);
    Initialize(g_Map_141F29760);
    Initialize(g_Map_141F2F8C0);
    Initialize(g_Map_141F2BCF0);
    Initialize(g_Map_141F336F0);
    Initialize(g_Map_141F1F790);
    Initialize(g_Map_141F1F350);
    Initialize(g_Map_1422CB060);
    Initialize(g_Map_1422C6130);
    Initialize(g_Map_1422D7C90);
    Initialize(g_Map_142336BB0);
}
