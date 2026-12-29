// Server CInfoIntermission helper: spawn intermission.
namespace IntermissionSpawn
{
struct Entity { char pad[0x328]; char collision[1]; };
struct Globals { char pad[16]; float time; };
extern Globals* gpGlobals_14D4EC368;
extern const float g_Angles_167215070[3];
extern void Spawn_140CFA810(Entity*);
extern void SetSolid_140B72690(void*, int);
extern void AddEffects_140B59DB0(Entity*, int);
extern void SetLocalAngles_140D02300(Entity*, const float*);
extern void SetNextThink_140B5CEC0(Entity*, float, const char*);
}
using namespace IntermissionSpawn;

// @decomp va=0x140d65b40 symbol=SpawnIntermission status=cleaned name=CInfoIntermission::vfunc_23 subsys=server_and_world
extern "C" void SpawnIntermission(Entity* self)
{
    Spawn_140CFA810(self);
    SetSolid_140B72690(self->collision, 0);
    SetSolid_140B72690(self->collision, 0);
    AddEffects_140B59DB0(self, 0x20);
    SetLocalAngles_140D02300(self, g_Angles_167215070);
    SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->time + 2.0f, nullptr);
}
