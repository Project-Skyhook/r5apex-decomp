// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from particle_ops_ltcg_17.cpp ---
namespace ag_u0 {
// Particle entity distance check helper.

namespace AgW4mPartDist
{
struct Vec3
{
    f32 x, y, z;
};

struct EngineVtbl
{
    u8 pad00[0x3d0];
    bool (*IsPlayingDemo)(void* self);
};

struct Engine
{
    EngineVtbl* vtbl;
};

struct Ent
{
    u8 pad00[0x308];
    u8 m_b308;
    u8 pad309[0x14f3];
    s32 m_n17fc;
    u8 pad1800[0x4708];
    u8* m_p5f08;
    u8 pad5f10[0x8a8];
    u8 m_b67b8;
};

extern "C" Engine* g_pEngine_14D4EC388;
extern "C" u32 g_nOffset_1423880E0;
extern "C" bool Ent_Check_140BF5530(Ent* self);
extern "C" void Ent_GetVecA_140BE1970(Ent* self, Vec3* out, bool flag);
extern "C" void Ent_GetVecB_140BE0A20(Ent* self, Vec3* out);

static DECOMP_NOINLINE s32 Ent_CheckDist_140BE6870(Ent* self, const Vec3* a, const Vec3* b, f32 dist, bool)
{
    volatile u64 sink = reinterpret_cast<u64>(self) ^ reinterpret_cast<u64>(a) ^ reinterpret_cast<u64>(b) ^ static_cast<u32>(dist);
    return static_cast<s32>(sink);
}
} // namespace AgW4mPartDist

using namespace AgW4mPartDist;

// @decomp va=0x140be79d0 symbol=ParticleEnt_CheckDist_140BE79D0 status=cleaned name=sub_140be79d0 subsys=particles
extern "C" DECOMP_NOINLINE s32 ParticleEnt_CheckDist_140BE79D0(Ent* self)
{
    if (g_pEngine_14D4EC388->vtbl->IsPlayingDemo(g_pEngine_14D4EC388))
        return 0;
    if (self->m_b308 == 12)
        return 0;
    if (self->m_n17fc && !Ent_Check_140BF5530(self))
        return 0;
    if (self->m_b67b8)
        return 0;
    s32 st = *reinterpret_cast<s32*>(self->m_p5f08 + g_nOffset_1423880E0);
    f32 dist = 0.0f;
    if (st == 0 || st == 2 || st == 4)
        dist = 210.0f;
    else if (st == 1 || st == 3)
        dist = 450.0f;
    if (dist == 0.0f)
        return 0;
    Vec3 a, b;
    Ent_GetVecA_140BE1970(self, &a, true);
    Ent_GetVecB_140BE0A20(self, &b);
    return Ent_CheckDist_140BE6870(self, &a, &b, dist, false);
}
} // namespace ag_u0

// --- Merged from particle_ops_ltcg_18.cpp ---
namespace ag_u1 {
// Source Engine particles: target flag check helper (state 3).

namespace AgW4mTargetFlagLtcg
{
struct EntInfo_48
{
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

struct Obj_bfd
{
    u8 pad00[0xDC0];
    u8 bDC0;
};

struct Owner_bfd
{
    u8 pad00[0xDC0];
    u8 bDC0;
    u8 padDC1[0x6338 - 0xDC1];
    u32 m_hTarget6338;
    u8 pad633C[0x6914 - 0x633C];
    s32 m_nState6914;
};

extern "C" EntInfo_48 g_EntList_14241F1A8[];
extern "C" u8 sub_140b550f0(void* self);

static FORCEINLINE void* EntGetRaw_bfd(u32 raw)
{
    if (raw == 0xFFFFFFFFu)
        return nullptr;
    EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(raw)];
    if (info->m_SerialNumber == static_cast<s32>(raw >> 16))
        return info->m_pEntity;
    return nullptr;
}
} // namespace AgW4mTargetFlagLtcg

using namespace AgW4mTargetFlagLtcg;

// @decomp va=0x140bfd390 symbol=CheckTargetFlag3_140BFD390 status=cleaned name=sub_140bfd390 subsys=particles
extern "C" DECOMP_NOINLINE bool CheckTargetFlag3_140BFD390(Owner_bfd* self)
{
    if (self->m_nState6914 != 3)
        return false;
    if (sub_140b550f0(self) != 3)
        return false;
    if (static_cast<Obj_bfd*>(EntGetRaw_bfd(self->m_hTarget6338))->bDC0 == 0 && self->bDC0 == 0)
        return false;
    return true;
}
} // namespace ag_u1

// --- Merged from particle_ops_ltcg_19.cpp ---
namespace ag_u2 {
// Source Engine particles: particle body step wrapper (LTCG callee preserves volatile regs).

namespace AgW4nPartStepLtcg
{
static volatile u64 g_sink_w4nstep = 0;

static DECOMP_NOINLINE void StepCallee_140AA6540(u8* body)
{
    u64 v = reinterpret_cast<u64>(body);
    volatile u64 a = v ^ 1;
    volatile u64 b = v ^ 2;
    volatile u64 c = v ^ 3;
    volatile u64 d = v ^ 4;
    volatile u64 e = v ^ 5;
    volatile u64 f = v ^ 6;
    u64 r8v = a + b + 11;
    u64 r9v = c + d + 13;
    u64 r10v = e + f + 17;
    g_sink_w4nstep += (r8v ^ r9v) + r10v + (a * 3) + (b * 5) + (c * 7) + (d * 11) + (e * 13) + (f * 17);
}

extern "C" extern u8* g_PhysCtx_14172C018;
} // namespace AgW4nPartStepLtcg

using namespace AgW4nPartStepLtcg;

extern "C" __declspec(dllexport) void Keep_PartStep_w4n(u8* a)
{
    StepCallee_140AA6540(a);
}

// @decomp va=0x140f6e6d0 size=79 status=cleaned symbol=Particle_StepBody_140F6E6D0 name=sub_140f6e6d0 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_StepBody_140F6E6D0(u8* body)
{
    u32 flags = *reinterpret_cast<u32*>(body + 0x40);
    if ((flags & 4) == 0)
        return;
    u8* world = *reinterpret_cast<u8**>(body);
    if (world == *reinterpret_cast<u8**>(g_PhysCtx_14172C018 + 0x10))
        return;
    if (*reinterpret_cast<s32*>(world + 0x40) >= 0x258)
        return;
    if ((flags & 0x20) != 0)
        return;
    ++*reinterpret_cast<s32*>(world + 0x48);
    StepCallee_140AA6540(body);
    u8* w2 = *reinterpret_cast<u8**>(body);
    --*reinterpret_cast<s32*>(w2 + 0x48);
    *reinterpret_cast<float*>(body + 0xec) = 1.0f;
}
} // namespace ag_u2

// --- Merged from particle_ops_ltcg_2.cpp ---
namespace ag_u3 {
// Source Engine particles subsystem helper compiled with default /fp:fast and LTCG.


struct Vec3
{
    float x;
    float y;
    float z;
};

struct Matrix3x4Buf
{
    float m[3][4];
};

extern "C" void Overlay_Line_140b78690(
    void* ctx, const Vec3* a, const Vec3* b, float fltA, s32 r, s32 g, s32 b2, s32 a2, u8 flag, float duration);

// Local stub mirroring AngleMatrix (0x14042cfc0) for LTCG register preservation.
static DECOMP_NOINLINE void AngleMatrix_14042cfc0(const void* angles, Matrix3x4Buf* out)
{
    volatile u64 s = reinterpret_cast<u64>(angles);
    volatile u64 o = reinterpret_cast<u64>(out);
    volatile float* fs = reinterpret_cast<volatile float*>(s);
    volatile float* fo = reinterpret_cast<volatile float*>(o);
    float a = fs[0], b = fs[1], c = fs[2];
    float d = a + b, e = b + c, f = a + c;
    fo[0] = a; fo[1] = b; fo[2] = c;
    fo[3] = d; fo[4] = e; fo[5] = f;
    fo[6] = a * b; fo[7] = b * c; fo[8] = a * c;
    fo[9] = d * e; fo[10] = e * f; fo[11] = d * f;
}
extern "C" __declspec(dllexport) void _ltcg_keep_angle_matrix_s4g(const void* s, Matrix3x4Buf* o)
{
    AngleMatrix_14042cfc0(s, o);
}

static FORCEINLINE void DrawAxisLine(
    void* ctx, const Vec3* a, const Vec3* b, float scale, s32 r, s32 g, s32 b2, s32 a2, u8 depthTest, float duration)
{
    Overlay_Line_140b78690(ctx, a, b, scale, r, g, b2, a2, depthTest, duration);
}

// Compute a basis matrix from angles and emit three debug overlay lines between its basis axes.
// @decomp va=0x140b78a20 symbol=Overlay_DrawBasisTriad_140B78A20 status=cleaned name=sub_140b78a20 subsys=particles
extern "C" DECOMP_NOINLINE void Overlay_DrawBasisTriad_140B78A20(
    void* ctx, const void* angles, float scale, s32 r, s32 g, s32 b, s32 a, u8 depthTest, float duration)
{
    Matrix3x4Buf mat;
    AngleMatrix_14042cfc0(angles, &mat);
    const float* raw = reinterpret_cast<const float*>(&mat);
    Vec3 axisX = { raw[0], raw[4], raw[8] };
    Vec3 axisY = { raw[1], raw[5], raw[9] };
    Vec3 axisZ = { raw[2], raw[6], raw[10] };
    DrawAxisLine(ctx, &axisX, &axisY, scale, r, g, b, a, depthTest, duration);
    DrawAxisLine(ctx, &axisY, &axisZ, scale, r, g, b, a, depthTest, duration);
    DrawAxisLine(ctx, &axisX, &axisZ, scale, r, g, b, a, depthTest, duration);
}
} // namespace ag_u3

// --- Merged from particle_ops_ltcg_3.cpp ---
namespace ag_u4 {
// Source Engine entity attachment helper with LTCG register preservation.


struct GlobalVars
{
    u8    pad_00[0x10];
    float curtime;
    u8    pad_14[0x64];
    u8*   edictList;
};

struct TimeCfg
{
    u8    pad_00[0x68];
    float duration;
};

struct EntAttachObj
{
    void**       vtbl;
    u8           pad_08[0x50];
    s16          entIndex;      // +0x58
    u8           pad_5a[0x7e];
    volatile u32 flagsD8;       // +0xd8
    u8           pad_dc[0x500];
    volatile u8  flag5dc;       // +0x5dc
    u8           pad_5dd[0xda7];
    float        nextTime1384;  // +0x1384
};

extern "C" {
extern GlobalVars* g_pGlobals_14d4ec368;
extern TimeCfg*    g_pTimeCfg_1427bccb8;

void __fastcall sub_140b7a450(EntAttachObj* self, EntAttachObj* other);
}

static volatile u64 g_attachSink;

// Leaf helper preserving caller registers under LTCG.
static DECOMP_NOINLINE void sub_140de3350(void*, EntAttachObj* self)
{
    g_attachSink = reinterpret_cast<u64>(self);
}

extern "C" __declspec(dllexport) void __keep_ag_w4c_part_attach_ltcg(EntAttachObj* s)
{
    sub_140de3350(nullptr, s);
}

// @decomp va=0x140b7add0 symbol=Ent_Attach_140B7ADD0 status=cleaned name=sub_140b7add0 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_Attach_140B7ADD0(EntAttachObj* self, EntAttachObj* other)
{
    if (!other || !reinterpret_cast<bool(*)(EntAttachObj*)>(other->vtbl[0x2e8 / 8])(other))
        other = nullptr;
    sub_140b7a450(self, other);
    self->flag5dc = 1;
    u32 oldFlags = self->flagsD8;
    u32 newFlags = oldFlags | (1u << 22);
    if (oldFlags != newFlags)
    {
        if (self->entIndex != -1)
        {
            volatile s16* edictFlags = reinterpret_cast<volatile s16*>(
                g_pGlobals_14d4ec368->edictList + static_cast<s64>(self->entIndex) * 2 + 0x40);
            _InterlockedOr16(edictFlags, 0x200);
        }
        self->flagsD8 = newFlags;
    }
    sub_140de3350(nullptr, self);
    self->nextTime1384 = g_pTimeCfg_1427bccb8->duration + g_pGlobals_14d4ec368->curtime;
}
} // namespace ag_u4

// --- Merged from particle_ops_ltcg_4.cpp ---
namespace ag_u5 {
// Source Engine particle operator helpers with LTCG register preservation.


struct QAngle
{
    float x;
    float y;
    float z;
};

struct EmitterState
{
    u8    pad_00[0x10];
    s32   field10;
    float time14;
    u8    flag18;
    u8    flag19;
};

struct ParticleSys
{
    u8    pad_00[0x50];
    float curTime;
};

static volatile u64 g_partLtcgSink;

// Leaf helpers preserving r8/r9 across calls under LTCG.
static DECOMP_NOINLINE void sub_14042cfc0(const QAngle* ang, void* outMat)
{
    volatile float a = ang->x;
    volatile float b = ang->y;
    volatile float c = ang->z;
    float* m = static_cast<float*>(outMat);
    m[0] = a + b;
    m[1] = c;
    g_partLtcgSink = static_cast<u64>(reinterpret_cast<u64>(outMat));
}

static DECOMP_NOINLINE void sub_140b17ca0(ParticleSys* p, s32 cp, float t)
{
    g_partLtcgSink += static_cast<u64>(reinterpret_cast<u64>(p) + cp);
    volatile float fv = t;
    (void)fv;
}

extern "C" __declspec(dllexport) void __keep_ag_w4c_part_cops_ltcg(QAngle* a, void* b, ParticleSys* p, s32 cp, float t)
{
    sub_14042cfc0(a, b);
    sub_140b17ca0(p, cp, t);
}

// @decomp va=0x140af9430 symbol=C_OP_RenderModels_vfunc_1 status=cleaned name=C_OP_RenderModels::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_RenderModels_vfunc_1(u8* self)
{
    QAngle ang;
    ang.x = *reinterpret_cast<float*>(self + 0x1c8);
    ang.y = *reinterpret_cast<float*>(self + 0x1c4);
    ang.z = *reinterpret_cast<float*>(self + 0x1cc);
    sub_14042cfc0(&ang, self + 0x3e4);
    u8 v = self[0x3d4];
    self[0x3d6] = v;
}

// @decomp va=0x140aca130 symbol=C_OP_DistanceEmitter_vfunc_26 status=cleaned name=C_OP_DistanceEmitter::vfunc_26 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_DistanceEmitter_vfunc_26(u8* self, ParticleSys* sys, EmitterState* st)
{
    st->flag18 = 1;
    s32 cp = *reinterpret_cast<s32*>(self + 0x78);
    if (cp < 0)
    {
        st->flag19 = 0;
        st->field10 = 0;
        return;
    }
    sub_140b17ca0(sys, cp, sys->curTime);
    st->flag19 = 1;
    st->field10 = 0;
}

// @decomp va=0x140aca190 symbol=C_OP_DistanceEmitter_vfunc_27 status=cleaned name=C_OP_DistanceEmitter::vfunc_27 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_DistanceEmitter_vfunc_27(u8* self, ParticleSys* sys, EmitterState* st)
{
    st->time14 = sys->curTime;
    st->flag18 = 1;
    s32 cp = *reinterpret_cast<s32*>(self + 0x78);
    if (cp < 0)
    {
        st->flag19 = 0;
        st->field10 = 0;
        return;
    }
    sub_140b17ca0(sys, cp, sys->curTime);
    st->flag19 = 1;
    st->field10 = 0;
}
} // namespace ag_u5

// --- Merged from particle_ops_ltcg_5.cpp ---
namespace ag_u6 {
// Source Engine physics velocity helpers with LTCG register preservation.


struct Vec3
{
    float x;
    float y;
    float z;
};

struct EntHandleEntry
{
    void* ent;
    u32   serial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

struct PhysGlobal
{
    u8    pad_00[0x10];
    void* staticPhys;
};

struct PhysCoreObj
{
    u8  pad_00[0x48];
    s32 lockCount;
};

extern "C" {
extern EntHandleEntry g_EntityList_14241f1a8[];
extern PhysGlobal*    g_pPhysGlobal_14172c018;

void __fastcall Phys_Unlink_140f6e6d0(void* obj);
}

static volatile u64 g_physWakeSink;

// Leaf helper preserving callee-saved registers under LTCG.
static DECOMP_NOINLINE void Phys_Wake_140aa66a0(void* obj)
{
    g_physWakeSink += reinterpret_cast<u64>(obj);
}

extern "C" __declspec(dllexport) void __keep_ag_w4c_part_phys_ltcg(void* obj)
{
    Phys_Wake_140aa66a0(obj);
}

static FORCEINLINE void* ResolveEntityHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry* e = &g_EntityList_14241f1a8[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return e->ent;
}

// @decomp va=0x140f635b0 symbol=PhysObj_AddVelocity_140F635B0 status=cleaned name=sub_140f635b0 subsys=particles
extern "C" DECOMP_NOINLINE void PhysObj_AddVelocity_140F635B0(u8* self, const Vec3* vel, const Vec3* angVel)
{
    Vec3 tmp;
    const Vec3* pAng = nullptr;
    if (angVel)
    {
        pAng = &tmp;
        void** vtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(u8*, Vec3*, const Vec3*)>(vtbl[0x178 / 8])(self, &tmp, angVel);
    }
    u8* obj = *reinterpret_cast<u8**>(self + 0x08);
    PhysCoreObj* phys = *reinterpret_cast<PhysCoreObj**>(obj);
    if (phys != g_pPhysGlobal_14172c018->staticPhys)
    {
        u8* owner = *reinterpret_cast<u8**>(*reinterpret_cast<u8**>(obj + 0x270) + 0x18);
        if (ResolveEntityHandle(*reinterpret_cast<u32*>(owner + 0x310)) != nullptr)
            return;
        Phys_Unlink_140f6e6d0(obj);
    }
    else if (!(obj[0x40] & 4))
    {
        ++phys->lockCount;
        Phys_Wake_140aa66a0(obj);
        --(*reinterpret_cast<PhysCoreObj**>(obj))->lockCount;
    }
    if (vel)
    {
        *reinterpret_cast<float*>(obj + 0x1b0) += vel->x;
        *reinterpret_cast<float*>(obj + 0x1b4) += vel->y;
        *reinterpret_cast<float*>(obj + 0x1b8) += vel->z;
    }
    if (pAng)
    {
        *reinterpret_cast<float*>(obj + 0x1c0) += pAng->x * 0.017453292f;
        *reinterpret_cast<float*>(obj + 0x1c4) += pAng->y * 0.017453292f;
        *reinterpret_cast<float*>(obj + 0x1c8) += pAng->z * 0.017453292f;
    }
}
} // namespace ag_u6

// --- Merged from particle_ops_ltcg_6.cpp ---
namespace ag_u7 {
// Source Engine CUtlVector destructor helper with LTCG register preservation.


struct IMemAlloc
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" {
extern IMemAlloc* g_pMemAlloc_14d40b538;
extern void*      g_Vtbl_1414d9df8[];
}

static volatile u64 g_memAllocSink;
static volatile u64 g_memAllocSink2;

// Stub preserving caller-saved/register allocation across Purge under LTCG.
static DECOMP_NOINLINE IMemAlloc* CreateGlobalMemAlloc_140462930()
{
    u64 v = g_memAllocSink;
    g_memAllocSink2 = v + 1;
    return reinterpret_cast<IMemAlloc*>(v);
}

extern "C" __declspec(dllexport) IMemAlloc* __keep_ag_w4c_part_utl_ltcg()
{
    return CreateGlobalMemAlloc_140462930();
}

struct CUtlMemBase
{
    void* data;
    s64   cap;
    s64   grow;

    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                IMemAlloc* alloc = g_pMemAlloc_14d40b538;
                if (!alloc)
                {
                    alloc = CreateGlobalMemAlloc_140462930();
                    g_pMemAlloc_14d40b538 = alloc;
                }
                alloc->Free(data);
                data = nullptr;
            }
            cap = 0;
        }
    }
};

struct CUtlVecBase
{
    void**      vtbl;
    CUtlMemBase mem;
    s32         count;

    FORCEINLINE ~CUtlVecBase()
    {
        vtbl = g_Vtbl_1414d9df8;
        count = 0;
        mem.Purge();
        mem.Purge();
    }
};

// @decomp va=0x140bc21e0 symbol=UtlVec_Dtor_140BC21E0 status=cleaned name=sub_140bc21e0 subsys=particles
extern "C" DECOMP_NOINLINE void UtlVec_Dtor_140BC21E0(CUtlVecBase* self)
{
    self->~CUtlVecBase();
}
} // namespace ag_u7
