// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/shared/line_ray.h"
#include <xmmintrin.h>
#include <string.h>

namespace
{
using LineTrace::Ray;
struct TraceEntHit { u8 pad[0x38]; s32 m_i38; };
struct Vec4
{
    float x, y, z, w;
};

struct TraceBuf
{
    Vec4 m_v00;          // +0x00
    Vec4 m_v10;          // +0x10
    u32      m_n20;          // +0x20
    u32      m_n24;          // +0x24
    u32      m_n28;          // +0x28
    u32      m_n2C;          // +0x2C
    float    m_flFraction;   // +0x30
    u32      m_n34;          // +0x34
    u8       m_b38;          // +0x38
    u8       m_b39;          // +0x39
    u8       m_b3A;          // +0x3A
    u8       m_b3B;          // +0x3B
    u32      m_pad3C;        // +0x3C
    Vec4     m_v40;          // +0x40
    u32      m_n50;          // +0x50
    u32      m_n54;          // +0x54
    u16      m_w58;          // +0x58
    u16      m_w5A;          // +0x5A
    u32      m_n5C;          // +0x5C
    TraceEntHit* m_pEnt60;          // +0x60
    u32      m_n68;          // +0x68
    u32      m_n6C;          // +0x6C
    u8       m_Tail70[0x110];// +0x70 .. +0x180
};

static_assert(sizeof(TraceBuf) == 0x180, "Trace size");

struct EngineTrace
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, u32, void*, TraceBuf*) = 0;
};
struct ConVarInt { u8 pad[0x6c]; s32 m_nValue; };
}

extern "C" Vec4 g_TraceVec_14131BA60;
extern "C" EngineTrace* g_EngineTraceServer_14D4EC380;
extern "C" ConVarInt* cvar_142394A18;
extern "C" void InitLineRay_1401D1EB0(Ray*, const Vector*, const Vector*);
extern "C" void Particles_ApplyFade_140B37D60(TraceBuf*, const Vector*);
extern "C" EngineTrace* g_EngineTraceClient_14D413E80;
extern "C" ConVarInt* cvar_14232E468;
extern "C" void Phys_ApplyFade(TraceBuf*, const Vector*);

extern "C" TraceEntHit* g_WorldEnt_14D4ECEF8;
// Copy the defined trace fields and tail, preserving the padding at +0x3c.
static DECOMP_NOINLINE TraceBuf* GameTrace_CopyAssign_140220BF0(TraceBuf* dst, const TraceBuf* src)
{
    dst->m_v00 = src->m_v00;
    dst->m_v10 = src->m_v10;
    dst->m_n20 = src->m_n20;
    dst->m_n24 = src->m_n24;
    dst->m_n28 = src->m_n28;
    dst->m_n2C = src->m_n2C;
    dst->m_flFraction = src->m_flFraction;
    dst->m_n34 = src->m_n34;
    dst->m_b38 = src->m_b38;
    dst->m_b39 = src->m_b39;
    dst->m_b3A = src->m_b3A;
    dst->m_b3B = src->m_b3B;
    dst->m_v40 = src->m_v40;
    dst->m_n50 = src->m_n50;
    dst->m_n54 = src->m_n54;
    dst->m_w58 = src->m_w58;
    dst->m_w5A = src->m_w5A;
    dst->m_n5C = src->m_n5C;
    dst->m_pEnt60 = src->m_pEnt60;
    dst->m_n68 = src->m_n68;
    dst->m_n6C = src->m_n6C;
    memcpy(dst->m_Tail70, src->m_Tail70, 0x110);
    return dst;
}

// @decomp va=0x140fa36d0 size=359 symbol=ServerTraceHit_140FA36D0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerTraceHit_140FA36D0(const Vector* start, const Vector* end, void* filter, TraceBuf* out)
{
    if (out->m_pEnt60 && out->m_pEnt60 != g_WorldEnt_14D4ECEF8)
        return true;
    alignas(16) TraceBuf tr;
    memset(&tr, 0, sizeof(tr));
    tr.m_flFraction = 1.0f;
    _mm_store_ps(&tr.m_v40.x, _mm_loadu_ps(&g_TraceVec_14131BA60.x));
    tr.m_n50 = 0;
    alignas(16) Ray ray;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, start, end);
    ray.mode = 2;
    ray.flags = 0;
    g_EngineTraceServer_14D4EC380->TraceRay(&ray, 0x4640403bu, filter, &tr);
    if (cvar_142394A18->m_nValue)
        Particles_ApplyFade_140B37D60(&tr, end);
    TraceEntHit* hit = tr.m_pEnt60;
    if (hit)
    {
        TraceEntHit* prev = out->m_pEnt60;
        if (!prev)
        {
            GameTrace_CopyAssign_140220BF0(out, &tr);
            if (out->m_pEnt60 != g_WorldEnt_14D4ECEF8)
                return true;
        }
        else if (prev == g_WorldEnt_14D4ECEF8 && hit != g_WorldEnt_14D4ECEF8)
        {
            GameTrace_CopyAssign_140220BF0(out, &tr);
            return true;
        }
    }
    return false;
}

// @decomp va=0x1409db510 size=349 symbol=ClientTraceHit_1409DB510 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientTraceHit_1409DB510(const Vector* start, const Vector* end, void* filter, TraceBuf* out)
{
    if (out->m_pEnt60 && out->m_pEnt60->m_i38 != 0)
        return true;
    alignas(16) TraceBuf tr;
    memset(&tr, 0, sizeof(tr));
    tr.m_flFraction = 1.0f;
    _mm_store_ps(&tr.m_v40.x, _mm_loadu_ps(&g_TraceVec_14131BA60.x));
    tr.m_n50 = 0;
    alignas(16) Ray ray;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, start, end);
    ray.mode = 2;
    ray.flags = 0;
    g_EngineTraceClient_14D413E80->TraceRay(&ray, 0x4640403bu, filter, &tr);
    if (cvar_14232E468->m_nValue)
        Phys_ApplyFade(&tr, end);
    if (tr.m_pEnt60)
    {
        TraceEntHit* prev = out->m_pEnt60;
        if (!prev)
        {
            GameTrace_CopyAssign_140220BF0(out, &tr);
            if (out->m_pEnt60->m_i38 != 0)
                return true;
        }
        else if (prev->m_i38 == 0 && tr.m_pEnt60->m_i38 != 0)
        {
            GameTrace_CopyAssign_140220BF0(out, &tr);
            return true;
        }
    }
    return false;
}
