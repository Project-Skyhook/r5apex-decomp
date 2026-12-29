// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: C_NPC_Drone::vfunc_94 (DroneEffects).
// ---------------------------------------------------------------------------

namespace DroneEffects
{
struct Vector
{
    float x,y,z;
};
struct Entry
{
    byte pad[32];
    void *particle;
};
struct Effects
{
    byte pad[16];
    Entry *entries;
    byte pad2[16];
    int count;

    FORCEINLINE bool Contains(void *particle) const
    {
        if (particle)
            for (int i = 0; i < count; ++i)
                if (particle == entries[i].particle)
                    return true;
        return false;
    }
};

struct Player { byte pad[0x3f0]; int team; };
struct Slot { Player *entity; unsigned serial; byte pad[20]; };
struct Globals { byte pad[0x30]; float frameTime; };
struct Settings { byte pad[0x1a10]; char effect[0x1ac8 - 0x1a10]; };
struct Drone
{
    struct Table
    {
        void *pad[88];
        int (*Team)(Drone*);
    } *vt;
    byte pad[0x820-8];
    Effects effects;
    byte pad2[0x1042 - 0x820 - sizeof(Effects)];
    byte flags;
    byte pad3[0x1a34-0x1043];
    int settings;
    byte pad4[8];
    bool active;
    byte pad5[15];
    void *effect;
};
struct Handle
{
    unsigned value;
    Player *Get() const;
};
extern "C"
{
    extern Globals *gpGlobals_14171F448;
    extern Handle g_LocalPlayer_14172E9CC;
    extern Slot g_Entities_141F33F58[];
    extern Settings *g_Settings_16570C5C0;
    extern Vector g_Zero_167215060;
    extern Vector g_Ally_141F117A0, g_Enemy_1422B4C30;
    extern void **g_Particles_14D4E6D68;
    void Stop_1409048D0(Effects*, void*);
    u16 Find_140B1C900(void*, const char*);
    void *Get_140B1C8A0(void*, u16);
    void *Create_140903FC0(Effects*, void*, int, int, Vector, u64, bool, void*);
    void Sound_14063E100(Drone*);
    bool Friendly_14082D9C0(int,int);
    void SetControl_1405A8B20(void*,int,const Vector&);
    void Update_14063E5A0(Drone*);
    int Base_1405DDAE0(Drone*);
}
FORCEINLINE Player *Handle::Get() const
{
    if (value == ~0u)
        return nullptr;
    Slot &entry = g_Entities_141F33F58[value & 0xffff];
    return entry.serial == value >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x14063e340 symbol=DroneEffects_14063E340 status=cleaned name=C_NPC_Drone::vfunc_94 subsys=client_entities
extern "C" int DroneEffects_14063E340(Drone *self)
{
    if (gpGlobals_14171F448->frameTime == 0.0f)
        return Base_1405DDAE0(self);
    Sound_14063E100(self);
    if (self->effect && !self->effects.Contains(self->effect))
        self->effect = nullptr;
    if (self->effect && (self->flags & 1))
    {
        Stop_1409048D0(&self->effects,self->effect);
        self->effect = nullptr;
    }
    if (self->active)
    {
        if (!self->effect)
        {
            const char *name = g_Settings_16570C5C0[self->settings].effect;
            if (*name)
            {
                void *library = g_Particles_14D4E6D68[32];
                u16 id = Find_140B1C900(library,name);
                if (id != 0xffff)
                {
                    if (void *definition = Get_140B1C8A0(library,id))
                    {
                        self->effect = Create_140903FC0(&self->effects,definition,3,0,g_Zero_167215060,~0ull,false,nullptr);
                        int team = self->vt->Team(self);
                        int localTeam = 2;
                        if (auto local = g_LocalPlayer_14172E9CC.Get())
                            localTeam = local->team;
                        Vector color = !Friendly_14082D9C0(localTeam,team) ? g_Enemy_1422B4C30 : g_Ally_141F117A0;
                        SetControl_1405A8B20(self->effect,1,color);
                    }
                }
            }
        }
        if (self->effect)
            Update_14063E5A0(self);
    }
    else if (self->effect)
    {
        Stop_1409048D0(&self->effects,self->effect);
        self->effect = nullptr;
    }
    return Base_1405DDAE0(self);
}
}
