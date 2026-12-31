#pragma once
#include "tier0/platform.h"

namespace ClientEffects
{
struct EffectSlot
{
    int handle;
    byte reserved[28];
    void* instance;
};

struct EffectCmd
{
    int handle;
    int type;
    int entIndex;
    int reserved0C;
    union
    {
        int mask;
        int controlPoint;
    };
    float offsetX;
    union
    {
        int value;
        float offsetY;
    };
    float offsetZ;
    int attachType;
    int attachment;
    byte reserved28[0x18];
};

static_assert(sizeof(EffectSlot) == 0x28, "Effect slot stride");
static_assert(sizeof(EffectCmd) == 0x40, "Effect command stride");
struct Setting { u8 reserved[0x6c]; int value; };
extern "C" EffectSlot g_EffectSlots_1647CCFD0[0x4b0];
extern "C" EffectCmd g_Commands_1647C4F38[512];
extern "C" int g_Count_1647C4F30;
extern "C" bool g_Deferred_16432AAC4;
extern "C" Setting* g_Setting_1422E44C8;
extern "C" void FlushEffects_1407FB960();
extern "C" void DevWarning_8ddb70(const char*, ...);
}
