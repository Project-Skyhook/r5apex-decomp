// Source Engine game/shared: LoadTurretSetting implementation.
#include "tier0/platform.h"

struct TurretSettings
{
    char names[3][80];
    float values[10];
};

extern "C" int g_SettingCount_14D4ED1EC;
extern "C" TurretSettings g_Settings_1696683F0[];
extern "C" void Error_140464C60(const char*, ...);
extern "C" void Load_140FBD980(TurretSettings*, const void*);

// @decomp va=0x140fbdf90 symbol=LoadTurretSetting_140FBDF90 status=cleaned name=LoadTurretSetting subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void LoadTurretSetting_140FBDF90(const void* data, const char* fileName)
{
    if (g_SettingCount_14D4ED1EC >= 20)
        Error_140464C60("Can't load turret setting file '%s' - already using %d of %d slots.", fileName, g_SettingCount_14D4ED1EC, 20);
    int index = g_SettingCount_14D4ED1EC;
    ++g_SettingCount_14D4ED1EC;
    TurretSettings& settings = g_Settings_1696683F0[index];
    settings.values[0] = 0.f;
    settings.values[1] = 1.f;
    settings.values[2] = 1.f;
    settings.values[3] = 1.f;
    settings.values[4] = 1.f;
    settings.values[5] = 0.f;
    settings.values[6] = 0.5f;
    settings.values[7] = 2.f;
    settings.values[8] = 0.1f;
    settings.values[9] = 0.f;
    settings.names[0][0] = 0;
    settings.names[1][0] = 0;
    settings.names[2][0] = 0;
    Load_140FBD980(&settings, data);
}
