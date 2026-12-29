// Server world, animation, and team helper functions.
#include "tier0/platform.h"
#include "mathlib/vector.h"

extern "C" u8* g_Global_14D4EC360;
extern "C" u64 g_Global_142364EA0[];
extern "C" u8* g_Global_142319848;
extern "C" f32 g_Global_16A321F78[];

extern "C" void CBaseAnimating_LockStudioHdr(void* self);
extern "C" s32 sub_140B41320(void* hdr, const char* name);
extern "C" s32 SQVM_ScriptError(const char* fmt, ...);
extern "C" s32 sub_140BFB9C0(void* self, s32 layer, s32 act, f32 blendIn, f32 blendOut, f32 speed, bool loop);
extern "C" bool sub_140BB6920(u32 a, u32 b);
extern "C" bool sub_140C966A0(void* out, void* a1, s32 id);

static FORCEINLINE bool IsTeamBitSet(u64* bits, u32 team)
{
    if (team > 0x7Fu)
        return false;
    return (bits[team >> 6] >> (team & 0x3F)) & 1;
}

// @decomp va=0x140c967f0 symbol=Func_140C967F0 status=cleaned name=sub_140c967f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Func_140C967F0(u8* a1, s32 a2)
{
    a1[112] = 0;
    s32 v2 = 383;
    s32 v4 = 387;
    switch (a2)
    {
    case 10:
        v2 = 401;
        v4 = 405;
        break;
    case 11:
        v2 = 392;
        v4 = 396;
        break;
    case 20:
        break;
    default:
        return;
    }
    if (sub_140C966A0(a1 + 116, a1, v4) && sub_140C966A0(a1 + 136, a1, v2))
        a1[112] = 1;
}

// @decomp va=0x140dd83b0 symbol=CPlayer_Anim_PlayGesture status=cleaned name=CPlayer::Anim_PlayGesture subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPlayer_Anim_PlayGesture(u8* self, const char* activityName, f32 a3, f32 a4, f32 a5)
{
    if (!*reinterpret_cast<void**>(self + 0xFD8))
    {
        s32 idx = *reinterpret_cast<s16*>(self + 0xDE);
        u8* p = g_Global_14D4EC360;
        void* mdl = (*reinterpret_cast<void* (**)(void*, s32)>(*reinterpret_cast<u8**>(p) + 8))(p, idx);
        if (mdl)
            CBaseAnimating_LockStudioHdr(self);
    }
    void** studioHdr = *reinterpret_cast<void***>(self + 0xFD8);
    s32 activity;
    if (studioHdr && studioHdr[1])
    {
        activity = sub_140B41320(studioHdr, activityName);
        if (activity == -1)
            return SQVM_ScriptError("Invalid activity: %s", activityName);
    }
    else
    {
        activity = 0;
    }
    return sub_140BFB9C0(self, 8, activity, a3, a4, a5, true);
}

// @decomp va=0x140bb6a40 symbol=IsFriendlyTeam_Impl status=cleaned name=IsFriendlyTeam_Impl subsys=particles
extern "C" DECOMP_NOINLINE bool IsFriendlyTeam_Impl(u32 teamA, u32 teamB)
{
    if (!sub_140BB6920(teamA, teamB))
    {
        if (IsTeamBitSet(&g_Global_142364EA0[4101], teamA) && IsTeamBitSet(&g_Global_142364EA0[4101], teamB))
            return true;
        if (teamA == teamB)
            return teamA != 0 || *reinterpret_cast<s32*>(g_Global_142319848 + 108) != 0;
        if (teamA > 1 && teamB > 1)
            return true;
    }
    return false;
}

// @decomp va=0x140d02800 symbol=Func_140D02800 status=cleaned name=sub_140d02800 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32* Func_140D02800(u8* a1)
{
    u8* v1 = *reinterpret_cast<u8**>(a1 + 952);
    if (v1)
    {
        Vector vec;
        (*reinterpret_cast<void (**)(void*, s32, Vector*)>(*reinterpret_cast<u8**>(v1) + 328))(v1, 0, &vec);
        g_Global_16A321F78[2] = vec.x;
        g_Global_16A321F78[0] = vec.y;
        g_Global_16A321F78[1] = vec.z;
        return g_Global_16A321F78;
    }
    else
    {
        Vector vec = *reinterpret_cast<Vector*>(a1 + 1000);
        g_Global_16A321F78[1] = vec.y;
        g_Global_16A321F78[2] = vec.z;
        g_Global_16A321F78[0] = vec.x;
        return g_Global_16A321F78;
    }
}
