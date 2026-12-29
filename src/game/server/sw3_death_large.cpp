// Server CPlayer player death sound.
namespace DeathSound
{
struct Angles { float pitch, yaw, roll; };
struct Player
{
    char pad[0x38];
    void (*think)();
    char gap[0x560 - 0x40];
    Angles localAngles;
    char extra[0x6264 - 0x56c];
    int flags;
};
struct Globals { char pad[16]; float time; };
extern Globals* gpGlobals_14D4EC368;
extern __declspec(noalias) void InitDamage_140C37840(void*);
extern void Emit_14103EAB0(Player*, const char*);
extern __declspec(noalias) void SetLocalAngles_140D02300(Player*, const Angles&);
extern void DeathThink_140DBC2C0();
extern __declspec(noalias) void SetNextThink_140B5CEC0(Player*, float, const char*);
}
using namespace DeathSound;

// @decomp va=0x140dbb7e0 symbol=PlayerDeathSound status=cleaned name=CPlayer::vfunc_357 subsys=server_and_world
extern "C" void PlayerDeathSound(Player* player)
{
    {
        char damage[128];
        InitDamage_140C37840(damage);
        Emit_14103EAB0(player, !(player->flags & 16) ? "Player.Death" : "Player.FallGib");
        Angles angles = player->localAngles;
        angles.pitch = angles.roll = 0;
        SetLocalAngles_140D02300(player, angles);
    }
    player->think = DeathThink_140DBC2C0;
    SetNextThink_140B5CEC0(player, gpGlobals_14D4EC368->time + 0.1f, nullptr);
}
