// Server construct particle system.
#include <intrin.h>
namespace ParticleCreation
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct System
{
    void* methods;
    char gap[0x50];
    short index;
    char gap2[0xe8 - 0x5a];
    int group;
    char gap3[0x328 - 0xec];
    Collision collision;
    char gap4[0xae8 - 0x354];
    __int64 realms;
    char gap5[0xb11 - 0xaf0];
    bool pending;
    char gap6[0xb20 - 0xb12];
    unsigned char active, forceAlways;
    int stopType, effect;
    float start;
    unsigned char skybox, killForReplay;
    char gap7[0xb9c - 0xb32];
    int handles[5];
    int attachmentTypes[5];
    char gap8[8];
    int parentType, attachmentIndex;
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

extern void Construct_140CE3770(System*, bool);
extern void* g_ParticleMethods_14151F250[];
extern void SetFlags_140B72A90(Collision*, unsigned);
extern void Init_140B75090(Collision*);
extern void Update_140B74D70(Collision*);
extern void GroupChanged_140D649B0(System*);
extern bool g_DefaultActive_14D4EBF4D;
}
using namespace ParticleCreation;

// @decomp va=0x140d73c40 symbol=ConstructParticleSystem status=cleaned name=ConstructParticleSystem subsys=server_and_world
extern "C" System* ConstructParticleSystem(System* self)
{
    Construct_140CE3770(self, false);
    self->pending = false;
    self->methods = g_ParticleMethods_14151F250;
    self->start = 0;
    for (int i = 0; i < 5; ++i)
        self->handles[i] = -1;
    self->Set(self->forceAlways, (unsigned char)0);
    self->Set(self->stopType, 2);
    for (int i = 0; i < 5; ++i)
    {
        self->Changed();
        self->attachmentTypes[i] = -1;
    }
    self->Set(self->attachmentIndex, 0);
    self->Set(self->killForReplay, (unsigned char)1);
    SetFlags_140B72A90(&self->collision, self->collision.flags | 0x4000);
    Init_140B75090(&self->collision);
    Update_140B74D70(&self->collision);
    if (self->group != 2)
    {
        self->group = 2;
        GroupChanged_140D649B0(self);
    }
    self->Set(self->parentType, -1);
    self->Set(self->effect, -1);
    if (g_DefaultActive_14D4EBF4D)
    {
        self->Set(self->active, (unsigned char)1);
        self->Set(self->parentType, 7);
        self->Set(self->realms, 1LL);
    }
    return self;
}
