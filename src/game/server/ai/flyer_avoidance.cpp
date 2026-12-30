#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace AIFlyer
{
struct TraceEngine
{
    void** vtable;
};

typedef __m128 TraceVec4;

struct TraceSurfaceData
{
    u32 words[4];
};

struct TraceTailBlob
{
    u8 bytes[0x110];
};

struct TraceResult
{
    TraceVec4 startpos;     // +0x00
    TraceVec4 endpos;       // +0x10
    TraceVec4 plane;        // +0x20
    float fraction;         // +0x30
    int contents;           // +0x34
    u8 dispFlags;           // +0x38
    u8 allsolid;            // +0x39
    u8 startsolid;          // +0x3A
    u8 flags;               // +0x3B
    u32 pad3C;
    TraceSurfaceData surface; // +0x40
    float fractionleftsolid; // +0x50
    int contents2;          // +0x54
    u16 surfaceProps;       // +0x58
    u16 surfaceFlags;       // +0x5A
    int physicsbone;        // +0x5C
    void* m_pEnt;           // +0x60
    int hitbox;             // +0x68
    int hitgroup;           // +0x6C
    TraceTailBlob tail;     // +0x70..0x180
};

struct TraceFilterBuf
{
    void* vtable;           // +0x00
    u64 m_q[29];            // +0x08..0xF0
};

struct Collider
{
    struct Methods
    {
        void* reserved[21];
        int (*CollisionGroup)(Collider*);
    }* methods;
};

struct Flyer;
extern "C" void CalcAbsolutePosition_140D00790(Flyer*);

struct Flyer
{
    byte pad[0x10];
    Collider* collider;
    byte pad2[0x230 - 0x18];
    u32 flags;
    byte pad3[0x450 - 0x234];
    Vector origin;
    byte pad4[0x65c4 - 0x45c];
    u32 mask;
    byte pad5[0x6650 - 0x65c8];
    Vector velocity;

    DECOMP_NOINLINE Vector AvoidObstruction(float interval);

    FORCEINLINE Vector& GetOrigin()
    {
        if (static_cast<u8>(flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(this);
        return origin;
    }
};

extern "C" void DestroyVectorOwner_140716530(u8*);
extern "C" void InitTraceFilter_140C41730(TraceFilterBuf*, Flyer*, int);
extern "C" bool TraceCollision_140C41F70(byte*, Vector*, Vector*, int, void*, TraceResult*);
extern "C" TraceEngine* g_TraceEngine_14D4EC380;
extern "C" Vector g_ZeroVector_167215060;

static inline void CopyTraceResult(TraceResult& dst, const TraceResult& src)
{
    dst.startpos = src.startpos;
    dst.plane = src.plane;
    dst.endpos = src.endpos;
    dst.fraction = src.fraction;
    dst.contents = src.contents;
    dst.dispFlags = src.dispFlags;
    dst.allsolid = src.allsolid;
    dst.startsolid = src.startsolid;
    dst.flags = src.flags;
    dst.surface = src.surface;
    dst.fractionleftsolid = src.fractionleftsolid;
    dst.contents2 = src.contents2;
    dst.surfaceProps = src.surfaceProps;
    dst.surfaceFlags = src.surfaceFlags;
    dst.physicsbone = src.physicsbone;
    dst.m_pEnt = src.m_pEnt;
    dst.hitbox = src.hitbox;
    dst.hitgroup = src.hitgroup;
    dst.tail = src.tail;
}
}

// @decomp-flags /fp:precise
// @decomp va=0x140ec1f90 symbol=?AvoidObstruction@Flyer@AIFlyer@@QEAA?AUVector@@M@Z status=cleaned subsys=ai_and_nav
DECOMP_NOINLINE Vector AIFlyer::Flyer::AvoidObstruction(float interval)
{
    Vector delta = { interval * this->velocity.x, interval * this->velocity.y, interval * this->velocity.z };
    Vector& origin = this->GetOrigin();
    Vector end = { delta.x + origin.x, delta.y + origin.y, delta.z + origin.z };
    int traceMask = mask;
    Vector& start = this->GetOrigin();
    traceMask |= 0x20;
    TraceResult trace;
    TraceFilterBuf filter;
    InitTraceFilter_140C41730(&filter, this, this->collider->methods->CollisionGroup(this->collider));
    if (!TraceCollision_140C41F70(reinterpret_cast<byte*>(this), &start, &end, traceMask, &filter, &trace))
    {
        TraceResult fallback;
        using ClipTrace = void (*)(TraceEngine*, Collider*, Vector*, Vector*, int, void*, TraceResult*);
        reinterpret_cast<ClipTrace>(g_TraceEngine_14D4EC380->vtable[8])(
            g_TraceEngine_14D4EC380, this->collider, &start, &end, traceMask, &filter, &fallback);
        CopyTraceResult(trace, fallback);
    }
    DestroyVectorOwner_140716530(reinterpret_cast<u8*>(&filter));

    Vector result;
    if (trace.fraction == 1.0f)
        result = g_ZeroVector_167215060;
    else
    {
        const Vector& v = this->velocity;
        float speed = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v.x * v.x + v.y * v.y + v.z * v.z)));
        result = {
            trace.plane.m128_f32[0] * 0.5f * speed,
            trace.plane.m128_f32[1] * 0.5f * speed,
            trace.plane.m128_f32[2] * 0.5f * speed
        };
    }
    return result;
}
