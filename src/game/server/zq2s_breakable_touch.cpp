#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Damage { u64 data[16]; };
struct Vector { float x, y, z; };
struct Entity
{
    struct Methods
    {
        void* pad[0x88 / 8];
        bool (*CheckVelocity)(Entity*, const Vector*);
        void* pad2[(0x1f8 - 0x90) / 8];
        void (*TakeDamage)(Entity*, const Damage*);
        void* pad3[(0x2e8 - 0x200) / 8];
        bool (*IsPlayer)(Entity*);
        void* pad4[(0x6f8 - 0x2f0) / 8];
        void (*Changed)(Entity*, void*);
    } *methods;
    unsigned handle;
    byte pad[0x38 - 12];
    void (*think)(Entity*);
    byte gap[0x18];
    short index;
    byte pad2[0x230 - 0x5a];
    unsigned eflags, flags;
    byte pad3[0x3c4 - 0x238];
    unsigned ground;
    byte pad4[0x3dc - 0x3c8];
    Vector velocity;
    byte pad5[0x48c - 0x3e8];
    int health;
    void* touch;
    byte pad6[0x4a4 - 0x498];
    byte takeDamage;
    byte pad7[0x5b4 - 0x4a5];
    unsigned spawnFlags;
    byte pad8[0xb1c - 0x5b8];
    volatile unsigned breaker;
    byte pad9[0xb54 - 0xb20];
    volatile float delay;
};
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
struct Changes { byte pad[0x40]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float time; byte gap[0x64]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void CalcAbsVelocity_140D00F10(Entity*);
extern "C" Damage* InitDamage_140C37940(Damage*, Entity*, Entity*, float, unsigned);
extern "C" void DamageSound_140D4B820(Entity*);
extern "C" void BreakThink_140D88B64(Entity*);
extern "C" void SetNextThink_140B5CEC0(Entity*, float, const char*);
}

// @decomp va=0x140d4b920 symbol=BreakTouch_140D4B920 status=cleaned name=CBreakable::BreakTouch subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakTouch_140D4B920(Entity* __restrict self, Entity* other)
{
    if (byte(self->spawnFlags >> 1) & 1)
    {
        float amount = float(self->health);
        bool skip = false;
        if (other->methods->IsPlayer(other))
        {
            if (byte(other->eflags >> 12) & 1)
                CalcAbsVelocity_140D00F10(other);
            skip = self->methods->CheckVelocity(self, &other->velocity);
        }
        if (!skip)
        {
            if (self->takeDamage != 2)
            {
                if (self->index != -1)
                    _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
                self->takeDamage = 2;
            }
            unsigned flags = self->flags | 0x800;
            if (self->flags != flags)
            {
                self->methods->Changed(self, &self->flags);
                self->flags = flags;
            }
            self->touch = nullptr;
            Damage damage;
            self->methods->TakeDamage(self, InitDamage_140C37940(&damage, other, other, amount, 1));
        }
    }
    if (!(byte(self->spawnFlags >> 2) & 1))
        return;
    const u32 handle = other->ground;
    Entity* ground;
    if (handle != ~0u)
    {
        u64 slot = u16(handle);
        u64 offset = slot * (sizeof(Entry) / 8);
        auto* entries = reinterpret_cast<u64*>(g_Entries_14241F1A8);
        const Entry& entry = *reinterpret_cast<const Entry*>(&entries[offset]);
        if (*reinterpret_cast<const u32*>(&entries[offset + 1]) == (handle >> 16))
            ground = entry.entity;
        else
            ground = nullptr;
    }
    else
        ground = nullptr;
    if (ground == self)
    {
        DamageSound_140D4B820(self);
        self->breaker = other->handle;
        self->think = BreakThink_140D88B64;
        self->touch = nullptr;
        SetNextThink_140B5CEC0(self, self->delay + g_server_14D4EC368->time, nullptr);
    }
}
