// Server CPlayer player take damage alive.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include <intrin.h>
namespace DamageTaken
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
    Player* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Player
{
    struct Methods { void* pad[0x2e8/8]; bool (*IsPlayer)(Player*); };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0x234 - 0x5a];
    unsigned flags;
    char gap3[0x488 - 0x238];
    int maxHealth, health;
    char gap4[0x6004 - 0x490];
    float comboTime;
    int comboHealth;
    char gap5[0x6264 - 0x600c];
    unsigned damageBits;
    char gap6[0x69c8 - 0x6268];
    float hitByPlayer, hitByNPC, hitPlayer;
    template<class T>
    __forceinline void Set(T& field, const T& value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};

struct Damage
{
    char pad[0x2c];
    Handle attacker;
    char gap[0x4c - 0x30];
    unsigned type;
};
extern int TakeDamage_140CDB260(Player*, const Damage&);
}
using namespace DamageTaken;

// @decomp va=0x140dbab50 symbol=PlayerTakeDamageAlive status=cleaned name=CPlayer::vfunc_352 subsys=server_and_world
extern "C" int PlayerTakeDamageAlive(Player* self, const Damage& info)
{
    self->damageBits |= info.type;
    int health = self->health;
    if (!TakeDamage_140CDB260(self, info))
        return 0;
    Player* attacker = info.attacker.Get();
    bool npc = attacker && (attacker->flags & 0x2000);
    if (attacker && (attacker->flags & 0x40) && attacker != self)
    {
        Player* player = attacker->methods->IsPlayer(attacker) ? attacker : nullptr;
        player->Set(player->hitPlayer, gpGlobals_14D4EC368->time);
        self->Set(self->hitByPlayer, gpGlobals_14D4EC368->time);
    }
    else if (npc)
        self->Set(self->hitByNPC, gpGlobals_14D4EC368->time);
    float time = gpGlobals_14D4EC368->time;
    if (time - self->comboTime > 1.0f || health == self->maxHealth)
        self->Set(self->comboHealth, health);
    self->Set(self->comboTime, time);
    return 1;
}
