#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_NPC_SentryTurret::vfunc_232 (TurretEvent).
// ---------------------------------------------------------------------------

namespace Sentry
{
struct Inventory
{
    byte pad[0x44];
    unsigned active;
};
struct Turret
{
    struct Functions
    {
        void *pad[265];
        Inventory *(*GetInventory)(Turret*);
    } *vt;
    byte pad[0x19e9 - 8];
    bool enabled;
    byte pad2[0x1a34 - 0x19ea];
    int config;
    byte pad3[0x20];
    int next;
};
struct Config
{
    byte pad[0x17c8];
    int count;
    int attachments[191];
};
struct Weapon
{
    byte pad[0x1a44];
    int alternate;
    byte pad2[0x2880 - 0x1a48];
    const char *effects[13];
};
struct Entry
{
    Weapon *entity;
    unsigned serial;
    byte pad[20];
};

extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern Config *g_Config_16570C5C0;
    void BaseEvent_140602850(Turret*, void*, void*, int, const char*, void*, void*);
    void Effect_140A00B50(Weapon*, const char*, const char*, int, int, int, bool, bool, int);
}

// @decomp va=0x140640510 symbol=TurretEvent_140640510 status=cleaned name=C_NPC_SentryTurret::vfunc_232 subsys=client_entities
extern "C" void TurretEvent_140640510(Turret *turret, void *origin, void *angles, int event,
                                     const char *options, void *context, void *data)
{
    if (event != 16 && event != 18 && event != 105)
    {
        if (event != 55)
            return BaseEvent_140602850(turret, origin, angles, event, options, context, data);
        turret->enabled = *options == '1';
        return;
    }

    unsigned handle = turret->vt->GetInventory(turret)->active;
    if (handle == ~0u)
        return;
    Entry& entry = g_Entities_141F33F58[(u16)handle];
    Weapon *weapon = entry.serial == (handle >> 16) ? entry.entity : nullptr;
    if (!weapon)
        return;

    Config& cfg = g_Config_16570C5C0[turret->config];
    int attachment = cfg.attachments[turret->next++];
    if (turret->next >= cfg.count)
        turret->next = 0;

    const char *first, *second;
    if (weapon->alternate > 0 && ((turret->next - 1) & 1))
    {
        first = weapon->effects[12];
        second = weapon->effects[4];
    }
    else
    {
        first = weapon->effects[8];
        second = weapon->effects[0];
    }
    if (*first)
        Effect_140A00B50(weapon, "", first, -1, attachment, -1, false, false, 0);
    if (*second)
        Effect_140A00B50(weapon, "", second, -1, attachment, -1, false, false, 0);
}
}
