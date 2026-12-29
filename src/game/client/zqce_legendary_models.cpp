// Client set legendary models.
#include "tier0/platform.h"
#include <string.h>

namespace ClientLegendaryModels
{
struct WeaponInfo
{
    u8 pad[6];
    char name[80];
    u8 gap[0x579d8 - 86];
    char view[8][256];
    char world[8][256];
};
extern "C" WeaponInfo* FindWeapon_1408E3B70(const char*);
extern "C" void PrecacheWeapon_1405C37E0(const char*);
struct ModelSystem
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Precache(const char*) = 0;
};
extern "C" ModelSystem* g_Models_14D413E20;
extern "C" void ReportError_1408DDB70(const char*, ...);
}
using namespace ClientLegendaryModels;

// @decomp va=0x1408d5a40 symbol=SetLegendaryModels_1408D5A40 status=cleaned name=SetLegendaryModels subsys=client_entities
extern "C" DECOMP_NOINLINE void SetLegendaryModels_1408D5A40(
    const char* weapon, int index, const char* view, const char* world)
{
    if (!weapon || !*weapon)
    {
        ReportError_1408DDB70("Weapon name for setting legendary model is invalid!");
        return;
    }

    WeaponInfo* info = FindWeapon_1408E3B70(weapon);
    if (!info)
    {
        PrecacheWeapon_1405C37E0(weapon);
        info = FindWeapon_1408E3B70(weapon);
        if (!info)
        {
            ReportError_1408DDB70(" Could not find weapon info for %s. Trying to set legendary models for weapon. ", weapon);
            return;
        }
    }

    if (!view || !world)
    {
        ReportError_1408DDB70(" Model names not defined while setting legendary models for %s. World model name: %s ; View model name : %s ", weapon, world, view);
        return;
    }
    if (index >= 8)
    {
        ReportError_1408DDB70(" Legendary index invalid. Trying to set for index %d when max is %d. ", index, 8);
        return;
    }
    if (*view)
        g_Models_14D413E20->Precache(view);
    if (*world)
        g_Models_14D413E20->Precache(world);
    if (strlen(view) > 256 || strlen(world) > 256)
        ReportError_1408DDB70("Model name too long. Setting legendary model for weapon %s.", info->name);
    strcpy(info->view[index], view);
    strcpy(info->world[index], world);
}
