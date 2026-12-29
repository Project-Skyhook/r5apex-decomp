// @decomp-ltcg
// Source Engine: Compact weapons_and_combat helpers compiled with interprocedural register preservation.
#include "tier0/platform.h"

struct ClientWep_w6cwl { u8 pad0[0x1344]; s32 state; u8 pad1[0x319]; u8 flag_1661; };
struct ServerWep_w6cwl { u8 pad0[0x1234]; s32 state; u8 pad1[0x319]; u8 flag_1551; };
struct PhysWorld_w6cwl { u8 pad0[0x40]; s32 tickLimit; u8 pad1[0x4]; s32 lockDepth; };
struct PhysBody_w6cwl { PhysWorld_w6cwl* world; u8 pad0[0x38]; u32 flags; u8 pad1[0xA8]; float field_ec; };
struct PhysObj_w6cwl { u8 pad[0x8]; PhysBody_w6cwl* body; };
struct Vec3_w6cwl { float x, y, z; };
struct Ent_w6cwl { void (**vtable)(); u8 pad0[0x3e0]; s32 field_3e8; u8 pad1[0x7d4]; u8 sub_bc0; };

extern "C" {
    extern volatile u32 g_sink_w6cwl;
    extern volatile bool g_bsink_w6cwl;
    extern u8* g_psink_w6cwl;
}

static DECOMP_NOINLINE bool ClientWep_Check_a25f50(ClientWep_w6cwl* self) { g_sink_w6cwl = self->state; return g_bsink_w6cwl; }
static DECOMP_NOINLINE bool ServerWep_Check_feab90(ServerWep_w6cwl* self) { g_sink_w6cwl = self->state; return g_bsink_w6cwl; }
static DECOMP_NOINLINE void PhysBody_GetVec_a88530(Vec3_w6cwl* out, PhysBody_w6cwl* body)
{
    out->x = body->field_ec;
    out->y = 0.0f;
    out->z = 0.0f;
}
static DECOMP_NOINLINE void PhysBody_Wake_aa66a0(PhysBody_w6cwl* body) { g_sink_w6cwl = body->flags; }
static DECOMP_NOINLINE void Sub_898f30(void* p)
{
    u64 v = reinterpret_cast<u64>(p);
    g_psink_w6cwl = static_cast<u8*>(p);
    g_sink_w6cwl = static_cast<u32>(v ^ (v >> 32));
}

extern "C" __declspec(dllexport) void _keep_w6cwl()
{
    ClientWep_Check_a25f50(nullptr);
    ServerWep_Check_feab90(nullptr);
    PhysBody_GetVec_a88530(nullptr, nullptr);
    PhysBody_Wake_aa66a0(nullptr);
    Sub_898f30(nullptr);
}

// @decomp va=0x140a50760 symbol=ClientWep_IsBusy_a50760 status=cleaned name=sub_140a50760 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWep_IsBusy_a50760(ClientWep_w6cwl* self)
{
    return self->state == 5 || self->state == 6 || ClientWep_Check_a25f50(self) || self->flag_1661 != 0;
}

// @decomp va=0x141013440 symbol=ServerWep_IsBusy_1013440 status=cleaned name=sub_141013440 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWep_IsBusy_1013440(ServerWep_w6cwl* self)
{
    return self->state == 5 || self->state == 6 || ServerWep_Check_feab90(self) || self->flag_1551 != 0;
}

// @decomp va=0x140a89460 symbol=C_PhysicsObject_vfunc34_a89460 status=cleaned name=C_PhysicsObject::vfunc_34 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3_w6cwl* C_PhysicsObject_vfunc34_a89460(PhysObj_w6cwl* self, Vec3_w6cwl* out)
{
    PhysBody_GetVec_a88530(out, self->body);
    return out;
}

// @decomp va=0x140a89380 symbol=C_PhysicsObject_vfunc24_a89380 status=cleaned name=C_PhysicsObject::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_vfunc24_a89380(PhysObj_w6cwl* self)
{
    PhysBody_w6cwl* body = self->body;
    if (!(body->flags & 4u))
    {
        body->world->lockDepth++;
        PhysBody_Wake_aa66a0(body);
        body->world->lockDepth--;
    }
}

// @decomp va=0x1409ca9d0 symbol=Ent_Reset_9ca9d0 status=cleaned name=sub_1409ca9d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Ent_Reset_9ca9d0(Ent_w6cwl* self)
{
    self->field_3e8 = 0;
    Sub_898f30(&self->sub_bc0);
    typedef void (*Fn)(Ent_w6cwl*);
    reinterpret_cast<Fn>(self->vtable[0x328 / 8])(self);
}
