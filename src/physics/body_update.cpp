// @decomp-ltcg
#include "tier0/platform.h"

namespace {
struct Vec3 { float x, y, z; };
struct Shape {
    byte pad[0x80];
    Vec3 center;
};
struct Collision {
    byte pad[0xc0];
    Shape* shape;
};
struct Body {
    byte pad[0x60];
    float rotation[3][4];
    byte pad90[0x20];
    Vec3 position;
    byte padBC[0x14];
    Collision** collisions;
    int count;
    byte padDC[0xb4];
    Vec3 previous;
    byte pad19C[4];
    Vec3 angles;
};
struct PhysicsObject { void* methods; Body* body; };
extern "C" const Vec3 g_ZeroVector_167215060;
extern "C" void SetBodyPosAng_140A888B0(Body*, const Vec3*, const Vec3*, bool, byte);

static FORCEINLINE float Dot(const float* row, const Vec3& v)
{
    return row[0] * v.x + row[1] * v.y + row[2] * v.z;
}
}

extern "C" DECOMP_NOINLINE Vec3* CalcBodyPos_140A885C0(Vec3* out, const Body* body, const Vec3* input)
{
    Shape* shape = body->count ? body->collisions[0]->shape : nullptr;
    Vec3 origin = shape ? Vec3{-shape->center.x, -shape->center.y, -shape->center.z} : g_ZeroVector_167215060;
    out->x = Dot(body->rotation[0], origin);
    out->y = Dot(body->rotation[1], origin);
    out->z = Dot(body->rotation[2], origin);
    out->x += input->x;
    out->y += input->y;
    out->z += input->z;
    return out;
}

static FORCEINLINE void StoreAngles(Vec3& dest, const Vec3& src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

// @decomp va=0x140a889b0 symbol=UpdateBodyTransform_140A889B0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateBodyTransform_140A889B0(Body* body, const Vec3* pos, const Vec3* ang, bool skip, byte flag)
{
    Vec3 local;
    CalcBodyPos_140A885C0(&local, body, pos);
    body->position.x = local.x;
    body->position.y = local.y;
    body->position.z = local.z;
    StoreAngles(body->angles, *ang);
    if (!skip)
    {
        StoreAngles(body->previous, *ang);
        SetBodyPosAng_140A888B0(body, &local, ang, true, flag);
    }
}
