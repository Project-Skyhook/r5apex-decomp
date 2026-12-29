// @decomp-ltcg
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Spawn.
// ---------------------------------------------------------------------------

namespace ClientGibSpawn
{
struct Vector { float x,y,z; };
struct Physics
{
    struct Table
    {
        void *pad[17];
        void (*SetFlags)(Physics*,u16);
        u16 (*GetFlags)(Physics*);
        void *pad2[2];
        void (*SetCallbackFlags)(Physics*,u16);
        u16 (*GetCallbackFlags)(Physics*);
        void *pad3[3];
        float (*GetMass)(Physics*);
        void *pad4[23];
        void (*ApplyForceOffset)(Physics*, const Vector&, const Vector&);
        void (*ApplyTorque)(Physics*, const Vector&);
        void *pad5[5];
        void (*Enable)(Physics*,int);
    } *vt;
};
struct Gib
{
    struct Table
    {
        void *pad[8];
        const Vector &(*GetOrigin)(Gib*);
        void *pad2[84];
        bool (*Init)(Gib*,const char*,int);
        void *pad3[22];
        void (*SetNextThink)(Gib*,float);
    } *vt;
    byte pad[16];
    struct Networkable
    {
        struct Table
        {
            void *pad[2];
            void (*Release)(Networkable*);
        } *vt;
    } network;
    byte pad2[0xa8-32];
    short modelIndex;
    byte pad3[0x4d8-0xaa];
    int solidType;
    byte pad4[0x778-0x4dc];
    Physics *physics;
};
struct ModelInfo
{
    struct Table
    {
        void *pad[5];
        void *(*GetModel)(ModelInfo*,int);
    } *vt;
};
struct Solid { byte data[0x660]; };
struct Globals { byte pad[16]; float curtime; };

extern "C"
{
    extern Globals *gpGlobals_14171F448;
    extern ModelInfo *g_ModelInfo_14D413E20;
    void SetAbsOrigin_14061E9A0(Gib*,const Vector&);
    void SetAbsAngles_14061ECA0(Gib*,const Vector&);
    void InitSolid_140852B80(Solid*,Gib*,void*);
    Physics *CreatePhysics(Gib*,int,int,Solid*);
}

extern "C" DECOMP_NOINLINE Physics *CreatePhysics_1407D7750(Gib *self,int,int flags,int asleep,Solid *solid)
{
    return CreatePhysics(self,flags,asleep,solid);
}

static_assert(sizeof(Solid) == 0x660, "solid size");

extern "C" __declspec(dllexport) Physics *InitGibPhysics(Gib *self, int flags, int asleep, Solid *solid)
{
    return self->physics = CreatePhysics_1407D7750(self,1,flags,asleep,solid);
}

// @decomp va=0x14063c6d0 symbol=Spawn_14063C6D0 status=cleaned name=Spawn subsys=client_entities
extern "C" bool Spawn_14063C6D0(Gib *self, const char *model, const Vector &origin, const Vector &angles,
                                const Vector &velocity, const Vector &angularVelocity, float lifetime)
{
    if (self->vt->Init(self,model,0))
    {
        SetAbsOrigin_14061E9A0(self,origin);
        SetAbsAngles_14061ECA0(self,angles);
        if (self->solidType != 1)
            self->solidType = 1;
        Solid solid;
        if (void *modelData = g_ModelInfo_14D413E20->vt->GetModel(g_ModelInfo_14D413E20,self->modelIndex))
            InitSolid_140852B80(&solid,self,modelData);
        self->physics = CreatePhysics_1407D7750(self,1,0,0,&solid);
        if (Physics *phys = self->physics)
        {
            u16 flags = phys->vt->GetFlags(phys);
            flags |= 0x8008;
            phys->vt->SetFlags(phys, flags);
            self->physics->vt->Enable(self->physics,true);
            float mass = self->physics->vt->GetMass(self->physics);
            Vector force = { velocity.x * mass, velocity.y * mass, velocity.z * mass };
            self->physics->vt->ApplyForceOffset(self->physics,force,self->vt->GetOrigin(self));
            self->physics->vt->ApplyTorque(self->physics,angularVelocity);
            self->physics->vt->SetCallbackFlags(self->physics,self->physics->vt->GetCallbackFlags(self->physics) | 12);
            self->vt->SetNextThink(self,gpGlobals_14171F448->curtime + lifetime);
            return true;
        }
    }
    self->network.vt->Release(&self->network);
    return false;
}
}
