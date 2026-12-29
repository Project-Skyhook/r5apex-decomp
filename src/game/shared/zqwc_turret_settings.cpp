// Turret: client and server implementations for read turret settings.
#include "tier0/platform.h"

namespace TurretKeyValues
{
struct KeyValues
{
    byte pad[3];
    byte nameLow;
    byte pad2[0x26];
    u16 nameHigh;
};

struct SymbolTable
{
    struct Methods
    {
        void* reserved[4];
        const char* (*Name)(SymbolTable*, int);
    }* methods;
};
struct Settings
{
    char name[80], yawPoseParameter[80], pitchPoseParameter[80];
    int makeSolid;
    float mouseSensitivityModifierX, mouseSensitivityModifierY;
    float joystickSensitivityModifierX, joystickSensitivityModifierY;
    int camera_fov;
    float camera_autoExposureMin, camera_autoExposureMax, camera_autoExposureRate;
    float camera_autoExposureCompensation;
    void* targetInfo;
    void* lcd;
    void* lcdStartup;
    float camera_lcdStartupTime;
};
extern "C" SymbolTable g_Symbols_141F105C0;
extern "C" char g_Key_16A3551E0[260];
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" int ToUpper_1411BC5D8(int);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* String_140474AE0(KeyValues*, const char*, const char*);
extern "C" float Float_140474A20(KeyValues*, const char*, float);
extern "C" int Integer_1404748F0(KeyValues*, const char*, int);
extern "C" void* LoadUI_1405B9C50(const char*);
extern "C" void* LoadDisplay_1405B9BB0(const char*);

static FORCEINLINE KeyValues* Find(KeyValues* root, const char* name)
{
    g_Key_16A3551E0[0] = char(ToUpper_1411BC5D8(name[0]));
    Copy_1411BD6D0(g_Key_16A3551E0 + 1, name + 1, 259);
    g_Key_16A3551E0[259] = 0;
    return Find_1404744E0(root, g_Key_16A3551E0, false);
}

static FORCEINLINE void Read(KeyValues* root, const char* name, char (&dest)[80])
{
    if (KeyValues* key = Find(root, name))
    {
        const char* text = String_140474AE0(key, nullptr, "");
        Copy_1411BD6D0(dest, text, 80);
        dest[79] = 0;
    }
}
static FORCEINLINE void Read(KeyValues* root, const char* name, int& dest)
{
    if (KeyValues* key = Find(root, name))
        dest = Integer_1404748F0(key, nullptr, 0);
}
static FORCEINLINE void Read(KeyValues* root, const char* name, float& dest)
{
    if (KeyValues* key = Find(root, name))
        dest = Float_140474A20(key, nullptr, 0.f);
}

static FORCEINLINE void Load(Settings* settings, KeyValues* root)
{
    const char* name = root ? g_Symbols_141F105C0.methods->Name(&g_Symbols_141F105C0, (root->nameHigh << 8) | root->nameLow) : "";
    Copy_1411BD6D0(settings->name, name, 80);
    settings->name[79] = 0;
    Read(root, "yawPoseParameter", settings->yawPoseParameter);
    Read(root, "pitchPoseParameter", settings->pitchPoseParameter);
    Read(root, "makeSolid", settings->makeSolid);
    Read(root, "mouseSensitivityModifierX", settings->mouseSensitivityModifierX);
    Read(root, "mouseSensitivityModifierY", settings->mouseSensitivityModifierY);
    Read(root, "joystickSensitivityModifierX", settings->joystickSensitivityModifierX);
    Read(root, "joystickSensitivityModifierY", settings->joystickSensitivityModifierY);
    Read(root, "camera_fov", settings->camera_fov);
    Read(root, "camera_autoExposureMin", settings->camera_autoExposureMin);
    Read(root, "camera_autoExposureMax", settings->camera_autoExposureMax);
    Read(root, "camera_autoExposureRate", settings->camera_autoExposureRate);
    Read(root, "camera_autoExposureCompensation", settings->camera_autoExposureCompensation);
}

// @decomp va=0x1409fa0d0 symbol=ReadClientTurretSettings_1409FA0D0 status=cleaned name=ReadClientTurretSettings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReadClientTurretSettings_1409FA0D0(Settings* settings, KeyValues* root)
{
    Load(settings, root);
    const char* info = String_140474AE0(root, "ui_targetinfo", "");
    settings->targetInfo = *info ? LoadUI_1405B9C50(info) : nullptr;
    const char* lcd = String_140474AE0(root, "camera_lcd", "");
    settings->lcd = !*lcd ? nullptr : LoadDisplay_1405B9BB0(lcd);
    const char* startup = String_140474AE0(root, "camera_lcdStartup", "");
    settings->lcdStartup = *startup ? LoadDisplay_1405B9BB0(startup) : nullptr;
    Read(root, "camera_lcdStartupTime", settings->camera_lcdStartupTime);
}

// @decomp va=0x140fbd980 symbol=ReadServerTurretSettings_140FBD980 status=cleaned name=ReadServerTurretSettings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReadServerTurretSettings_140FBD980(Settings* settings, KeyValues* root)
{
    Load(settings, root);
}
}



