// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CreateParticle.
// ---------------------------------------------------------------------------

namespace ParticleAttach
{
struct Vector { float x,y,z; };
struct Matrix { float values[3][4]; };
struct Link;
struct Particle
{
    byte pad[0x6f0];
    unsigned options;
    byte pad2[0x778-0x6f4];
    Link *head;
    byte pad3[0x20];
    byte flags;
};
struct Link
{
    Link *next, *prev;
    Particle *particle;
    FORCEINLINE void Detach()
    {
        if (!particle)
            return;
        if (prev)
        {
            prev->next = next;
            if (next)
                next->prev = prev;
        }
        else if (particle->head == this)
        {
            auto head = next;
            particle->head = head;
            if (head)
                head->prev = nullptr;
        }
        prev = nullptr;
        next = nullptr;
        particle = nullptr;
    }
    FORCEINLINE void Set(Particle *effect)
    {
        if (particle != effect)
        {
            Detach();
            particle = effect;
            if (effect)
            {
                next = effect->head;
                if (effect->head)
                    effect->head->prev = this;
                prev = nullptr;
                effect->head = this;
            }
        }
    }
};
struct System
{
    byte pad[0x164];
    Vector angles;
    byte pad2[0x820-0x170];
    byte property[0x9e8-0x820];
    u64 visibility;
    byte pad3[0xa0c-0x9f0];
    float start,delay;
    byte mode,quality;
    bool visible,active;
    byte pad4[0xaa0-0xa18];
    const char *name;
    Link link;
};
struct Manager { byte pad[0x100]; void *defs; };
struct Globals { byte pad[0x10]; float time; };
extern "C"
{
    extern Manager *g_Manager_14D4E6D68;
    extern Globals *g_Globals_14171F448;
    extern Vector g_Zero_167215060;
    void AngleMatrix_14042CFC0(const Vector&, Matrix&);
    u16 Find_140B1C900(void*,const char*);
    void *Lookup_140B1C8A0(void*,u16);
    Particle *Create_140903FC0(void*,void*,int,int,Vector,u64,bool,Matrix*);
    void SetQuality_1405A8AA0(Particle*,byte);
    void Delay_140B1C6F0(Particle*,float,byte);
    void Refresh_140642CD0(System*);
    void Attach_140904C60(void*,Particle*);
    void Advance_140B158F0(Particle*,float);
}

static FORCEINLINE Particle *Create(void *owner,const char *name,Vector origin,u64 visibility,Matrix *matrix)
{
    auto defs = g_Manager_14D4E6D68->defs;
    u16 index = Find_140B1C900(defs,name);
    if (index != 0xffff)
        if (auto def = Lookup_140B1C8A0(defs,index))
            return Create_140903FC0(owner,def,1,-1,origin,visibility,false,matrix);
    return nullptr;
}

// @decomp va=0x140643460 symbol=CreateParticle_140643460 status=cleaned name=CreateParticle subsys=client_entities
extern "C" void CreateParticle_140643460(System *self)
{
    Matrix matrix;
    AngleMatrix_14042CFC0(self->angles,matrix);
    auto effect = Create(self->property,self->name,g_Zero_167215060,self->visibility,&matrix);
    self->link.Set(effect);
    if (!effect)
        return;
    SetQuality_1405A8AA0(effect,self->quality);
    byte flags = !self->visible ? 4 : 0;
    effect->flags = flags | (effect->flags & ~4);
    if (self->delay > 0.0f)
        Delay_140B1C6F0(effect,self->delay,self->mode);
    if (!self->active)
        effect->options &= ~4;
    Refresh_140642CD0(self);
    Attach_140904C60(self->property,effect);
    float elapsed = g_Globals_14171F448->time - self->start;
    if (elapsed > 0.01f)
        Advance_140B158F0(effect,elapsed);
}
}
