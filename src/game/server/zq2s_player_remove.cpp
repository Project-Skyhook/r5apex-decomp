// @decomp-flags /fp:precise
#include <intrin.h>
namespace PlayerCleanup
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    template<class T = int>
    __forceinline Player* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? T(65535) : T(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Player
{
    char pad[0x40];
    char network[0x18];
    short index;
    char gap[0x594 - 0x5a];
    int team;
    char gap2[0x11f0 - 0x598];
    Handle owner;
    char gap3[0x6120 - 0x11f4];
    Handle vehicle;
    char gap4[0x6924 - 0x6124];
    Handle blocker;
    char gap5[0x77d4 - 0x6928];
    Handle linked[4];
    int count;
    char gap6[0x7a80 - 0x77e8];
    Handle first, second;
    char gap7[0x7b60 - 0x7a88];
    int active;
    __forceinline void Clear(Handle& handle)
    {
        if (handle.Get())
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            handle.value = ~0u;
        }
    }
};
struct Team
{
    struct Methods { void* pad[0x8e0/8]; void (*Remove)(Team*, Player*); };
    Methods* methods;
};
extern Team** g_Teams_165C56460;
extern int g_Count_165C56478;
extern void Stop_140BFDF70(Player*);
extern void Reset_140DD3F80(Player*);
extern void Remove_140E37010(void*);
extern void Exit_140E3D290(Player*);
extern void Unlink_140E3D810(Player*, Player*);
extern void Detach_140DDD200(Player*, Player*);
extern "C" void ClearInventory_140CD5400(Player*);
inline Team* GetTeam(int id)
{
    if (id >= 0 && id < g_Count_165C56478)
        return g_Teams_165C56460[(size_t)id];
    return nullptr;
}
inline void Remove(Player* entity)
{
    if (entity)
        Remove_140E37010(entity->network);
}
}
using namespace PlayerCleanup;

// @decomp va=0x140db8340 symbol=PlayerUpdateOnRemove status=cleaned name=CPlayer::vfunc_134 subsys=server_and_world
extern "C" void PlayerUpdateOnRemove(Player* self)
{
    if (self->active)
        Stop_140BFDF70(self);
    Reset_140DD3F80(self);
    if (GetTeam(self->team))
    {
        int id = self->team;
        Team* team;
        if (id < 0 || id >= g_Count_165C56478)
            team = nullptr;
        else
            team = static_cast<Team* volatile*>(g_Teams_165C56460)[(size_t)id];
        team->methods->Remove(team, self);
    }
    if (self->first.Get())
    {
        Remove(self->first.Get<unsigned>());
        Remove(self->second.Get());
        self->Clear(self->first);
        self->Clear(self->second);
    }
    if (self->blocker.Get())
        Remove(self->blocker.Get<unsigned>());
    if (Player* vehicle = self->vehicle.Get())
    {
        if (self == vehicle->owner.Get())
            Exit_140E3D290(vehicle);
        else
            Unlink_140E3D810(vehicle, self);
    }
    while (self->count > 0)
        Detach_140DDD200(self, self->linked[self->count - 1].Get());
    ClearInventory_140CD5400(self);
}
