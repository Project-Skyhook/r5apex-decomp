// Source Engine particles: collision bounds debug draw and cached vector getter.
#include "tier0/platform.h"

namespace AgW4nPartTwinsExact
{
struct Vec3
{
    f32 x, y, z;
};

struct Matrix3x4
{
    f32 m[3][4];
};

struct ConVarInt
{
    u8 pad00[0x6C];
    s32 value;
};

struct DebugOverlay
{
    void** vtbl;
};

struct CollisionProp
{
    u8 pad00[0x10];
    Vec3 mins;          // +0x10
    Vec3 maxs;          // +0x1C
};

struct Entity710
{
    u8 pad00[0x328];
    CollisionProp coll; // +0x328
};

struct EntBE8Sub
{
    u8 pad00[0x18A];
    u8 flag18A;         // +0x18A
    u8 pad18B[0x05];
    Vec3 vec190;        // +0x190
};

struct EntBE8
{
    u8 pad00[0x639C];
    u8 inlineSub[0x6578 - 0x639C]; // +0x639C
    EntBE8Sub* ptrSub;             // +0x6578
};
static_assert(offsetof(EntBE8, ptrSub) == 0x6578, "ptrSub offset");

extern "C"
{
    extern DebugOverlay* g_pDebugOverlay_14D4ECC50;
    extern ConVarInt* g_pCvarOverlay_14234A6C8;
    Vec3* GetRenderOrigin_140B72D70(CollisionProp* coll, Vec3* out);
    void ComputeFallbackVec_140BE1970(EntBE8* self, Vec3* out, bool flag);
}
} // namespace AgW4nPartTwinsExact

using namespace AgW4nPartTwinsExact;

// @decomp va=0x140b76710 size=163 status=cleaned symbol=DebugDraw_EntBounds_140B76710 name=sub_140b76710 subsys=particles
extern "C" DECOMP_NOINLINE void DebugDraw_EntBounds_140B76710(
    Entity710* self, s32 r, s32 g, s32 b, s32 a, f32 duration)
{
    CollisionProp* coll = &self->coll;
    Matrix3x4 xform;
    Vec3* out = GetRenderOrigin_140B72D70(coll, reinterpret_cast<Vec3*>(&xform));
    if (g_pDebugOverlay_14D4ECC50)
    {
        using Fn = void (*)(DebugOverlay*, const Vec3*, const Vec3*, const Vec3*, s32, s32, s32, s32, bool, f32);
        reinterpret_cast<Fn>(g_pDebugOverlay_14D4ECC50->vtbl[1])(
            g_pDebugOverlay_14D4ECC50,
            out,
            &coll->mins,
            &coll->maxs,
            r,
            g,
            b,
            a,
            g_pCvarOverlay_14234A6C8->value == 0,
            duration);
    }
}

// @decomp va=0x140be8440 size=130 status=cleaned symbol=Ent_GetCachedVec_140BE8440 name=sub_140be8440 subsys=particles
extern "C" DECOMP_NOINLINE Vec3* Ent_GetCachedVec_140BE8440(EntBE8* self, Vec3* out)
{
    EntBE8Sub* sub = self->ptrSub ? self->ptrSub : reinterpret_cast<EntBE8Sub*>(self->inlineSub);
    if (sub->flag18A)
    {
        out->x = sub->vec190.x;
        out->y = sub->vec190.y;
        out->z = sub->vec190.z;
        return out;
    }
    Vec3 tmp;
    ComputeFallbackVec_140BE1970(self, &tmp, true);
    out->x = tmp.x;
    out->y = tmp.y;
    out->z = tmp.z;
    return out;
}
