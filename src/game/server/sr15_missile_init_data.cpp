// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

extern "C" int sub_140B5CCB0(void* self, const char* context);
extern "C" int sub_140B5CD50(void* self, const char* context);
extern "C" void sub_140B5D0B0(void* self, bool enable);
extern "C" void sub_140B73330(void* coll, const float* mins, const float* maxs);
extern "C" void sub_140C76CE0(int mod, void* data, char* out, bool b1, bool b2, int extra);
extern "C" void sub_140D02300(void* self, const float* vel);
extern "C" void sub_140D026B0(void* self, const float* angVel);
extern "C" void sub_140FAB010(void* self);
extern "C" void sub_14119E100(void* dst, const void* src, size_t len);

extern "C" u8 g_Global_1404A81A4[];
extern "C" u8 g_Global_140FAD340[];

struct WeaponDataEntry
{
    u8 pad00[0x10];
    void* data;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float curtime;          // +0x10
    u8 pad14[0x28];
    int gameMode;           // +0x3C
    u8 pad40[0x04];
    float intervalPerTick;  // +0x44
    u8 pad48[0x30];
    u8* pEdicts;            // +0x78
};

extern "C" WeaponDataEntry* g_Global_142391238;
extern "C" CGlobalVarsBase* g_Global_14D4EC368;
extern "C" float g_Global_167215060;
extern "C" float g_Global_167215064;
extern "C" float g_Global_167215068;

struct ThinkFuncSlot
{
    void* fn;
    u8 pad08[0x10];
    int nextThinkTick;      // +0x18
    u8 pad1C[0x04];
};

static inline void NetworkStateChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        _InterlockedOr16(
            reinterpret_cast<volatile short*>(g_Global_14D4EC368->pEdicts + 2LL * idx + 64),
            0x200u);
    }
}

static inline int TimeToTicks(float t)
{
    if (t == -1.0f)
        return -1;
    return static_cast<int>((t / g_Global_14D4EC368->intervalPerTick) + 0.5f);
}

static inline int GetOrCreateThinkSlot(u8* self, const char* context)
{
    int idx = sub_140B5CCB0(self, context);
    if (idx == -1)
        idx = sub_140B5CD50(self, context);
    return idx;
}

// @decomp va=0x140faa940 symbol=Func_140FAA940 status=cleaned name=CMissile_InitWeaponData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_140FAA940(u8* self, u16 weaponIdx, int a3, int a4, const void* src)
{
    *reinterpret_cast<u16*>(self + 0x1230) = weaponIdx;
    void* data = g_Global_142391238[weaponIdx].data;
    u8 initialized = self[0x11FC];
    if (initialized && data == *reinterpret_cast<void**>(self + 0x1228) && a4 == *reinterpret_cast<int*>(self + 0x120C))
        return;

    if (initialized != 1)
    {
        NetworkStateChanged(self);
        self[0x11FC] = 1;
    }
    if (*reinterpret_cast<int*>(self + 0x1200) != a3)
    {
        NetworkStateChanged(self);
        *reinterpret_cast<int*>(self + 0x1200) = a3;
    }
    if (*reinterpret_cast<int*>(self + 0x120C) != a4)
    {
        NetworkStateChanged(self);
        *reinterpret_cast<int*>(self + 0x120C) = a4;
    }

    *reinterpret_cast<void**>(self + 0x1228) = data;
    char* dst = reinterpret_cast<char*>(self + 0x1238);
    if (src)
    {
        sub_14119E100(dst, src, 0x1150u);
    }
    else
    {
        sub_140C76CE0(
            *reinterpret_cast<int*>(self + 0x120C),
            data,
            dst,
            g_Global_14D4EC368->gameMode == 3,
            g_Global_14D4EC368->gameMode == 2,
            *reinterpret_cast<int*>(self + 0x1210));
    }

    self[0x2388] = 1;
    sub_140FAB010(self);

    float lifeTime = *reinterpret_cast<float*>(self + 0x1EF4);
    if (lifeTime > 0.0f)
    {
        *reinterpret_cast<int*>(self + 0x23C4) = static_cast<int>(((lifeTime + g_Global_14D4EC368->curtime) / g_Global_14D4EC368->intervalPerTick) + 0.5f);
        int ltIdx = GetOrCreateThinkSlot(self, "LT");
        (*reinterpret_cast<ThinkFuncSlot**>(self + 0x98))[ltIdx].fn = g_Global_1404A81A4;
        int tick = TimeToTicks(g_Global_14D4EC368->curtime);
        int ltIdx2 = GetOrCreateThinkSlot(self, "LT");
        ThinkFuncSlot* ltList = *reinterpret_cast<ThinkFuncSlot**>(self + 0x98);
        if (ltList[ltIdx2].nextThinkTick != tick)
            ltList[ltIdx2].nextThinkTick = tick;
        sub_140B5D0B0(self, tick != -1);
    }
    else
    {
        *reinterpret_cast<int*>(self + 0x23C4) = 0;
    }

    typedef u8 (*IsProjFn)(void*);
    if ((*reinterpret_cast<IsProjFn**>(self))[0x378 / 8](self))
    {
        float spdB = *reinterpret_cast<float*>(self + 0x1640);
        if (spdB >= 0.0f || *reinterpret_cast<float*>(self + 0x163C) > 0.0f)
        {
            if (spdB > 0.0f)
                *reinterpret_cast<float*>(self + 0x23EC) = spdB;
            float spdA = *reinterpret_cast<float*>(self + 0x163C);
            if (spdA > 0.0f)
                *reinterpret_cast<float*>(self + 0x23F0) = spdA;
            else
                spdA = *reinterpret_cast<float*>(self + 0x23F0);

            if (*reinterpret_cast<float*>(self + 0x23EC) != spdA)
            {
                struct Vec3 { float x, y, z; };
                Vec3 vel = *reinterpret_cast<const Vec3*>(self + 0x560);
                vel.x = 0.0f;
                vel.z = 0.0f;
                sub_140D02300(self, &vel.x);

                Vec3 angVel = *reinterpret_cast<const Vec3*>(self + 0x3E8);
                angVel.x = 0.0f;
                angVel.z = 0.0f;
                sub_140D026B0(self, &angVel.x);
            }
        }

        const float* mins = reinterpret_cast<const float*>(self + 0x1644);
        const float* maxs;
        if (g_Global_167215060 == mins[0] && g_Global_167215064 == mins[1] && g_Global_167215068 == mins[2])
        {
            maxs = reinterpret_cast<const float*>(self + 0x1650);
            if (g_Global_167215060 != maxs[0]) goto do_col;
            if (g_Global_167215064 != maxs[1]) goto do_col;
            if (g_Global_167215068 != maxs[2]) goto do_col;
            goto skip_col;
        }
        else
        {
            maxs = reinterpret_cast<const float*>(self + 0x1650);
        }
    do_col:
        sub_140B73330(self + 0x328, mins, maxs);
    skip_col:;
    }

    int pfIdx = sub_140B5CCB0(self, "PFSET");
    if (*reinterpret_cast<float*>(self + 0x1F20) > 0.0f)
    {
        if (pfIdx == -1)
            pfIdx = sub_140B5CD50(self, "PFSET");
        (*reinterpret_cast<ThinkFuncSlot**>(self + 0x98))[pfIdx].fn = g_Global_140FAD340;
        int tick = TimeToTicks(g_Global_14D4EC368->curtime);
        int pfIdx2 = GetOrCreateThinkSlot(self, "PFSET");
        ThinkFuncSlot* list = *reinterpret_cast<ThinkFuncSlot**>(self + 0x98);
        if (list[pfIdx2].nextThinkTick != tick)
            list[pfIdx2].nextThinkTick = tick;
        sub_140B5D0B0(self, tick != -1);
        return;
    }
    else
    {
        if (pfIdx == -1)
            pfIdx = sub_140B5CD50(self, "PFSET");
        (*reinterpret_cast<ThinkFuncSlot**>(self + 0x98))[pfIdx].fn = nullptr;
        int pfIdx2 = GetOrCreateThinkSlot(self, "PFSET");
        ThinkFuncSlot* list = *reinterpret_cast<ThinkFuncSlot**>(self + 0x98);
        if (list[pfIdx2].nextThinkTick != -1)
            list[pfIdx2].nextThinkTick = -1;
        sub_140B5D0B0(self, false);
    }
}
