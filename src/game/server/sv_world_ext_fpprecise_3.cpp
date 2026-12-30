// Server CPlayer helper: commit player suicide.
// @decomp-flags /fp:precise
#include <intrin.h>
namespace PlayerDamage
{
struct Vector
{
    float x, y, z;
    void Assign(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
struct Damage
{
    float magnitude;
    Vector direction, position;
    char pad[0x28 - 0x1c];
    unsigned inflictor, attacker;
    char gap[6];
    bool force;
    char reserved;
    float damage;
    char gap2[0x4c - 0x3c];
    unsigned type;
    char gap3[0x10];
    unsigned source;
    char tail[0x1c];
};
struct Player
{
    struct Methods { void* pad[168]; Vector* (*Center)(Player*, Vector*); };
    Methods* methods;
    unsigned handle;
    char pad[0x48c - 0xc];
    int health;
    char gap[9];
    bool blocked;
    char gap2[0x62b4 - 0x49a];
    float nextTime;
    char gap3[0x6e39 - 0x62b8];
    bool enabled;
};
struct Globals { char pad[0x10]; float time; };
extern Globals* gpGlobals_14D4EC368;
extern Vector g_Zero_167215060;
extern unsigned g_Source_14D4E9D40;
extern void Init_140C37840(Damage*);
extern void TakeDamage_140CE7940(Player*, Damage*);
}
using namespace PlayerDamage;

// @decomp va=0x140dc1dc0 symbol=CommitPlayerSuicide status=cleaned name=CPlayer::vfunc_68 subsys=server_and_world
extern "C" void CommitPlayerSuicide(Player* self, const Vector& force, bool explode, bool bypass)
{
    if (self->blocked || !self->enabled)
        return;
    if (self->nextTime > gpGlobals_14D4EC368->time && !bypass)
        return;
    self->nextTime = gpGlobals_14D4EC368->time + 1;
    int amount = self->health;
    Damage info;
    Init_140C37840(&info);
    info.damage = float(amount + 10);
    info.attacker = self->handle;
    info.inflictor = self->handle;
    info.force = true;
    info.type = unsigned(explode) << 5;
    float len = force.x*force.x + force.y*force.y + force.z*force.z;
    if (len == 0)
    {
        info.direction.Assign(g_Zero_167215060);
        info.magnitude = 0;
    }
    else
    {
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(len)));
        float scale = 1.0f / length;
        info.magnitude = length;
        info.direction.x = force.x * scale;
        info.direction.y = force.y * scale;
        info.direction.z = force.z * scale;
    }
    Vector pos;
    info.position.Assign(*self->methods->Center(self, &pos));
    info.source = g_Source_14D4E9D40;
    TakeDamage_140CE7940(self, &info);
}

// @decomp va=0x140ce8020 size=375 symbol=CommitEntitySuicide_140CE8020 status=cleaned name=CommitEntitySuicide subsys=server_and_world
extern "C" void CommitEntitySuicide_140CE8020(Player* self, const Vector& force, bool explode)
{
    if (self->blocked)
        return;
    int amount = self->health;
    Damage info;
    Init_140C37840(&info);
    info.damage = float(amount + 10);
    info.attacker = self->handle;
    info.inflictor = self->handle;
    info.force = true;
    info.type = unsigned(explode) << 5;
    float len = force.x*force.x + force.y*force.y + force.z*force.z;
    if (len == 0)
    {
        info.direction.Assign(g_Zero_167215060);
        info.magnitude = 0;
    }
    else
    {
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(len)));
        float scale = 1.0f / length;
        info.magnitude = length;
        info.direction.x = force.x * scale;
        info.direction.y = force.y * scale;
        info.direction.z = force.z * scale;
    }
    Vector pos;
    info.position.Assign(*self->methods->Center(self, &pos));
    info.source = g_Source_14D4E9D40;
    TakeDamage_140CE7940(self, &info);
}
