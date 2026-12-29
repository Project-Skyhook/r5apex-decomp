// Server AI can shoot cover and check ground speed.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Weapon
{
    byte pad[0x221d];
    bool allowCover;
};
struct Entry
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
struct Handle
{
    unsigned value;

    void* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};
struct Inventory
{
    byte pad[0x44];
    Handle active;
};
struct Navigator
{
    byte pad[24];
    int type;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x190c];
    float coverTime;
    byte pad2[0x1e10 - 0x1910];
};
struct NPC
{
    struct Methods
    {
        void* slots[331];
        Inventory* (*GetInventory)(NPC*);
        void* pad[426 - 332];
        const Vector* (*LastKnown)(NPC*);
        const Vector* (*LastSeen)(NPC*);
    }* methods;
    byte pad[0x3c4 - 8];
    Handle ground;
    byte pad2[0x470 - 0x3c8];
    float speed;
    byte pad3[0x5b40 - 0x474];
    int settings;
    byte pad4[0x5bfc - 0x5b44];
    unsigned flags;
    byte pad5[0x5c28 - 0x5c00];
    Navigator* navigator;
    byte pad6[0x5f30 - 0x5c30];
    void* shootingCover;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" float LastTime_140EA47B0(NPC*);
}

// @decomp va=0x140e8f650 symbol=CanShootCover_140E8F650 status=cleaned name=CanShootCover subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanShootCover_140E8F650(NPC* npc, bool force)
{
    float duration = g_Settings_165E4B850[npc->settings].coverTime;
    if (0.0f >= duration)
        return false;
    Weapon* weapon = static_cast<Weapon*>(npc->methods->GetInventory(npc)->active.Get());
    if (weapon && !weapon->allowCover)
        return false;
    if ((npc->flags & 0x2000000) && (force || npc->shootingCover))
        duration *= 2.0f;
    if (!(gpGlobals_14D4EC368->curtime - LastTime_140EA47B0(npc) < duration))
        return false;
    {
        const Vector* seen = npc->methods->LastSeen(npc);
        const Vector* known = npc->methods->LastKnown(npc);
        float x = seen->x - known->x, y = seen->y - known->y, z = seen->z - known->z;
        return y * y + x * x + z * z < 160000.0f;
    }
}

// @decomp va=0x140e8fc40 symbol=CheckGroundSpeed_140E8FC40 status=cleaned name=CheckGroundSpeed subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckGroundSpeed_140E8FC40(NPC* npc)
{
    if (npc->navigator->type != 0)
        return false;
    if (npc->ground.Get())
        return false;
    return !(npc->speed < 250.0f);
}
