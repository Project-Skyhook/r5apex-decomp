// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity state helpers: team assignment, highlight index, timers, and collision flags.
// ---------------------------------------------------------------------------

#include <intrin.h>
namespace
{
struct Globals { u8 reserved[16]; int frame; u8 gap[20]; float time; };
struct Highlight { u8 reserved[0x278]; u32 slots[8]; };
struct TeamState { u8 reserved[0x2ec]; int frame; u8 gap[0x24]; u32 mask; };
struct Timer { u8 reserved[0x730]; bool paused; u8 gap[0x105f]; float start, end; };
struct Entity;
struct Entry { Entity* entity; u32 serial; u8 reserved[20]; };
struct WeaponData { u8 gap[0x264]; int category; };
struct WeaponInfo { u8 gap[16]; WeaponData* data; };
struct Methods { void* gap[260]; bool (*accept)(Entity*, Entity*, int); };
struct Inventory { u8 reserved[8]; u32 normal[9], offhand[6]; };
struct Entity
{
    Methods* methods;
    u32 handle;
    u8 gap1[0x10c];
    u32 parent;
    u8 gap2[0x278];
    u32 flags;
    u8 gap3[0x140];
    int type;
    u32 contents;
    u8 gap4[0x508];
    u64 channels;
    u8 gap5[0xcc0];
    Inventory inventory;
    u8 gap6[0x12e4];
    u16 weaponIndex;
};
struct StringTable;
struct StringMethods
{
    void* reserved;
    void* (*lookup)(StringTable*, int);
    void* gap;
    const char* (*text)(StringTable*, void*);
};
struct StringTable { StringMethods* methods; };
struct Named { u8 reserved[0x90]; short id; };
}

extern "C" Globals* Globals_14171F448;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" const char BadContext_141433EF0[];
extern "C" Entry Entries_141F33F58[];
extern "C" WeaponInfo* Weapons_142327DE8;
extern "C" void Update_140621D70(Entity*);
extern "C" Entity* Owner_1407DBCC0(Entity*);
extern "C" void Notify_140A1A790(Entity*, Entity*);
extern "C" StringTable* Table_14D413E20;
extern "C" const char Empty_141324120[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        auto& entry = Entries_141F33F58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x1407d5760 symbol=ClientState_SetTeams status=cleaned name=ClientState_SetTeams subsys=animation
extern "C" DECOMP_NOINLINE void ClientState_SetTeams(TeamState* self, u32 mask)
{
    Globals* globals = Globals_14171F448;
    self->mask = mask;
    u32 frame;
    _addcarry_u32(0, globals->frame, 0, &frame);
    self->frame = frame;
}

// @decomp va=0x1407d5110 symbol=ClientState_HighlightIndex status=cleaned name=ClientState_HighlightIndex subsys=animation
extern "C" DECOMP_NOINLINE int ClientState_HighlightIndex(Highlight* self, int index)
{
    if (u32(index) <= 7)
    {
        u32 packed;
        _addcarry_u32(0, self->slots[index], 0, &packed);
        return (packed >> 24) & 63;
    }
    Error_1408DDB70(BadContext_141433EF0, 8, index);
    return 0;
}

// @decomp va=0x1407d1f40 symbol=ClientState_ClearTimer status=cleaned name=ClientState_ClearTimer subsys=animation
extern "C" DECOMP_NOINLINE void ClientState_ClearTimer(Timer* self)
{
    self->start = self->end = 0;
}

// @decomp va=0x1407d6b70 symbol=ClientState_CanCollide status=cleaned name=ClientState_CanCollide subsys=animation
extern "C" DECOMP_NOINLINE bool ClientState_CanCollide(Entity* self, Entity* other, int, u32 mask)
{
    if ((mask & 0xeb0000) && !(self->contents & mask))
        return false;
    if (self->type == 1 && !(mask & 0x4000000))
        return false;
    if (other)
    {
        u64 channels;
        _addcarry_u64(0, other->channels, 0, &channels);
        if (!(self->channels & channels))
            return false;
    }
    return true;
}

// @decomp va=0x1407dfce0 symbol=ClientState_GrenadeUpdate status=cleaned name=C_BaseGrenade::vfunc_122 subsys=animation
extern "C" DECOMP_NOINLINE void ClientState_GrenadeUpdate(Entity* self)
{
    Update_140621D70(self);
    u32 flags;
    _addcarry_u32(0, self->flags >> 18, 0, &flags);
    if (flags & 1)
    {
        if (Entity* owner = Owner_1407DBCC0(self))
            Notify_140A1A790(owner, self);
    }
}

// @decomp va=0x1407dbdb0 symbol=ClientState_Name status=cleaned name=ClientState_Name subsys=animation
extern "C" DECOMP_NOINLINE const char* ClientState_Name(Named* self)
{
    int id;
    _addcarry_u32(0, self->id, 0, reinterpret_cast<u32*>(&id));
    if (id > 0)
    {
        void* entry = Table_14D413E20->methods->lookup(Table_14D413E20, id);
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(entry), 0, &address);
        if (address)
            return Table_14D413E20->methods->text(Table_14D413E20, reinterpret_cast<void*>(address));
    }
    return Empty_141324120;
}

// @decomp va=0x1407cf3d0 symbol=ClientState_Category1 status=cleaned name=ClientState_Category1 subsys=animation
extern "C" DECOMP_NOINLINE Entity* ClientState_Category1(Entity* self)
{
    for (s64 slot = 0; slot < 9; ++slot)
    {
        int i = int(slot);
        if (u32(i) >= 9)
            continue;
        u32 handle = self->inventory.normal[i];
        if (handle == ~0u)
            continue;
        Entry& entry = Entries_141F33F58[u16(handle)];
        if (entry.serial != handle >> 16)
            continue;
        Entity* weapon = entry.entity;
        if (weapon && Weapons_142327DE8[weapon->weaponIndex].data->category == 1 &&
            self->methods->accept(self, weapon, 0))
            return weapon;
    }
    return nullptr;
}

// @decomp va=0x1407d09f0 symbol=ClientState_Category2 status=cleaned name=ClientState_Category2 subsys=animation
extern "C" DECOMP_NOINLINE Entity* ClientState_Category2(Entity* self)
{
    for (s64 slot = 0; slot < 9; ++slot)
    {
        int i = int(slot);
        if (u32(i) >= 9)
            continue;
        u32 handle = self->inventory.normal[i];
        if (handle == ~0u)
            continue;
        Entry& entry = Entries_141F33F58[u16(handle)];
        if (entry.serial != handle >> 16)
            continue;
        Entity* weapon = entry.entity;
        if (weapon && Weapons_142327DE8[weapon->weaponIndex].data->category == 2 &&
            self->methods->accept(self, weapon, 0))
            return weapon;
    }
    return nullptr;
}

// @decomp va=0x1407d9d70 symbol=ClientState_ParentFlag status=cleaned name=ClientState_ParentFlag subsys=animation
extern "C" DECOMP_NOINLINE bool ClientState_ParentFlag(Entity* self)
{
    while (self)
    {
        u32 flags;
        _addcarry_u32(0, self->flags >> 7, 0, &flags);
        if (flags & 1)
            return true;
        u32 handle = self->parent;
        if (handle == ~0u)
            break;
        self = Resolve(handle);
        _ReadWriteBarrier();
    }
    return false;
}
