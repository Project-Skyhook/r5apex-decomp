// Explosion_DamageDefSimple implementation.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" int sub_1408DDB70(const char* fmt, ...);
extern "C" int sub_140D48BA0(
    const float* origin,
    void* attacker,
    void* inflictor,
    float innerDmg,
    float outerDmg,
    float innerRadius,
    float outerRadius,
    int dmgFlags,
    const float* vel,
    float force,
    const void* dmgInfo,
    int soundId);

extern "C" void* g_Global_14D4EC398;
extern "C" u8* g_Global_165C4D0E0;
extern "C" int g_Global_165C4D0F8;

struct ISoundMgr_ExpVtbl
{
    u8 _pad0[64];
    int (*PrecacheSound)(void* self, bool flag, const char* name, int arg3, void* arg4);
};

// @decomp va=0x140d49db0 symbol=Explosion_DamageDefSimple_Impl status=cleaned name=Explosion_DamageDefSimple_Impl subsys=server_and_world
extern "C" DECOMP_NOINLINE int Explosion_DamageDefSimple_Impl(
    int defId,
    const float* origin,
    void* attacker,
    void* inflictor,
    const float* vel)
{
    u8* def;
    if (defId < 1 || defId >= g_Global_165C4D0F8)
    {
        sub_1408DDB70("Invalid damage def id %d", defId);
        def = g_Global_165C4D0E0;
    }
    else
    {
        def = g_Global_165C4D0E0 + 288LL * defId;
    }

    float outerRadius = *reinterpret_cast<float*>(def + 260);
    if (outerRadius <= 0.0f)
        return sub_1408DDB70("outerRadius must be greater than 0");

    int soundId = -1;
    u32 packed[2];
    if (def[168] != 0)
    {
        packed[0] = *reinterpret_cast<u32*>(def + 272);
        packed[1] = static_cast<u32>(defId);
        void* soundMgr = g_Global_14D4EC398;
        soundId = (*reinterpret_cast<ISoundMgr_ExpVtbl**>(soundMgr))->PrecacheSound(
            soundMgr,
            true,
            reinterpret_cast<const char*>(def + 168),
            -1,
            nullptr);
        outerRadius = *reinterpret_cast<float*>(def + 260);
    }
    else
    {
        packed[0] = *reinterpret_cast<u32*>(def + 272);
        packed[1] = static_cast<u32>(defId);
    }

    return sub_140D48BA0(
        origin,
        attacker,
        inflictor,
        *reinterpret_cast<float*>(def + 248),
        *reinterpret_cast<float*>(def + 252),
        *reinterpret_cast<float*>(def + 256),
        outerRadius,
        *reinterpret_cast<int*>(def + 268),
        vel,
        *reinterpret_cast<float*>(def + 264),
        packed,
        soundId);
}
