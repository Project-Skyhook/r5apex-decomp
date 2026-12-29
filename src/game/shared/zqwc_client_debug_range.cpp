// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace ClientDebugRange
{
struct Vector { float x,y,z; };
struct Matrix { float m[3][4]; };
struct Color { byte r,g,b,a; };
struct Settings
{
    byte pad[0x78];
    Vector mins,maxs;
    int index;
    bool local;
};
struct Context
{
    byte pad[0x50];
    float time;
};
extern "C" void Position_140B17CA0(Context*, int, float, Vector*);
extern "C" __declspec(noalias) void Transform_140B18150(Context*, int, float, Matrix*);
extern "C" __declspec(noalias) void AngleMatrix_14042CFC0(const Vector*, Matrix*);
extern "C" void DrawBox_1403371E0(const Matrix*, const Vector*, const Vector*, Color, bool);
extern "C" const Vector g_ZeroAngles_167215070;

FORCEINLINE void Rotate(const Vector& v, const Matrix& mat, Vector& out)
{
    out.x = v.x * mat.m[0][0] + v.y * mat.m[0][1] + v.z * mat.m[0][2];
    out.y = v.x * mat.m[1][0] + v.y * mat.m[1][1] + v.z * mat.m[1][2];
    out.z = v.x * mat.m[2][0] + v.y * mat.m[2][1] + v.z * mat.m[2][2];
}

// @decomp va=0x140ab3bc0 symbol=DrawParticleRange_140AB3BC0 status=cleaned name=DrawParticleRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DrawParticleRange_140AB3BC0(const Settings* self, Context* ctx)
{
    Matrix transform;
    Vector origin;
    origin.x = 0.f;
    origin.y = 0.f;
    origin.z = 0.f;
    Vector mins = self->mins;
    Vector maxs = self->maxs;
    if (self->local)
    {
        Transform_140B18150(ctx,self->index,ctx->time,&transform);
        Rotate(self->mins,transform,mins);
        Rotate(self->maxs,transform,maxs);
    }
    else
        Position_140B17CA0(ctx,self->index,ctx->time,&origin);
    Color color = {192,192,0,255};

    AngleMatrix_14042CFC0(&g_ZeroAngles_167215070,&transform);
    transform.m[0][3] = origin.x;
    transform.m[1][3] = origin.y;
    transform.m[2][3] = origin.z;
    DrawBox_1403371E0(&transform,&mins,&maxs,color,false);
}
}


