// @decomp-ltcg
#include "tier0/platform.h"

namespace ViewModelEvents
{
struct Player;
struct Entity
{
    struct Table
    {
        void* pad[170];
        Player *(*GetPlayer)(Entity*);
    } *vt;
};
struct Entry { Entity* entity; unsigned serial; byte pad[20]; };
struct ConVar { byte pad[0x6c]; int enabled; };
struct ViewModel
{
    byte pad[0x16d8];
    unsigned owner;
    byte more[0x1ac4 - 0x16dc];
    unsigned weapon;
    byte pad2[0x1b20 - 0x1ac8];
    bool hideLeft, hideRight;
};
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    union Handle { unsigned value; struct { u16 index, serial; }; };
    extern Handle g_Player_14172E9CC;
    extern bool g_Suppress_16432AAC4;
    extern ConVar* g_AllowEvents_1422E44C8;
    void Event_1409A7690(Entity*, const char*);
    void Event_1409A7570(Entity*, const char*);
    int Mode_140672250(Player*, int);
    bool Weapon_140A515E0(Entity*, int, const char*);
    void Base_1405F3D50(void*, void*, void*, int, const char*, void*, void*);
}

static DECOMP_NOINLINE bool DispatchWeaponEvent_140A5C260(Entity* weapon, ViewModel*, void* origin, void* angles, int event, const char* options)
{
    if (Weapon_140A515E0(weapon, event, options))
        return true;
    if (event == 120)
    {
        Base_1405F3D50(weapon, origin, angles, 120, options, nullptr, nullptr);
        return true;
    }
    return false;
}

static FORCEINLINE Entity* Resolve(const u32& value)
{
    if (value == ~0u)
        return nullptr;
    Entry& slot = g_Entities_141F33F58[value & 0xffffu];
    return slot.serial == value >> 16 ? slot.entity : nullptr;
}

static FORCEINLINE Entity* EventSource(u32 value)
{
    const unsigned index = value == ~0u ? 0xffff : value & 0xffffu;
    Entry& slot = g_Entities_141F33F58[index];
    return slot.serial == value >> 16 ? slot.entity : nullptr;
}

static FORCEINLINE Entity* LocalPlayer()
{
    if (g_Player_14172E9CC.value == ~0u)
        return nullptr;
    Entry& slot = g_Entities_141F33F58[g_Player_14172E9CC.index];
    return slot.serial == g_Player_14172E9CC.serial ? slot.entity : nullptr;
}

// @decomp va=0x140626ef0 symbol=ViewModelEvent_140626EF0 status=cleaned name=C_BaseViewModel::vfunc_232 subsys=client_entities
extern "C" void ViewModelEvent_140626EF0(ViewModel* self, void* origin, void* angles, int event,
                                          const char* options, void* context, void* data)
{
    auto owner = Resolve(self->owner);
    auto player = owner ? owner->vt->GetPlayer(owner) : nullptr;
    if (!player || player != reinterpret_cast<Player*>(LocalPlayer()))
        return;
    if ((event == 35 || event == 5004 || event == 40) && self->owner != ~0u)
    {
        if (auto source = EventSource(self->owner))
        {
            if (*options)
            {
                if (event == 40)
                    Event_1409A7690(source, options);
                else
                    Event_1409A7570(source, options);
            }
            return;
        }
    }
    if (Mode_140672250(player, 0) == 2)
        return;
    bool restore;
    if (g_Suppress_16432AAC4 && g_AllowEvents_1422E44C8->enabled)
    {
        restore = true;
        g_Suppress_16432AAC4 = false;
    }
    else
        restore = false;
    if (auto weapon = Resolve(self->weapon))
    {
        bool hidden = self->hideLeft || self->hideRight;
        bool flash = event == 56 || event == 59 || event == 60;
        if (!(hidden && flash) && !DispatchWeaponEvent_140A5C260(weapon, self, origin, angles, event, options))
            Base_1405F3D50(self, origin, angles, event, options, context, data);
    }
    if (restore)
        g_Suppress_16432AAC4 = true;
}
}
