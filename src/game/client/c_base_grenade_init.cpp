#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Position { unsigned x, y; float z; };
struct Grenade;
struct Vector { float x, y, z; };
struct Callback
{
    void (*function)(Grenade*);
    void* context;
    int state;
};
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct Grenade
{
    struct Methods
    {
        void* slots[0x328 / 8];
        void (*Changed)(Grenade*);
    }* methods;
    byte pad08[0x98 - 8];
    unsigned flags;
    byte pad9c[0x108 - 0x9c];
    Position origin;
    byte pad114[0x14c - 0x114];
    Position world;
    byte pad158[0x3e0 - 0x158];
    int mode;
    byte pad3e4[8];
    int group;
    byte pad3f0[0x458 - 0x3f0];
    Collision collision;
    byte pad484[0x4d8 - 0x484];
    int index;
    byte pad4dc[0x718 - 0x4dc];
    Callback touch;
    byte pad730[0x754 - 0x730];
    byte movement;
    int movementFlags;
    byte pad75c[0x768 - 0x75c];
    void* parent;
    byte pad770[0x7ac - 0x770];
    unsigned startTime;
    byte pad7b0[0x282d - 0x7b0];
    bool active;
    byte pad282e[2];
    Position start;
    Vector velocity, spin;
    float elapsed, distance;
    Vector point, normal;
    float lastTime;
    Vector previous, offset, delta;
};
struct Data { byte pad[0x9e8]; void* model; };
struct Globals { byte pad[16]; union { float time; unsigned bits; }; };
struct Rules { byte pad[64]; unsigned flags[1]; };
extern "C" Data* GetData_1407E1810(Grenade*);
extern "C" void SetModel_1407DC660(Grenade*, void*);
extern "C" void Refresh_1407F12F0(Collision*);
extern "C" void Touch_1407DFE40(Grenade*);
extern "C" void Think_1407E03B0(Grenade*);
extern "C" void ApplyThink_1407D7180(Callback*, Grenade*, const Callback*, float, void*);
extern "C" void SetThinkTime_1407D7290(Grenade*, float, const char*);
extern "C" Globals* g_Globals_14171F448;
extern "C" Rules* g_Rules_141720698;
extern "C" void UpdateTransform_14061F810(Grenade*);
extern "C" volatile Vector g_Zero_167215060;
extern "C" void InitTrajectory_1407E1DC0(Grenade*);

static FORCEINLINE void SetFlags(Collision& collision, unsigned flags)
{
    unsigned old = collision.flags;
    if (flags != old)
    {
        collision.flags = flags;
        if ((old ^ flags) & 0x80)
            Refresh_1407F12F0(&collision);
    }
}

static FORCEINLINE void Clear(Vector& v)
{
    v.x = g_Zero_167215060.x;
    v.y = g_Zero_167215060.y;
    v.z = g_Zero_167215060.z;
}
}

// @decomp va=0x1407e1a70 symbol=InitGrenade_1407E1A70 status=cleaned name=C_BaseGrenade::vfunc_24 subsys=animation
extern "C" DECOMP_NOINLINE void InitGrenade_1407E1A70(Grenade* self)
{
    SetModel_1407DC660(self, GetData_1407E1810(self) ? GetData_1407E1810(self)->model : nullptr);
    self->flags |= 0x800;
    self->movement = 2;
    self->movementFlags = 0;
    self->mode = 1;
    Collision& c = self->collision;
    SetFlags(c, c.flags | 0x10);
    Callback input{Touch_1407DFE40, nullptr, 0};
    self->touch = input;
    self->active = false;
    input.function = Think_1407E03B0;
    input.context = nullptr;
    input.state = 0;
    alignas(16) Callback callback = input;
    ApplyThink_1407D7180(&input, self, &callback, 0.f, nullptr);
    SetThinkTime_1407D7290(self, g_Globals_14171F448->time, nullptr);
    if (self->parent)
    {
        UpdateTransform_14061F810(self);
        {
            self->start.x = self->world.x;
            self->start.y = self->world.y;
            self->start.z = _mm_cvtss_f32(_mm_load_ss(&self->world.z));
        }
    }
    else
        {
            self->start.x = self->origin.x;
            self->start.y = self->origin.y;
            self->start.z = _mm_cvtss_f32(_mm_load_ss(&self->origin.z));
        }
    Clear(self->velocity);
    Clear(self->spin);
    self->elapsed = self->distance = 0.f;
    Clear(self->point);
    Clear(self->normal);
    self->lastTime = -1.f;
    Clear(self->previous);
    Clear(self->offset);
    Clear(self->delta);
    InitTrajectory_1407E1DC0(self);
    Globals* gl = g_Globals_14171F448;
    unsigned now = static_cast<volatile Globals*>(gl)->bits;
    Rules* rules = g_Rules_141720698;
    self->startTime = now;
    _ReadWriteBarrier();
    int index = reinterpret_cast<Grenade*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))))->index;
    if (!(PointerOps::ThroughCarry(rules->flags)[index] & 0x100) && self->group != 0x100)
    {
        self->group = 0x100;
        self->methods->Changed(self);
    }
}
