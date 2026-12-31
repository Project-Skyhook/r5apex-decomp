#include "tier0/platform.h"

namespace
{
struct Player
{
    byte reserved[0x1784];
    FORCEINLINE int* AttachmentIds() { return reinterpret_cast<int*>(this + 1); }
};

struct WeaponSettings
{
    byte reserved[0x284];
    int attachmentIndex;
    byte gap[0x578a4 - 0x288];
    struct Mode { bool enabled; byte reserved[255]; };
    FORCEINLINE Mode* Modes() { return reinterpret_cast<Mode*>(this + 1); }
};

struct Weapon
{
    byte reserved[0x1320];
    int slot;
    int mode;
    byte gap[0x15a8 - 0x1328];
    WeaponSettings* settings;
    byte gap2[0x2776 - 0x15b0];
    u16 overrideFlags;
    byte gap3[0x2934 - 0x2778];
    int attachments[4];
    int defaultAttachment;

    FORCEINLINE bool HasOverride(int index) const
    {
        return (index >= 0 && settings->Modes()[index].enabled) || overrideFlags;
    }

    FORCEINLINE int Attachment(int index) const
    {
        return HasOverride(index) ? attachments[slot] : defaultAttachment;
    }
};
extern "C" Weapon* FindActive_140B54880(Player*);
}

// @decomp va=0x140b58990 symbol=Weapon_GetAttachmentId_140B58990 status=cleaned name=GetAttachmentId subsys=particles
extern "C" DECOMP_NOINLINE int Weapon_GetAttachmentId_140B58990(Player* player)
{
    Weapon* weapon = FindActive_140B54880(player);
    if (!weapon)
        goto fallback;
    {
        const int index = weapon->mode;
        if (weapon->HasOverride(index))
            return weapon->Attachment(index);
        int id = player->AttachmentIds()[weapon->settings->attachmentIndex];
        if (id != -1)
            return id;
    }
fallback:
    return player->AttachmentIds()[0];
}
