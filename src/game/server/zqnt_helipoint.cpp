// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace HelicopterPath
{
struct Vector
{
    float x, y, z;
    Vector operator-(const Vector& v) const { return {x-v.x, y-v.y, z-v.z}; }
    float Dot(const Vector& v) const { return y*v.y + x*v.x + z*v.z; }
    float Length() const { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(Dot(*this)))); }
};
struct Waypoint
{
    Vector position;
    byte pad[0x20 - 12];
    unsigned flags;
    Waypoint* next;
};
struct Path { byte pad[0x10]; Waypoint* first; };
struct Navigator { byte pad[0x40]; Path* path; };
struct Settings { byte pad[0x1684]; float lookAhead; byte gap[0x1e10 - 0x1688]; };
struct Helicopter
{
    byte pad[0x230];
    unsigned flags;
    byte gap[0x450 - 0x234];
    Vector origin;
    byte gap2[0x5b40 - 0x45c];
    int type;
    byte gap3[0x5c28 - 0x5b44];
    Navigator* navigator;
    byte gap4[0x6650 - 0x5c30];
    Vector goal;
    byte gap5[16];
    int target;
    byte gap6[0x66a8 - 0x6670];
    bool following;
    byte gap7[0x6728 - 0x66a9];
    float progress;
    byte gap8[0x675c - 0x672c];
    float distance;
};
extern float g_Epsilon_163FEA524;
extern Settings* g_Settings_165E4B850;
extern void SetTarget_140CB12F0(Helicopter*, void*);
extern void CalcPosition_140D00790(Helicopter*);

// @decomp va=0x140d2ce10 symbol=FollowWaypoint_140D2CE10 status=cleaned name=FollowWaypoint subsys=server_and_world
extern "C" void FollowWaypoint_140D2CE10(Helicopter* self)
{
    Waypoint* first = self->navigator->path->first;
    self->target = -1;
    SetTarget_140CB12F0(self, nullptr);
    self->following = true;
    self->goal.x = first->position.x;
    self->goal.y = first->position.y;
    self->goal.z = first->position.z;
    self->progress = 0;
    self->distance = 0;

    Waypoint* point = self->navigator->path->first;
    if (!point)
        return;
    if (byte(self->flags >> 11) & 1)
        CalcPosition_140D00790(self);
    Vector dir = point->position - self->origin;
    float length = dir.Length();
    float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_Epsilon_163FEA524)));
    dir.x *= inv;
    dir.y *= inv;
    dir.z *= inv;
    float limit = g_Settings_165E4B850[self->type].lookAhead;
    while (Waypoint* next = point->next)
    {
        Vector delta = next->position - point->position;
        float along = delta.Dot(dir);
        if (along < 0)
            break;
        self->distance += along;
        if (self->distance + length > limit)
            break;
        float dist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z)));
        if (along < dist * 0.707106781187)
            break;
        point = next;
    }
    if (point->flags & 0x10)
        self->distance += limit;
}
}
