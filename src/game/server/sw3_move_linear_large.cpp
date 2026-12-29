// Server CFuncMoveLinear helper: spawn move linear.
// @decomp-flags /fp:precise
#include <intrin.h>
#include <math.h>
namespace MoveLinear
{
struct Edicts { char pad[0x40]; short flags[16384]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector
{
    float x, y, z;
    Vector operator+(const Vector& v) const { return {x+v.x, y+v.y, z+v.z}; }
    Vector operator-(const Vector& v) const { return {x-v.x, y-v.y, z-v.z}; }
    Vector operator*(float f) const { return {x*f, y*f, z*f}; }
    Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    float DotAbs(const Vector& v) const
    {
        return float(fabs(double(x * v.x))) + float(fabs(double(y * v.y))) + float(fabs(double(z * v.z)));
    }
};
struct Collision { char pad[16]; Vector mins, maxs; };
struct Brush
{
    char pad[0x58];
    short index;
    char gap1[0x68 - 0x5a];
    const char* model;
    char gap2[0x328 - 0x70];
    Collision collision;
    char gap3[0x484 - 0x350];
    float speed;
    char gap4[8];
    void* touch;
    char gap5[0x554 - 0x498];
    Vector origin;
    char gap6[0xb1c - 0x560];
    float lip;
    Vector start, end;
    char gap7[0xb64 - 0xb38];
    Vector destination;
    char gap8[0xb90 - 0xb70];
    Vector direction;
    char gap9[0xbb0 - 0xb9c];
    void* callback;
    int reserved;
    float fraction, distance;
};
extern __declspec(noalias) void AngleVectors_14042C150(const Vector&, Vector*);
extern void SetMoveType_140CFA4A0(Brush*, int, int);
extern void SetModel_140B61AB0(Brush*, const char*);
extern void SetSolid_140B72690(Collision*, int);
}
using namespace MoveLinear;

// @decomp va=0x140d52f90 symbol=SpawnMoveLinear status=cleaned name=CFuncMoveLinear::vfunc_23 subsys=server_and_world
extern "C" void SpawnMoveLinear(Brush* self)
{
    Vector angles = {self->direction.x, self->direction.y, self->direction.z};
    Vector& dir = self->direction;
    AngleVectors_14042C150(angles, &dir);
    SetMoveType_140CFA4A0(self, 8, 0);
    SetModel_140B61AB0(self, self->model ? self->model : "");
    if (self->speed <= 0)
        self->speed = 100;
    if (self->distance <= 0)
    {
        Vector size = self->collision.maxs - self->collision.mins - Vector{2, 2, 2};
        self->distance = dir.DotAbs(size) - self->lip;
    }
    self->start = self->origin - dir * self->distance * self->fraction;
    self->end = self->start + dir * self->distance;
    const Vector& pos = self->origin;
    Vector& dest = self->destination;
    if (pos.x != dest.x || pos.y != dest.y || pos.z != dest.z)
    {
        if (self->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[self->index], 0x200);
        dest = pos;
    }
    self->touch = nullptr;
    self->callback = nullptr;
    SetSolid_140B72690(&self->collision, 6);
}
