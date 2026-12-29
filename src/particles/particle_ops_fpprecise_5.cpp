// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from particle_ops_fpprecise_3.cpp ---
namespace ag_u0 {
// Source Engine C_OP_FadeOut operator initialization helper (/fp:precise).


struct FadeOutOp
{
    u8     pad_00[0x70];
    float  f70;
    float  f74;
    float  f78;
    u8     f7c;
    u8     pad_7d[3];
    float  f80;
    u8     pad_84[0x0c];
    __m128 inv90;
    u8     fa0;
    u8     pad_a1[7];
    void*  fnA8;
};

extern "C" {
extern void* g_FadeOutTable_1414d1cb0[2][2][2];
}

// @decomp va=0x140acf420 symbol=C_OP_FadeOut_vfunc_1 status=cleaned name=C_OP_FadeOut::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_FadeOut_vfunc_1(FadeOutOp* self)
{
    float raw = self->f80;
    float frac = (raw == 0.0f) ? 0.5f : raw;
    if (frac < 0.01f)
        frac = 0.01f;
    else if (frac > 0.99f)
        frac = 0.99f;
    __m128 d = _mm_set1_ps(frac);
    __m128 r = _mm_rcp_ps(d);
    r = _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(r, r), d));
    self->inv90 = _mm_sub_ps(r, _mm_set1_ps(2.0f));
    bool randExp = (self->f70 != self->f74);
    self->fa0 = randExp;
    if (randExp && self->f70 == 0.0f)
    {
        self->f74 = 0x1p-23f;
        self->f70 = 0x1p-23f;
    }
    self->fnA8 = g_FadeOutTable_1414d1cb0[randExp][self->f7c != 0][raw == 0.5f];
}
} // namespace ag_u0

// --- Merged from particle_ops_fpprecise_4.cpp ---
namespace ag_u1 {
// Source Engine particle operator parameter clamping helpers.


static FORCEINLINE s32 ClampInt(s32 v, s32 lo, s32 hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

static FORCEINLINE float ClampFloatRef(const float& v, const float& lo, const float& hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

// @decomp va=0x140aca070 symbol=C_OP_DistanceEmitter_vfunc_1 status=cleaned name=C_OP_DistanceEmitter::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_DistanceEmitter_vfunc_1(u8* self)
{
    *reinterpret_cast<s32*>(self + 0x80) = ClampInt(*reinterpret_cast<s32*>(self + 0x80), 0, 2);
    *reinterpret_cast<s32*>(self + 0x7c) = ClampInt(*reinterpret_cast<s32*>(self + 0x7c), -1, 0x40);
    *reinterpret_cast<s32*>(self + 0x78) = ClampInt(*reinterpret_cast<s32*>(self + 0x78), -1, 0x40);
    *reinterpret_cast<float*>(self + 0x70) = ClampFloatRef(*reinterpret_cast<float*>(self + 0x70), 0.01f, 3.402823466e+38f);
    *reinterpret_cast<float*>(self + 0x84) = ClampFloatRef(*reinterpret_cast<float*>(self + 0x84), 0.0f, 3.402823466e+38f);
}
} // namespace ag_u1

// --- Merged from particle_ops_fpprecise_5.cpp ---
namespace ag_u2 {
// Source Engine entity highlight parameter accessors.


struct HighlightObj
{
    u8  pad_00[0x1e0];
    u32 packed[8];
};

extern "C" void __cdecl Warning_1408ddb70(const char* fmt, ...);

// @decomp va=0x140b5a450 symbol=Highlight_GetFade_140B5A450 status=cleaned name=sub_140b5a450 subsys=particles
extern "C" DECOMP_NOINLINE float Highlight_GetFade_140B5A450(HighlightObj* self, s32 ctxId)
{
    if (ctxId < 0 || ctxId >= 8)
    {
        Warning_1408ddb70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, ctxId);
        return 0.0f;
    }
    u32 v = *reinterpret_cast<volatile u32*>(&self->packed[ctxId]);
    return (static_cast<float>(static_cast<u8>(v >> 16)) * 8.0f) / 255.0f;
}
} // namespace ag_u2

// --- Merged from particle_ops_fpprecise_6.cpp ---
namespace ag_u3 {
// Source Engine particles: networked Vec3 setter.

namespace
{
struct Vec3_nv
{
    f32 x, y, z;
};
} // namespace

// @decomp va=0x140b38860 symbol=SetNetVec3_140B38860 status=cleaned name=sub_140b38860 subsys=particles
extern "C" DECOMP_NOINLINE void SetNetVec3_140B38860(u8* self, const Vec3_nv* val)
{
    Vec3_nv* dst = reinterpret_cast<Vec3_nv*>(self + 0x3cc);
    if (val->x != dst->x || val->y != dst->y || val->z != dst->z)
    {
        u8* owner = reinterpret_cast<u8*>(dst) - 0x3cc;
        typedef void (__fastcall* ChangedFn)(u8*, Vec3_nv*);
        reinterpret_cast<ChangedFn>((*reinterpret_cast<void***>(owner))[0x728 / 8])(owner, dst);
        dst->x = val->x;
        dst->y = val->y;
        dst->z = val->z;
    }
}
} // namespace ag_u3

// --- Merged from particle_ops_fpprecise_7.cpp ---
namespace ag_u4 {
// Source Engine particles: entity constructor.

namespace
{
struct GlobalVars_ct
{
    u8    pad_00[0x10];
    float curtime;
    u8    pad_14[0x64];
    u8*   m_pEdicts;
};
} // namespace

extern "C" {
extern GlobalVars_ct* g_pGlobals_14d4ec368;
extern void*          g_vtbl_1414daa50[];
void __fastcall sub_140ce3770(void* self, s32 flag);
}

static FORCEINLINE void MarkEdictDirty_ct(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        short* flags = reinterpret_cast<short*>(g_pGlobals_14d4ec368->m_pEdicts + 0x40);
        _InterlockedOr16(&flags[idx], 0x200);
    }
}

namespace
{
struct CNetF_b14
{
    float v;
    FORCEINLINE void Set(const float& x)
    {
        if (v != x)
        {
            MarkEdictDirty_ct(reinterpret_cast<u8*>(this) - 0xb14);
            v = x;
        }
    }
};

struct Ent_ct
{
    void*     vtbl;           // 0x000
    u8        pad_008[0x50];
    s16       edict58;        // 0x058
    u8        pad_05a[0xb10 - 0x5a];
    u32       f_b10;          // 0xb10
    CNetF_b14 f_b14;          // 0xb14
    u8        pad_b18[0x1c];
    u32       h_b34[10];      // 0xb34..0xb5b
    u8        pad_b5c[0x28];
    u32       z_b84[8];       // 0xb84..0xba3
    u32       pad_ba4;
    u32       z_ba8;          // 0xba8
    u32       z_bac;          // 0xbac
    u32       z_bb0;          // 0xbb0
    u32       h_bb4;          // 0xbb4
};
} // namespace

// @decomp va=0x140b6e4f0 symbol=Entity_Ctor_ct2 status=cleaned name=sub_140b6e4f0 subsys=particles
extern "C" DECOMP_NOINLINE Ent_ct* Entity_Ctor_ct2(Ent_ct* self)
{
    sub_140ce3770(self, 0);
    self->vtbl = g_vtbl_1414daa50;
    self->f_b10 = 0;
    self->f_b14.v = 0.0f;
    for (int i = 0; i < 10; ++i)
        self->h_b34[i] = 0xffffffffu;
    for (int i = 0; i < 8; ++i)
        self->z_b84[i] = 0;
    self->z_bac = 0;
    self->z_bb0 = 0;
    self->z_ba8 = 0;
    self->h_bb4 = 0xffffffffu;
    self->f_b14.Set(1.0f);
    return self;
}
} // namespace ag_u4

// --- Merged from particle_ops_fpprecise_8.cpp ---
namespace ag_u5 {
// Source Engine particles: exact entity handle predicates and weapon slot accessors.

namespace AgW4lParticlesExact
{
struct EntInfo_48
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8  pad10[0x20];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

struct EntBcfVtbl
{
    u8 m_pad00[0x5D0];
    s32 (*GetMask)(void* self); // +0x5D0
};

struct EntBcf
{
    EntBcfVtbl* vtbl;
};

struct HandleList_b5
{
    u8 pad00[0x08];
    u32 m_hA[9]; // +0x08..+0x2b
    u32 m_hB[6]; // +0x2c..+0x43
};

extern "C"
{
    extern EntInfo_48 g_EntList_14241F1A8[];
    extern u32 g_nOffset_142386148;
    void sub_140c422b0(void* self, void* a, void* b, s32 mask, void* self2, s32 flag, void* out);
}

struct CHandle_w4l
{
    u32 v;
    __forceinline u8* Get() const
    {
        if (v == 0xFFFFFFFFu)
            return nullptr;
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(v)];
        if (info->m_nSerial == static_cast<s32>(v >> 16))
            return info->m_pEntity;
        return nullptr;
    }
};

static __forceinline u8* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgW4lParticlesExact

using namespace AgW4lParticlesExact;

// @decomp va=0x140bcfa40 symbol=EntBcf_Check_140BCFA40 status=cleaned name=sub_140bcfa40 subsys=particles
extern "C" DECOMP_NOINLINE bool EntBcf_Check_140BCFA40(EntBcf* self, u8* arg)
{
    if (arg[0x38])
        return false;
    u8 out[0x180];
    sub_140c422b0(self, arg + 0x10, arg + 0x10, self->vtbl->GetMask(self), self, 8, out);
    return out[0x39] == 0;
}

// @decomp va=0x140bf8ad0 symbol=GetSubEntIfActive_140BF8AD0 status=cleaned name=sub_140bf8ad0 subsys=particles
extern "C" DECOMP_NOINLINE u8* GetSubEntIfActive_140BF8AD0(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x679C);
    if (ResolveHandle(h) && self[0x67B8])
        return ResolveHandle(h);
    return nullptr;
}

// @decomp va=0x140b51f80 symbol=HandleList_Contains_140B51F80 status=cleaned name=sub_140b51f80 subsys=particles
extern "C" DECOMP_NOINLINE bool HandleList_Contains_140B51F80(HandleList_b5* self, u8* target)
{
    if (!target)
        return false;
    for (s32 i = 0; i < 9; ++i)
    {
        u8* ent = (static_cast<u32>(i) < 9) ? ResolveHandle(self->m_hA[i]) : nullptr;
        if (target == ent)
            return true;
    }
    for (s32 i = 0; i < 6; ++i)
    {
        u8* ent = (static_cast<u32>(i) < 6) ? ResolveHandle(self->m_hB[i]) : nullptr;
        if (target == ent)
            return true;
    }
    return false;
}

// @decomp va=0x140b53310 symbol=GetWeaponBySlot_140B53310 status=cleaned name=sub_140b53310 subsys=particles
extern "C" DECOMP_NOINLINE u8* GetWeaponBySlot_140B53310(u8* self, u32 slot)
{
    if (slot >= 2)
        return nullptr;
    u8 idx = self[static_cast<s64>(static_cast<s32>(slot)) + 0x16D8];
    if (idx == 0xFD || idx == 0xFF)
        return nullptr;
    using GetMgrFn = u8* (__fastcall*)(u8*);
    u8* mgr = reinterpret_cast<GetMgrFn>((*reinterpret_cast<void***>(self))[0xA60 / 8])(self);
    if (idx >= 9)
        return nullptr;
    return reinterpret_cast<CHandle_w4l*>(mgr + static_cast<s64>(static_cast<s8>(idx)) * 4 + 0x08)->Get();
}

// @decomp va=0x140b53440 symbol=GetOffhandBySlot_140B53440 status=cleaned name=sub_140b53440 subsys=particles
extern "C" DECOMP_NOINLINE u8* GetOffhandBySlot_140B53440(u8* self, s32 slot)
{
    u8 idx = self[static_cast<s64>(slot) + 0x16EE];
    if (idx == 0xFF)
        return nullptr;
    using GetMgrFn = u8* (__fastcall*)(u8*);
    u8* mgr = reinterpret_cast<GetMgrFn>((*reinterpret_cast<void***>(self))[0xA60 / 8])(self);
    if (idx >= 6)
        return nullptr;
    return reinterpret_cast<CHandle_w4l*>(mgr + static_cast<s64>(static_cast<s8>(idx)) * 4 + 0x2C)->Get();
}

// @decomp va=0x140bf3340 symbol=GetEntOrFallbackFloat_140BF3340 status=cleaned name=sub_140bf3340 subsys=particles
extern "C" DECOMP_NOINLINE f32 GetEntOrFallbackFloat_140BF3340(u8* self)
{
    if (self[0x6ECC])
    {
        u32 h = *reinterpret_cast<u32*>(self + 0x1714);
        if (ResolveHandle(h))
            return *reinterpret_cast<f32*>(ResolveHandle(h) + 0x1A10);
    }
    u8* sub = *reinterpret_cast<u8**>(self + 0x5F08);
    return *reinterpret_cast<f32*>(sub + g_nOffset_142386148);
}
} // namespace ag_u5

// --- Merged from particle_ops_fpprecise_9.cpp ---
namespace ag_u6 {
// Particle animation channel reset helper.

namespace AgW4mAnimReset
{
struct AnimResetEnt
{
    u8 pad00[0xcfd];
    volatile u8 m_bSkipDirty; // +0xcfd
    u8 padCFE[0x84e];
    u8 m_bActive[0x14];       // +0x154c
    s32 m_nVal1560[4];        // +0x1560
    f32 m_flVal1570[4];       // +0x1570
    f32 m_flVal1580[4];       // +0x1580
    f32 m_flVal1590[4];       // +0x1590
    f32 m_flVal15a0[4];       // +0x15a0
};

extern "C" void MarkChanged_140B5DFD0(AnimResetEnt* self, s32 bits);
} // namespace AgW4mAnimReset

using namespace AgW4mAnimReset;

// @decomp va=0x140b43f00 symbol=AnimEnt_ResetChannel_140B43F00 status=cleaned name=sub_140b43f00 subsys=particles
extern "C" DECOMP_NOINLINE void AnimEnt_ResetChannel_140B43F00(AnimResetEnt* self, s32 ch)
{
    if (self->m_bActive[ch])
    {
        self->m_bActive[ch] = 0;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
    if (self->m_nVal1560[ch] != 0)
    {
        self->m_nVal1560[ch] = 0;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 0x28);
    }
    if (self->m_flVal1580[ch] != 1.0f)
    {
        self->m_flVal1580[ch] = 1.0f;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
    if (self->m_flVal1570[ch] != 0.0f)
    {
        self->m_flVal1570[ch] = 0.0f;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
    if (self->m_flVal1590[ch] != 0.2f)
    {
        self->m_flVal1590[ch] = 0.2f;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
    if (self->m_flVal15a0[ch] != 0.2f)
    {
        self->m_flVal15a0[ch] = 0.2f;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
}
} // namespace ag_u6
