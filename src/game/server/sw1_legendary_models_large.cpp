// Server set legendary models.
#include "tier0/platform.h"
#include <string.h>

namespace LegendaryModels
{
struct WeaponInfo
{
    u8 pad[6];
    char name[80];
    u8 gap[0x570a4 - 86];
    char view[8][256];
    char world[8][256];
};
extern "C" WeaponInfo* FindWeapon_140C72F60(const char*);
extern "C" void PrecacheWeapon_140E390F0(const char*);
extern "C" void PrecacheModel_140CFDCC0(const char*);
extern "C" void ReportError_1408DDB70(const char*, ...);
}
using namespace LegendaryModels;

// @decomp va=0x140c68bb0 symbol=SetLegendaryModels_140C68BB0 status=cleaned name=SetLegendaryModels subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLegendaryModels_140C68BB0(
    const char* weapon, int index, const char* view, const char* world)
{
    if (!weapon || !*weapon)
    {
        ReportError_1408DDB70("Weapon name for setting legendary model is invalid!");
        return;
    }

    WeaponInfo* info = FindWeapon_140C72F60(weapon);
    if (!info)
    {
        PrecacheWeapon_140E390F0(weapon);
        info = FindWeapon_140C72F60(weapon);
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
        PrecacheModel_140CFDCC0(view);
    if (*world)
        PrecacheModel_140CFDCC0(world);
    if (strlen(view) > 256 || strlen(world) > 256)
        ReportError_1408DDB70("Model name too long. Setting legendary model for weapon %s.", info->name);
    strcpy(info->view[index], view);
    strcpy(info->world[index], world);
}
