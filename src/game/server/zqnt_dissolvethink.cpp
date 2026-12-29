// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include <cstddef>
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Entity;
struct Methods
{
    void* prefix[0xf8 / 8];
    void (*SetParent)(Entity*, Entity*, int);
    void* gap[(0x188 - 0x100) / 8];
    Entity* (*Animating)(Entity*);
    void* extra[(0x2e8 - 0x190) / 8];
    bool (*IsPlayer)(Entity*);
    void* tail[(0x6f8 - 0x2f0) / 8];
    void (*Changed)(Entity*, void*);
};
struct Entity
{
    Methods* methods;
    unsigned handle;
    byte pad[0x38 - 0xc];
    void (*think)(Entity*);
    byte pad0[0x18];
    short index;
    byte reserved[0x68 - 0x5a];
    const char* model;
    void* extra;
    const char* className;
    byte gap[0xdc - 0x80];
    byte renderFx, mode;
    short modelIndex;
    byte color[4];
    byte pad1[0x230 - 0xe4];
    unsigned eflags, flags;
    const char* name;
    byte gap2[0x310 - 0x240];
    unsigned parent;
    byte padToHealth[0x48c - 0x314];
    int health;
    byte pad2[9];
    byte dead;
    byte pad3[0x4c4 - 0x49a];
    int state;
    byte padToLocal[0x554 - 0x4c8];
    Vector local;
    byte pad4[0x578 - 0x560];
    unsigned key;
    Entity* prev;
    Entity* next;
    byte pad5[0x5c0 - 0x590];
    unsigned effect;
    byte pad6[0xb10 - 0x5c4];
    float start;
    float fadeStart;
    byte pad7[0xb24 - 0xb18];
    float fadeOut, duration;
    byte padToKill[0xb38 - 0xb2c];
    bool kill;
    int type;
    Vector origin;
    int magnitude;
    byte pad8[0xd00 - 0xb50];
    float dissolveTime;
};
struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float time; byte gap[0x30]; float interval; byte gap2[0x30]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
static FORCEINLINE void Changed(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
}

template<class T>
static FORCEINLINE void Assign(Entity* self, T& field, T value)
{
    if (field != value)
    {
        Changed(self);
        field = value;
    }
}
struct Damage { u64 fields[16]; };
extern "C" void InitDamage_140C37940(Damage*, Entity*, Entity*, float, unsigned);
extern "C" void ApplyDamage_140CE7940(Entity*, Damage*);

struct Slot { Entity* entity; unsigned serial; byte pad[36]; };
extern "C" Slot g_Entries_14241F1A8[];
extern "C" void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern "C" void Remove_140E37010(void*);

template<class Index>
static FORCEINLINE Entity* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Entries_14241F1A8[handle == ~0u ? Index(65535) : Index(handle & 65535)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

}

// @decomp va=0x140d36620 symbol=DissolveThink_140D36620 status=cleaned name=CEntityDissolve::DissolveThink subsys=server_and_world
extern "C" DECOMP_NOINLINE void DissolveThink_140D36620(Entity* self)
{
    Entity* parent;
    if (Resolve<int>(self->parent))
    {
        Entity* entity = Resolve<unsigned>(self->parent);
        parent = entity->methods->Animating(entity);
    }
    else
        parent = nullptr;
    if (!self->model && !parent)
        return;
    if (!parent)
    {
        Remove_140E37010(self->pad0);
        return;
    }
    if (parent->flags & 0x2000000)
        Assign(self, self->color[3], byte(0));
    float elapsed = g_server_14D4EC368->time - self->start;
    if (elapsed < self->fadeStart)
        SetNextThink_140B5CEC0(self, self->fadeStart + self->start, nullptr);
    else if (elapsed >= self->duration + self->fadeOut)
    {
        Assign(parent, parent->state, 0);
        if (self->kill)
        {
            if (!parent->dead && self->health > 0)
            {
                Damage damage;
                InitDamage_140C37940(&damage, self, self, 10000.0f, 0x200419);
                ApplyDamage_140CE7940(parent, &damage);
            }
            else if (!parent->methods->IsPlayer(parent))
                Remove_140E37010(parent->pad0);
        }
        else
        {
            unsigned next = parent->flags & ~0x1000000;
            if (parent->flags != next)
            {
                unsigned* field = &parent->flags;
                Entity* owner = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(field) - offsetof(Entity, flags));
                owner->methods->Changed(owner, field);
                parent->flags = next;
            }
        }
        Remove_140E37010(self->pad0);
    }
    else
        SetNextThink_140B5CEC0(self, g_server_14D4EC368->time + g_server_14D4EC368->interval, nullptr);
}
