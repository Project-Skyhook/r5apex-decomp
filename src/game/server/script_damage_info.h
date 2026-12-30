#pragma once
#include "tier0/platform.h"
#include <cstddef>
#include "mathlib/vector.h"

namespace ScriptDamage
{
struct DamageSource
{
    float scale;
    Vector direction;
    byte reserved[0x34 - 0x10];
    u16 weaponIndex;
};
struct ScriptDamageInfo
{
    void* data;
    DamageSource* source;
};
static_assert(offsetof(DamageSource, weaponIndex) == 0x34, "Damage source weapon index");
extern "C" byte g_ScriptDamageInfoType_142348D70;
extern "C" void* SQUserData_CastType(void*, const void*, const void*);
extern "C" void DevWarning_1408DDB70(const char*, ...);
}
