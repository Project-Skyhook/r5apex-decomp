// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace WeaponCharge
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}


struct Weapon
{
    byte pad[0x1234];
    int state;
    byte pad2[0x153c - 0x1238];
    float start, end;
    byte pad3[0x1551 - 0x1544];
    bool charging;
    byte pad4[0x16b0 - 0x1552];
    void* callback;
    byte pad5[0x1ca4 - 0x16b8];
    float chargeTime;
    byte pad6[0x1ccc - 0x1ca8];
    bool autoFire;
    byte pad7[0x2244 - 0x1ccd];
    float minTime, maxTime;
    byte pad8[0x2298 - 0x224c];
    float delay, interval;
};
struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
struct Inventory
{
    byte pad[0x44];
    unsigned activeWeapon;

    Weapon* GetWeapon() const;
};
struct NPC
{
    struct Methods
    {
        void* pad[218];
        bool (*CanAim)(NPC*, bool);
        void* pad2[331 - 219];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0xdc0 - 8];
    bool scripted;
    byte pad2[0x5b40 - 0xdc1];
    int settings;
    byte pad3[0x5d38 - 0x5b44];
    float nextShot;
    byte pad4[0x5d48 - 0x5d3c];
    float lastCharge;
};
struct Globals
{
    byte pad[16];
    float curtime;
    byte pad2[0x28 - 20];
    float serverTime;
};
struct Random
{
    struct Methods
    {
        void (*Seed)(Random*, int);
        void* reserved;
        float (*RandomFloat)(Random*, float, float);
    }* methods;
};
struct Settings
{
    byte pad[0x1920];
    bool stop;
    byte pad2[0x1e10 - 0x1921];
};
struct Variant
{
    void* object;
    int reserved;
    int type;
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Random g_Random_14241D000;
extern "C" Settings* g_Settings_165E4B850;
extern "C" int g_Seed_141725118, g_Channel_14172C9EC;
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void Pause_140D09B10(NPC*, float, float, float);
extern "C" int Seed_140C40FC0(int, int, int);
extern "C" void* ScriptInstance_140B5EB70(Weapon*);
extern "C" void RunScript_141055BF0(void*, void*, Variant*, int, void*, void*);
extern "C" void SetCharge_141008E50(Weapon*, bool, bool);

__forceinline Weapon* Inventory::GetWeapon() const
{
    if (activeWeapon == ~0u)
        return nullptr;
    Entry& entry = g_Entities_14241F1A8[activeWeapon == ~0u ? 65535 : int(activeWeapon & 65535)];
    return entry.serial == activeWeapon >> 16 ? entry.entity : nullptr;
}

// The lookup keeps the charge window test local to the weapon.
static __forceinline bool InChargeWindow_140FEAB90(Weapon* weapon)
{
    bool started = weapon->start > weapon->end && weapon->start != 0.0f;
    if (!weapon->autoFire)
        return started;
    return weapon->chargeTime > gpGlobals_14D4EC368->serverTime - weapon->start ||
        (!(weapon->chargeTime > 0.0f) && started);
}

static DECOMP_NOINLINE bool IsCharging_141013440(Weapon* weapon)
{
    return weapon->state == 5 || weapon->state == 6 || InChargeWindow_140FEAB90(weapon) || weapon->charging;
}
extern "C" __declspec(dllexport) bool KeepChargeWindow(Weapon* weapon)
{
    return IsCharging_141013440(weapon);
}

// @decomp va=0x140e999d0 symbol=UpdateWeaponCharge_140E999D0 status=cleaned name=UpdateWeaponCharge subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool UpdateWeaponCharge_140E999D0(NPC* npc)
{
    Weapon* weapon = npc->methods->GetInventory(npc)->GetWeapon();
    if (weapon)
    {
        float delay = weapon->delay;
        float interval = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(delay), _mm_load_ss(&weapon->interval)));
        if (delay > 0 && gpGlobals_14D4EC368->curtime > npc->lastCharge + interval)
        {
            npc->lastCharge = gpGlobals_14D4EC368->curtime;
            float next = gpGlobals_14D4EC368->curtime + delay;
            if (next > npc->nextShot)
                npc->nextShot = next;
            if (g_Settings_165E4B850[npc->settings].stop && npc->methods->CanAim(npc, true))
                Pause_140D09B10(npc, 0, 0, 0.3f);
            if (weapon->callback)
            {
                if (g_Seed_141725118 != -1)
                    g_Random_14241D000.methods->Seed(&g_Random_14241D000, Seed_140C40FC0(g_Seed_141725118, g_Channel_14172C9EC, 0));
                Variant arg;
                void* instance = ScriptInstance_140B5EB70(weapon);
                u64 empty = ByteOffset(0);
                arg.type = 0x230000;
                arg.object = instance;
                void* vm = g_ScriptVM_14D4EA680;
                RunScript_141055BF0(vm, const_cast<void* volatile&>(weapon->callback), &arg, int(empty + 1), reinterpret_cast<void*>(empty), reinterpret_cast<void*>(empty));
            }
            return true;
        }
        if (weapon->chargeTime != 0 && weapon->maxTime > 0)
        {
            bool wait = true;
            if (IsCharging_141013440(weapon))
            {
                if (gpGlobals_14D4EC368->curtime > npc->nextShot)
                {
                    wait = false;
                    SetCharge_141008E50(weapon, false, true);
                }
            }
            else
            {
                float time = weapon->minTime;
                if (!npc->scripted)
                    time = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, weapon->minTime, weapon->maxTime);
                float next = gpGlobals_14D4EC368->curtime + time;
                if (next > npc->nextShot)
                    npc->nextShot = next;
                SetCharge_141008E50(weapon, true, true);
            }
            return wait;
        }
    }
    return false;
}

}
