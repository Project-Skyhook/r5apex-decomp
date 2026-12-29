// @decomp-flags /fp:precise
// Weapon sound band state update and loop transition helper.
#include "tier0/platform.h"

extern "C" void sub_140C79FD0(void* weapon, u16 sndId);
extern "C" bool sub_140FFAFB0(void* weapon);
extern "C" bool sub_140FFD790(void* weapon);
extern "C" void sub_141010310(void* weapon, const char* snd1, const char* snd2, bool flag);
extern "C" void sub_141010570(void* weapon, const char* snd1, const char* snd2);
extern "C" bool sub_14101C430(void* weapon);
extern "C" bool sub_14101E070(void* weapon);

struct CEntInfo
{
    u8* m_pEntity;
    u32 m_SerialNumber;
    u8 pad0C[0x24];
};

struct CGlobalVarsBase
{
    u8 pad0[0x10];
    float curtime;      // +0x10 (16)
    u8 pad14[0x14];
    float frameTime;    // +0x28 (40)
};

struct SoundNode
{
    u8 pad0[0x08];
    SoundNode* next;    // +0x08
    u8 pad10[0x08];
    u8* ent;            // +0x18 (24)
};

extern "C" char g_Global_141324120[];
extern "C" CEntInfo g_Global_14241F1A8[];
extern "C" CGlobalVarsBase* g_Global_14D4EC368;
extern "C" SoundNode* g_Global_14D4ED1C0;
extern "C" float g_Global_14D4ED1E8;
extern "C" float g_Global_169582EE8;
extern "C" u8 g_Global_169582EEC;

// @decomp va=0x141010750 symbol=Func_141010750 status=cleaned name=sub_141010750 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_141010750(u8* weapon)
{
    if (sub_140FFD790(weapon))
        return;

    float tolerance = 0.0f;
    float speedF;
    if (g_Global_169582EEC)
    {
        speedF = g_Global_169582EE8;
    }
    else
    {
        speedF = g_Global_14D4ED1E8;
        if (speedF == 0.0f)
            speedF = g_Global_14D4EC368->curtime;
    }
    double speed = speedF;

    u32 ownerHandle = *reinterpret_cast<u32*>(weapon + 4592);
    u8* owner;
    if (ownerHandle == 0xFFFFFFFFu)
    {
        owner = nullptr;
    }
    else
    {
        CEntInfo* s = &g_Global_14241F1A8[static_cast<u16>(ownerHandle)];
        if (s->m_SerialNumber != static_cast<u16>(ownerHandle >> 16))
        {
            owner = nullptr;
        }
        else
        {
            owner = s->m_pEntity;
            if (owner && !owner[1177])
            {
                float t = g_Global_14D4EC368->frameTime;
                if (t >= *reinterpret_cast<float*>(owner + 5556) && *reinterpret_cast<float*>(owner + 5560) >= t)
                {
                    if (weapon[10600])
                    {
                        if (weapon[10601])
                            sub_140C79FD0(weapon, 0x229u);
                        else
                            sub_140C79FD0(weapon, 0x22Fu);
                    }
                    return;
                }
            }
        }
    }

    if (sub_140FFAFB0(weapon))
    {
        for (SoundNode* node = g_Global_14D4ED1C0; node; node = node->next)
            node->ent = owner;
    }

    if (sub_14101C430(weapon))
        tolerance = 0.1f;

    bool inBand = (speed >= *reinterpret_cast<float*>(weapon + 10604))
               && ((tolerance + *reinterpret_cast<float*>(weapon + 10608)) >= speed);

    bool suppress = false;
    if (weapon[10601])
    {
        int actId = *reinterpret_cast<int*>(weapon + 4636);
        if (actId == 240 || static_cast<u32>(actId - 484) <= 8 || static_cast<u32>(actId - 593) <= 7)
            suppress = true;
    }
    else if (owner)
    {
        typedef bool (*IsPlayerFn)(void*);
        if ((*reinterpret_cast<IsPlayerFn**>(owner))[744 / 8](owner) && !*reinterpret_cast<int*>(weapon + 6164))
        {
            int mask = (*reinterpret_cast<int*>(weapon + 10544) == 1) ? 196608 : 1;
            if ((mask & *reinterpret_cast<int*>(owner + 24796)) != 0 && *reinterpret_cast<int*>(weapon + 4660) == 9)
                if (sub_14101E070(weapon))
                    suppress = true;
        }
    }

    if (inBand)
    {
        const char* snd1 = g_Global_141324120;
        bool switched = false;
        const char* snd1Arg = g_Global_141324120;
        const char* snd2 = g_Global_141324120;
        const char* snd2Arg = g_Global_141324120;

        if (weapon[10599])
        {
            if (*reinterpret_cast<int*>(weapon + 10616) != *reinterpret_cast<int*>(weapon + 10612))
            {
                weapon[10599] = 0;
                sub_140C79FD0(weapon, 0x22Cu);
                const char* wasSound = *reinterpret_cast<const char**>(weapon + 8344);
                if (*wasSound)
                {
                    bool netOpt = sub_140FFD790(weapon);
                    sub_141010310(weapon, wasSound, g_Global_141324120, !netOpt);
                }
            }
        }

        if (!weapon[10599])
        {
            snd1 = *reinterpret_cast<const char**>(weapon + 8328);
            snd2 = *reinterpret_cast<const char**>(weapon + 8336);
            *reinterpret_cast<int*>(weapon + 10616) = *reinterpret_cast<int*>(weapon + 10612);
            weapon[10599] = 1;
            switched = true;
        }

        bool needPlay = switched;
        if (!weapon[10600])
        {
            weapon[10600] = 1;
            typedef bool (*IsPlayerFn)(void*);
            bool notPlayer = !owner || !(*reinterpret_cast<IsPlayerFn**>(owner))[744 / 8](owner);
            weapon[10601] = notPlayer;
            if (notPlayer)
            {
                snd1Arg = *reinterpret_cast<const char**>(weapon + 8304);
                snd2Arg = *reinterpret_cast<const char**>(weapon + 8312);
            }
            else
            {
                snd1Arg = *reinterpret_cast<const char**>(weapon + 8352);
                snd2Arg = *reinterpret_cast<const char**>(weapon + 8360);
            }
            needPlay = true;
        }
        if (needPlay)
        {
            sub_141010570(weapon, snd1, snd1Arg);
            sub_141010570(weapon, snd2, snd2Arg);
        }
    }
    else if (speed > (tolerance + *reinterpret_cast<float*>(weapon + 10608))
        && (*reinterpret_cast<int*>(weapon + 5468) <= 0 || *reinterpret_cast<int*>(weapon + 5472) < 1)
        && !suppress)
    {
        bool stopped = false;
        const char* snd = g_Global_141324120;
        const char* arg = g_Global_141324120;
        if (weapon[10599])
        {
            weapon[10599] = 0;
            sub_140C79FD0(weapon, 0x22Cu);
            snd = *reinterpret_cast<const char**>(weapon + 8344);
            stopped = true;
        }
        bool play = stopped;
        if (weapon[10600])
        {
            u16 sndId = (!weapon[10601]) ? 559 : 553;
            weapon[10600] = 0;
            sub_140C79FD0(weapon, sndId);
            if (weapon[10601])
                arg = *reinterpret_cast<const char**>(weapon + 8320);
            else
                arg = *reinterpret_cast<const char**>(weapon + 8368);
            play = true;
        }
        if (play)
            sub_141010570(weapon, snd, arg);
    }

    for (SoundNode* node = g_Global_14D4ED1C0; node; node = node->next)
        node->ent = nullptr;
}
