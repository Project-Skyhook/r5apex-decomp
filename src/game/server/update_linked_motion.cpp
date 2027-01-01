// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <stddef.h>
#include <math.h>
#include <intrin.h>
#include <cstring>
#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
namespace LinkedMotion
{
struct Vector
{
    float x, y, z;
};
struct Rect
{
    float x, y, z, w;
};

struct Entity;
struct Methods
{
    void* pad[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
};
struct Entity
{
    Methods* vt;
    byte pad8[0x230 - 8];
    u32 dirty;
    byte flags;
    byte pad235[0x310 - 0x235];
    u32 parent;
    byte pad314[0x338 - 0x314];
    Rect bounds;
    float maxY, maxZ;
    byte pad350[0x3c4 - 0x350];
    u32 ground;
    byte pad3c8[0x408 - 0x3c8];
    float tx;
    byte pad40c[12];
    float ty;
    byte pad41c[12];
    float tz;
    byte pad42c[0x450 - 0x42c];
    Vector origin;
    byte pad45c[0x48c - 0x45c];
    int health;
    byte pad490[0x5b00 - 0x490];
    float step;
    byte pad5b04[0x6924 - 0x5b04];
    u32 partner;
    bool allowSnap;
};
struct Entry
{
    Entity* entity;
    u32 serial;
    byte rest[36];
};
struct Frame
{
    byte pad[0x30];
    float dt;
};
struct alignas(8) Query
{
    byte pad[24];
    Rect bounds;
    float maxY, maxZ;
    Vector translation;
    byte remaining[36];
};
struct alignas(8) Trace
{
    byte pad[0x39];
    bool startSolid;
    byte remaining[0x180 - 0x3a];
};
static_assert(offsetof(Entity, partner) == 0x6924, "partner");
extern "C" Entry g_Slots_14241F1A8[];
extern "C" Frame* g_Frame_14D4EC368;
extern "C" void InitTraceQuery_140BAE8A0(Entity*, void*, Query*);
extern "C" void RefreshOrigin_140D00790(Entity*);
extern "C" void TraceFilteredHull_140BB20C0(Query*, const Vector*, const Vector*, Trace*);
extern "C" void SetOrigin_140D01340(Entity*, const Vector*);
extern "C" bool StepTrace_140BB1C00(Query*, const Vector*, const Vector*, float, bool, Vector*);
extern "C" float Speed_140BF5350(Entity*, int);
extern "C" const Vector* GetPosition_140B38600(Entity*);
static FORCEINLINE Entity* Resolve(u32 h)
{
    if (h == ~0u)
        return nullptr;
    Entry& slot = g_Slots_14241F1A8[IndexOps::ThroughCarry(u16(h))];
    return slot.serial == (h >> 16) ? slot.entity : nullptr;
}
static FORCEINLINE void Refresh(Entity* e)
{
    if (u8(e->dirty >> 11) & 1)
        RefreshOrigin_140D00790(e);
}
static FORCEINLINE float Mag(float a)
{
    return float(fabs(double(a)));
}
static FORCEINLINE float Max(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
// Copy the packed X and Y components together without converting their bits.
static FORCEINLINE void CopyOrigin(Vector& out, const Vector& origin)
{
    __m128d xy = _mm_load_sd(reinterpret_cast<const double*>(&origin));
    u32 bits;
    memcpy(&bits, &origin.z, 4);
    _mm_store_sd(reinterpret_cast<double*>(&out), xy);
    memcpy(&out.z, &bits, 4);
}
static_assert(sizeof(Vector) == 12 && offsetof(Vector, z) == 8, "Packed position");
static_assert(sizeof(Entry) == 48 && sizeof(Query) == 96 && sizeof(Trace) == 384, "Server trace layout");
static_assert(offsetof(Entity, origin) == 0x450 && offsetof(Entity, step) == 0x5b00, "Movement fields");
// Move the linked entity with its own hull. A blocked move can also pull its
// player parent back toward the reachable position, limited to one frame of travel.
// @decomp va=0x140ddcb20 symbol=LinkedMotion_Update_140DDCB20 status=cleaned name=UpdateLinkedMotion
// subsys=server_and_world
extern "C" void LinkedMotion_Update_140DDCB20(Entity* self)
{
    Entity* partner = Resolve(self->partner);
    if (!partner)
        return;
    // Use the partner bounds and the translation column of its world transform.
    Query query;
    InitTraceQuery_140BAE8A0(self, nullptr, &query);
    {
        u32 dirty = partner->dirty;
        Rect rect = partner->bounds;
        float mz = partner->maxZ;
        query.bounds = rect;
        float my = partner->maxY;
        query.maxY = my;
        query.maxZ = mz;
        if (u8(dirty >> 11) & 1)
            RefreshOrigin_140D00790(partner);
    }
    {
        float tx = partner->tx;
        u32 dirty = self->dirty;
        _ReadBarrier();
        float ty = partner->ty;
        query.translation.x = tx;
        float tz = partner->tz;
        query.translation.z = tz;
        query.translation.y = ty;
        if (u8(dirty >> 11) & 1)
            RefreshOrigin_140D00790(self);
    }
    Vector target = self->origin;
    if (self->allowSnap)
    {
        Trace trace;
        TraceFilteredHull_140BB20C0(&query, &target, &target, &trace);
        if (!trace.startSolid)
        {
            SetOrigin_140D01340(partner, &target);
            return;
        }
    }
    Refresh(partner);
    Vector start;
    u32 groundId;
    {
        groundId = static_cast<volatile Entity*>(self)->ground;
        CopyOrigin(start, partner->origin);
    }
    Vector result;
    StepTrace_140BB1C00(&query, &start, &target, self->step, Resolve(groundId) != nullptr, &result);
    SetOrigin_140D01340(partner, &result);
    Entity* parent = Resolve(self->parent);
    if (!parent || !parent->vt->IsPlayer(parent) || Resolve(parent->parent))
        return;
    float x = result.x - target.x, y = result.y - target.y, z = result.z - target.z;
    if (Max(Max(Mag(x), Mag(y)), Mag(z)) <= 0.01f)
        return;
    float limit = Speed_140BF5350(self, self->health <= 0 ? 2 : (self->flags >> 1) & 1) * g_Frame_14D4EC368->dt;
    float dist = y * y + x * x + z * z;
    if (dist > limit * limit)
    {
        float scale = 1.f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dist)));
        x = scale * x * limit;
        y = scale * y * limit;
        z = scale * z * limit;
    }
    auto pos = GetPosition_140B38600(parent);
    x += pos->x;
    y += pos->y;
    z += pos->z;
    result.x = x;
    float height = parent->step;
    result.y = y;
    result.z = z;
    InitTraceQuery_140BAE8A0(parent, nullptr, &query);
    Refresh(parent);
    {
        CopyOrigin(start, parent->origin);
    }
    StepTrace_140BB1C00(&query, &start, &result, height, true, &target);
    SetOrigin_140D01340(parent, &target);
}
} // namespace LinkedMotion
