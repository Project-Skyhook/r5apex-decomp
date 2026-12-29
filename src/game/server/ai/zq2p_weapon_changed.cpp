// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct ShortList
{
    unsigned short items[36];
    ptrdiff_t count;

    FORCEINLINE ptrdiff_t Find(const unsigned short& key) const
    {
        for (ptrdiff_t i = 0; i < count; ++i)
        {
            if (items[i] == key)
                return i;
        }
        return -1;
    }

    FORCEINLINE void FastRemove(ptrdiff_t i)
    {
        if (count > 0)
        {
            if (i != count - 1)
                items[i] = items[count - 1];
            --count;
        }
    }

    FORCEINLINE bool Remove(const unsigned short& key)
    {
        ptrdiff_t index = Find(key);
        if (index == -1)
            return false;
        FastRemove(index);
        return true;
    }

    FORCEINLINE void Add(const unsigned short& key)
    {
        ptrdiff_t index = count++;
        items[index] = key;
    }
};
struct Weapon
{
    byte pad[0x19c8];
    unsigned short modifier;
    byte pad2[0x1db0 - 0x19ca];
    float deployDelay;
    byte pad3[0x2280 - 0x1db4];
    float minWeak, maxWeak, minStrong, maxStrong;
    byte pad4[0x2750 - 0x2290];
    int type;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct NPC
{
    struct Methods
    {
        void* slots[449];
        void (*UpdateShotRegulator)(NPC*);
    }* methods;
    byte pad[0x5ad0 - 8];
    ShortList activeActModifiers;
    byte pad2[0x5bf8 - 0x5b20];
    unsigned capabilities;
    byte pad3[0x5d28 - 0x5bfc];
    byte shotRegulator[16];
    float nextShot;
    byte pad4[0x5ea0 - 0x5d3c];
    float minWeak, maxWeak, minStrong, maxStrong;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" unsigned short g_Modifier_142371A6C, g_Modifier_142371A6E, g_Modifier_142371A8E, g_Modifier_142371A88;
extern "C" void ClearGesture_140B52BD0(NPC*);
extern "C" const unsigned short& GetWeaponModifier_14101BDB0(Weapon*);
extern "C" bool RemoveShortListItem_140F36200(ShortList*, const unsigned short&);
extern "C" void Reset_140CB7110(void*, bool, bool);
extern "C" void UpdateAccuracy_140EA2BD0(NPC*);
}

// @decomp va=0x140e99230 symbol=OnActiveWeaponChanged_140E99230 status=cleaned name=OnActiveWeaponChanged subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnActiveWeaponChanged_140E99230(NPC* npc, int, Weapon* oldWeapon, Weapon* weapon)
{
    if (oldWeapon != weapon)
        ClearGesture_140B52BD0(npc);
    if (oldWeapon && oldWeapon != weapon)
        RemoveShortListItem_140F36200(&npc->activeActModifiers, GetWeaponModifier_14101BDB0(oldWeapon));

    npc->activeActModifiers.Remove(g_Modifier_142371A6C);
    npc->activeActModifiers.Remove(g_Modifier_142371A6E);
    {
        ShortList& list = npc->activeActModifiers;
        ptrdiff_t count = list.count;
        const ptrdiff_t limit = static_cast<volatile ShortList&>(list).count;
        for (ptrdiff_t i = 0; i < count; ++i)
        {
            if (list.items[i] == g_Modifier_142371A8E)
            {
                if (i != -1 && count > 0)
                {
                    if (i != count - 1)
                    {
                        list.items[i] = list.items[count - 1];
                        count = list.count;
                    }
                    list.count = count - 1;
                }
                break;
            }
            count = limit;
        }
    }
    if (weapon)
    {
        npc->capabilities |= 0x800;
        npc->methods->UpdateShotRegulator(npc);
        float delay = weapon->deployDelay;
        npc->nextShot = gpGlobals_14D4EC368->curtime + delay;
        Reset_140CB7110(npc->shotRegulator, false, true);
        if (weapon->minWeak > 0)
            npc->minWeak = weapon->minWeak;
        if (weapon->maxWeak > 0)
            npc->maxWeak = weapon->maxWeak;
        if (weapon->minStrong > 0)
            npc->minStrong = weapon->minStrong;
        if (weapon->maxStrong > 0)
            npc->maxStrong = weapon->maxStrong;

        if (oldWeapon != weapon)
            npc->activeActModifiers.Add(GetWeaponModifier_14101BDB0(weapon));
        if (weapon->type == 5)
            npc->activeActModifiers.Add(g_Modifier_142371A88);
        else
            npc->activeActModifiers.Remove(g_Modifier_142371A88);
        if (g_Modifier_142371A6C == weapon->modifier)
            npc->activeActModifiers.Add(g_Modifier_142371A6C);
        if (g_Modifier_142371A6E == weapon->modifier)
            npc->activeActModifiers.Add(g_Modifier_142371A6E);
        if (g_Modifier_142371A8E == weapon->modifier)
            npc->activeActModifiers.Add(g_Modifier_142371A8E);
    }
    else
        npc->capabilities &= ~0x800u;
    UpdateAccuracy_140EA2BD0(npc);
}
