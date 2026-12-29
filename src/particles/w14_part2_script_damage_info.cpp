// Side A particles: C_ScriptDamageInfo death package flag accessor

#include "tier0/platform.h"

namespace ScriptDamageInfo_W14
{
struct DamageInfo
{
    f32 magnitude;     // +0x00
    f32 dirX;          // +0x04
    f32 dirY;          // +0x08
    f32 dirZ;          // +0x0C
    u8 pad10[0x24];
    u16 deathPackage;  // +0x34
};

struct ScriptDamageInfoHandle
{
    DamageInfo* mutableInfo;     // +0x00
    const DamageInfo* constInfo; // +0x08
};

struct DeathPkgEntry
{
    u8 pad00[0x10];
    const char* data;            // +0x10
};
static_assert(sizeof(DeathPkgEntry) == 0x18, "DeathPkgEntry size");

extern "C" u8 g_ScriptDamageInfoType_142348D70;
extern "C" DeathPkgEntry* g_DeathPkgTable_142391248;

extern "C" ScriptDamageInfoHandle* SqGetUserData_141056980(void* vm, void* obj, void* typeTag);
extern "C" void SqThrowError_1408DDB70(const char* fmt, ...);
extern "C" u16 GetInvalidDeathPkg_140C73030();

static FORCEINLINE ScriptDamageInfoHandle* GetHandle(void* obj)
{
    if (!obj)
        return nullptr;
    return SqGetUserData_141056980(obj, obj, &g_ScriptDamageInfoType_142348D70);
}

static const char s_NotDamageInfo[] = "first parameter is not a ScriptDamageInfo object";

} // namespace ScriptDamageInfo_W14

using namespace ScriptDamageInfo_W14;

// @decomp va=0x140bb32d0 symbol=ScriptDamageInfo_GetDeathPkgFlag_140BB32D0 status=cleaned name=sub_140bb32d0 subsys=particles
extern "C" DECOMP_NOINLINE u8 ScriptDamageInfo_GetDeathPkgFlag_140BB32D0(void* obj)
{
    ScriptDamageInfoHandle* h = GetHandle(obj);
    if (!h)
    {
        SqThrowError_1408DDB70(s_NotDamageInfo);
        return 0;
    }
    const DamageInfo* info = h->constInfo;
    if (info)
    {
        u16 id = info->deathPackage;
        if (id != GetInvalidDeathPkg_140C73030())
        {
            const char* p = g_DeathPkgTable_142391248[id].data;
            if (p)
                return static_cast<u8>(p[0x26D]);
        }
    }
    return 0;
}
