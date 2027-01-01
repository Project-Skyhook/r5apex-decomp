// @decomp-ltcg
// @decomp-flags /fp:precise
#include <intrin.h>
#include "mathlib/vector.h"
#include "tier0/pointer_bits.h"

extern "C" int Compare_140466D30(const char*, const char*);

namespace PlayerRestore
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern "C" Globals* gpGlobals_14D4EC368;
struct ModelInfo
{
    struct Methods { void* pad; void* (*GetModel)(ModelInfo*, int); };
    Methods* methods;
};
extern "C" ModelInfo* g_ModelInfo_14D4EC360;
struct Header { char pad[0x704]; int flags; };
struct Restore
{
    struct Methods { void* pad[0x170/8]; Header* (*GetHeader)(Restore*); };
    Methods* methods;
};
struct AISquad { AISquad* next; const char* name; };
struct SquadList { int count; unsigned reserved; AISquad* head; };
struct SquadName { const char* text; };
extern "C" SquadList g_SquadManager_165C4EEF0;

static DECOMP_NOINLINE AISquad* FindSquad_140CA3550(void*, const char* name)
{
    for (AISquad* squad = g_SquadManager_165C4EEF0.head; squad; squad = squad->next)
        if (!Compare_140466D30(name ? name : "", squad->name ? squad->name : ""))
            return squad;
    return nullptr;
}
extern "C" AISquad* CreateAISquad_140CA35C0(SquadList*, SquadName);

struct Collision { char data[0x3dc - 0x328]; };
struct Player
{
    char pad[0x58];
    short index;
    char gap[0xde - 0x5a];
    short model;
    char gap2[0x234 - 0xe0];
    int flags;
    char gap3[0x328 - 0x238];
    Collision collision;
    Vector velocity;
    char gap4[0x450 - 0x3e8];
    Vector origin;
    char gap5[0x554 - 0x45c];
    Vector localOrigin, localAngles;
    char gap6[0x5f08 - 0x56c];
    char* settings;
    char gap7[0x65f0 - 0x5f10];
    int state;
    char gap8[8];
    Vector mins, maxs, duckMins, duckMaxs;
    char gap9[0x6cc8 - 0x662c];
    AISquad* squad;
    const char* name;
    template<class T>
    __forceinline void Set(T& field, T value)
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

static_assert(offsetof(Player, collision) == 0x328, "Collision property offset");
static_assert(offsetof(Player, settings) == 0x5f08, "Player settings offset");
static_assert(offsetof(Player, squad) == 0x6cc8, "Player squad offset");

extern "C" unsigned g_Duck_142387ECC, g_Stand_142387CAC, g_Mins_142387D60, g_Maxs_142387E38;
extern "C" int Restore_140CF99B0(Player*, Restore*);
extern "C" void Lock_140B4F170(Player*);
extern "C" Player* SpawnPoint_140DBFDB0(Player*);
extern "C" void SetLocalTransform_140D02400(u8*, const Vector*, const Vector*);
extern "C" void Duck_140DBEE20(Player*);
extern "C" void SetCollisionBounds_140B73330(Collision*, const Vector&, const Vector&);
extern "C" void UpdatePlayerMotion(Player*, const Vector&, const Vector&);
extern "C" void FixPlayerHull_140DBF200(Player*);
inline void SetBounds(Player* self, const char* settings, unsigned offset)
{
    SetCollisionBounds_140B73330(&self->collision,
        *reinterpret_cast<const Vector*>(settings + offset + g_Mins_142387D60),
        *reinterpret_cast<const Vector*>(settings + offset + g_Maxs_142387E38));
}
}
using namespace PlayerRestore;

// @decomp va=0x140dc19c0 size=685 symbol=RestorePlayer_140DC19C0 status=cleaned name=CPlayer::vfunc_37 subsys=server_and_world
extern "C" DECOMP_NOINLINE int RestorePlayer_140DC19C0(Player* self, Restore* restore)
{
    int result = Restore_140CF99B0(self, restore);
    restore = PointerOps::ThroughSimd(restore);
    if (g_ModelInfo_14D4EC360->methods->GetModel(g_ModelInfo_14D4EC360, self->model))
        Lock_140B4F170(self);
    if (!result)
        return 0;
    if (!restore->methods->GetHeader(restore)->flags)
    {
        Player* spawn = SpawnPoint_140DBFDB0(self);
        Vector pos = { spawn->localOrigin.x + 0.0f, spawn->localOrigin.y + 0.0f, spawn->localOrigin.z + 1.0f };
        SetLocalTransform_140D02400(reinterpret_cast<u8*>(self), &pos, &spawn->localAngles);
    }
    char* settings = self->settings;
    if (self->flags & 2)
    {
        Duck_140DBEE20(self);
        SetBounds(self, settings, g_Duck_142387ECC);
        self->Set(self->state, 2);
    }
    else
    {
        self->Set(self->state, 0);
        SetBounds(self, settings, g_Stand_142387CAC);
    }
    UpdatePlayerMotion(self, self->origin, self->velocity);
    if (const char* name = self->name)
    {
        AISquad* squad = FindSquad_140CA3550(&g_SquadManager_165C4EEF0, name);
        if (!squad)
            squad = CreateAISquad_140CA35C0(&g_SquadManager_165C4EEF0, { name });
        self->squad = squad;
    }
    if (self->flags & 2)
    {
        FixPlayerHull_140DBF200(self);
        SetCollisionBounds_140B73330(&self->collision, self->duckMins, self->duckMaxs);
        self->Set(self->state, 2);
    }
    else
    {
        self->Set(self->state, 0);
        SetCollisionBounds_140B73330(&self->collision, self->mins, self->maxs);
    }
    return 1;
}
