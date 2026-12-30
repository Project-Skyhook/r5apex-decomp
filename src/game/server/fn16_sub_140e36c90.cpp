#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <intrin.h>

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

struct GroundEntity
{
    void** vtable;
    u8 pad8[0x8];
    u64 m_pCollision;       // +0x10
    u8 pad18[0x218];
    u32 m_iEFlags;          // +0x230
    u8 pad234[0x170];
    int m_nCollisionGroup;  // +0x3A4
    u8 pad3A8[0xA8];
    Vector m_vecAbsOrigin;  // +0x450
};

extern "C" void sub_140716530(void* filter);
extern "C" void sub_140BCF0E0(GroundEntity* ent, void* ground);
extern "C" void sub_140C41730(void* filter, GroundEntity* ent, int collisionGroup);
extern "C" bool sub_140C41F70(GroundEntity* ent, const Vector* start, const Vector* delta, u32 mask, void* filter, TraceResult* outTrace);
extern "C" void sub_140D00790(GroundEntity* ent);
extern "C" void sub_140D01340(GroundEntity* ent, const Vector* origin);

extern "C" u8 g_Global_1414EB548[];
extern "C" TraceEngine* g_Global_14D4EC380;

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

// @decomp-flags /fp:precise
// @decomp va=0x140e36c90 symbol=Func_140E36C90 status=cleaned name=sub_140e36c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Func_140E36C90(GroundEntity* ent, u32 mask, Vector* dir)
{
    sub_140BCF0E0(ent, nullptr);
    if (static_cast<u8>(ent->m_iEFlags >> 11) & 1)
        sub_140D00790(ent);

    Vector start = ent->m_vecAbsOrigin;
    float stepX = dir->x * 3.0f;
    float stepY = dir->y * 3.0f;
    float stepZ = dir->z * 3.0f;
    dir->x = dir->x * 256.0f;
    dir->y = dir->y * 256.0f;
    dir->z = dir->z * 256.0f;

    TraceResult trace;
    TraceFilterBuf filter;
    typedef void (*ClipTraceFn)(TraceEngine*, u64, const Vector*, const Vector*, u32, void*, TraceResult*);

    int attempt = 0;
    do
    {
        Vector delta;
        delta.x = start.x - dir->x;
        delta.y = start.y - dir->y;
        delta.z = start.z - dir->z;

        sub_140C41730(&filter, ent, ent->m_nCollisionGroup);
        filter.vtable = g_Global_1414EB548;
        filter.m_q[28] = 0;
        if (!sub_140C41F70(ent, &start, &delta, mask, &filter, &trace))
        {
            TraceResult altTrace;
            ((ClipTraceFn)g_Global_14D4EC380->vtable[8])(
                g_Global_14D4EC380, ent->m_pCollision, &start, &delta, mask, &filter, &altTrace);
            CopyTraceResult(trace, altTrace);
        }
        sub_140716530(&filter);

        if (!trace.allsolid)
            break;

        ++attempt;
        start.x += stepX;
        start.y += stepY;
        start.z += stepZ;
    } while (attempt < 3);

    if (attempt == 3)
        return -1;
    if (trace.fraction == 1.0f)
        return 0;

    sub_140D01340(ent, reinterpret_cast<const Vector*>(&trace.endpos));
    sub_140BCF0E0(ent, trace.m_pEnt);
    return 1;
}
