// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Client floating-point math, movement, damage info, and Squirrel vector API helpers.
#include "tier0/platform.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// ===========================================================================
// ---------------------------------------------------------------------------
// Ground plane ceiling normal check
// ---------------------------------------------------------------------------

namespace GroundPlaneChecks
{

struct Vec3
{
    f32 x, y, z;
};

struct GroundPlaneState
{
    u8   pad_00[0x266C];
    Vec3 normal;
};

static FORCEINLINE f32 Dot(Vec3 a, Vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Returns true if the stored surface normal does not point straight down (ceiling).
// @decomp va=0x1408665a0 symbol=GroundPlane_IsNotCeiling status=cleaned name=GroundPlane::IsNotCeiling subsys=client_entities
extern "C" DECOMP_NOINLINE bool GroundPlane_IsNotCeiling(GroundPlaneState* self)
{
    Vec3 down = { 0.0f, 0.0f, -1.0f };
    return static_cast<f64>(Dot(self->normal, down)) > -0.999;
}

} // namespace GroundPlaneChecks

// ===========================================================================
namespace ClientTimerAndClampLeaves
{

struct GlobalVarsSim
{
    u8  pad_00[0x28];
    f32 m_flCurTime;
};

struct PlayerState
{
    u8  pad_00[0x16A8];
    f32 m_flVal_16A8;
    u8  pad_16AC[0x1190];
    f32 m_flVal_283C;
    f32 m_flVal_2840;
};

struct EntWithTimers
{
    u8  pad_00[0x1308];
    f32 m_flTimeA;
    f32 m_flTimeB;
};

extern "C"
{
    extern __m128 One_141312BB0;
    extern GlobalVarsSim* g_pGlobals_14171F448;
    extern void* g_pObj_14D415040;
    extern s32 g_arrCount_168592DD4;
    extern u64 g_arr_168590E00[];

    void sub_1408ddb70(const char* fmt, ...);
}

static FORCEINLINE f32 MaxF(f32 a, f32 b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE u8* AlignPtr8(u8* p)
{
    uintptr_t addr = reinterpret_cast<uintptr_t>(p);
    addr += static_cast<u32>(-static_cast<s32>(addr) & 7);
    return reinterpret_cast<u8*>(addr);
}

// @decomp va=0x1407b4f30 symbol=Rui_ReadPairRecip status=cleaned name=Rui::ReadPairRecip subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Rui_ReadPairRecip(u8* p)
{
    p = AlignPtr8(p);
    f32 a = *reinterpret_cast<f32*>(p + 0x10);
    f32 b = *reinterpret_cast<f32*>(p + 0x14);
    u8* out = *reinterpret_cast<u8**>(p + 8);
    __m128 ab = _mm_unpacklo_ps(_mm_set_ss(a), _mm_set_ss(b));
    ab = _mm_movelh_ps(ab, ab);
    _mm_storel_epi64(reinterpret_cast<__m128i*>(out + 8), _mm_castps_si128(ab));
    __m128 inv = _mm_div_ps(One_141312BB0, ab);
    _mm_storel_epi64(reinterpret_cast<__m128i*>(out + 0x10), _mm_castps_si128(inv));
    return p + 0x18;
}

// @decomp va=0x1407d4850 symbol=PlayerState_SetTimer16A8 status=cleaned name=PlayerState::SetTimer16A8 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerState_SetTimer16A8(PlayerState* self, f32 delay)
{
    self->m_flVal_16A8 = MaxF(0.0f, delay) + g_pGlobals_14171F448->m_flCurTime;
}

// @decomp va=0x14086e820 symbol=PlayerState_GetClamped2840 status=cleaned name=PlayerState::GetClamped2840 subsys=client_entities
extern "C" DECOMP_NOINLINE f32 PlayerState_GetClamped2840(const PlayerState* self)
{
    f32 v = self->m_flVal_2840;
    f32 m = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(v), _mm_set_ss(-1.0f)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(m), _mm_set_ss(1.0f)));
}

// @decomp va=0x14086e7f0 symbol=PlayerState_GetClamped283C status=cleaned name=PlayerState::GetClamped283C subsys=client_entities
extern "C" DECOMP_NOINLINE f32 PlayerState_GetClamped283C(const PlayerState* self)
{
    f32 v = self->m_flVal_283C;
    f32 m = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(v), _mm_set_ss(-1.0f)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(m), _mm_set_ss(1.0f)));
}

// @decomp va=0x14084c230 symbol=EntWithTimers_IsExpired status=cleaned name=EntWithTimers::IsExpired subsys=client_entities
extern "C" DECOMP_NOINLINE bool EntWithTimers_IsExpired(const EntWithTimers* self)
{
    return g_pGlobals_14171F448->m_flCurTime >= MaxF(self->m_flTimeA, self->m_flTimeB);
}

// @decomp va=0x14082d590 symbol=Achievement_Unlock status=cleaned name=Achievement::Unlock subsys=client_entities
extern "C" DECOMP_NOINLINE void Achievement_Unlock(s32 id)
{
    if (id < 0)
    {
        sub_1408ddb70("achievementId CANNOT be negative");
        return;
    }
    typedef void (*Fn)(void*, s32);
    void** vt = *reinterpret_cast<void***>(g_pObj_14D415040);
    reinterpret_cast<Fn>(vt[0x528 / 8])(g_pObj_14D415040, id);
}

// @decomp va=0x1407844a0 symbol=ClientSlots_Push status=cleaned name=ClientSlots::Push subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientSlots_Push(void* unused, u64 val)
{
    if (g_arrCount_168592DD4 < 15)
        g_arr_168590E00[g_arrCount_168592DD4++] = val;
}

} // namespace ClientTimerAndClampLeaves

// ===========================================================================
namespace ScriptDamageInfoApi
{

struct SQVMShared
{
    u8    pad_00[0x4428];
    void* m_pErrCtx;
    u8    pad_4430[0x08];
    s32   m_nErrFlag;
};

struct SQObject
{
    u32 type;
    u32 pad;
    union
    {
        u64   raw;
        s32   i;
        f32   f;
        void* p;
    };
};

struct SQState
{
    u8          pad_00[0x58];
    SQObject*   m_pArgs;
    SQVMShared* m_pShared;
    u8          pad_68[0x10];
    u32         m_nTop;
    u8          pad_7C[0x0C];
    SQObject*   m_pStack;
};

struct Vec3
{
    f32 x, y, z;
};

struct ScriptDmgInfo
{
    u8   pad_00[0x04];
    Vec3 m_vecA;
    Vec3 m_vecB;
};

struct ScriptDmgWrap
{
    u8             pad_00[0x08];
    ScriptDmgInfo* m_pInfo;
};

extern "C"
{
    extern u8 g_typeTag_142317F20[];
    extern Vec3 g_vecZero_167215060;

    void sub_141055b50(void* errCtx, SQState* s);
    void* sub_141056980(SQState* s, SQObject* obj, void* tag);
    void sub_1408ddb70(const char* msg);
}

static FORCEINLINE s32 RetOne(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag == 0)
        return 1;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

static FORCEINLINE ScriptDmgWrap* GetDmgWrap(SQState* s)
{
    SQObject obj = s->m_pArgs[1];
    if (obj.type == 0x1000001)
        return nullptr;
    return reinterpret_cast<ScriptDmgWrap*>(sub_141056980(s, &obj, g_typeTag_142317F20));
}

static FORCEINLINE s32 PushVec(SQState* s, Vec3 v)
{
    u32 top = s->m_nTop;
    s->m_nTop = top + 1;
    SQObject* dst = &s->m_pStack[top];
    struct SQVecObj
    {
        u32 type;
        f32 x, y, z;
    };
    SQVecObj tmp;
    tmp.type = 0x40000;
    tmp.x = v.x;
    tmp.y = v.y;
    tmp.z = v.z;
    if (dst->type & 0x08000000u)
    {
        u8* pOld = reinterpret_cast<u8*>(dst->p);
        *reinterpret_cast<SQVecObj*>(dst) = tmp;
        if (--(*reinterpret_cast<u32*>(pOld + 8)) == 0)
        {
            typedef void (*Fn)(void*);
            void** vt = *reinterpret_cast<void***>(pOld);
            reinterpret_cast<Fn>(vt[1])(pOld);
        }
    }
    else
    {
        *reinterpret_cast<SQVecObj*>(dst) = tmp;
    }
    return RetOne(s);
}

// @decomp va=0x140843b20 symbol=SQ_DamageInfo_GetVecA status=cleaned name=SQ_DamageInfo_GetVecA subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_DamageInfo_GetVecA(SQState* s)
{
    ScriptDmgWrap* w = GetDmgWrap(s);
    Vec3 v;
    if (w)
    {
        v = w->m_pInfo->m_vecA;
    }
    else
    {
        sub_1408ddb70("first parameter is not a ScriptDamageInfo object");
        v = g_vecZero_167215060;
    }
    return PushVec(s, v);
}

// @decomp va=0x1408444b0 symbol=SQ_DamageInfo_GetVecB status=cleaned name=SQ_DamageInfo_GetVecB subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_DamageInfo_GetVecB(SQState* s)
{
    ScriptDmgWrap* w = GetDmgWrap(s);
    Vec3 v;
    if (w)
    {
        v = w->m_pInfo->m_vecB;
    }
    else
    {
        sub_1408ddb70("first parameter is not a ScriptDamageInfo object");
        v = g_vecZero_167215060;
    }
    return PushVec(s, v);
}

} // namespace ScriptDamageInfoApi

// ===========================================================================
namespace ClientRuiAndFov
{

struct PlayerFov
{
    u8  pad_00[0x2240];
    u8* m_pScriptData;
};

extern "C"
{
    f32 sub_1408610c0(PlayerFov* self, u8* out);
    f32 sub_140683d90(PlayerFov* self);
}

static FORCEINLINE f32 ClampSS(f32 v, f32 lo, f32 hi)
{
    f32 m = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(v), _mm_set_ss(lo)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(m), _mm_set_ss(hi)));
}

// @decomp va=0x1407b4eb0 symbol=Rui_MarkDirty status=cleaned name=Rui::MarkDirty subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Rui_MarkDirty(u8* p)
{
    uintptr_t addr = reinterpret_cast<uintptr_t>(p);
    addr += static_cast<u32>(-static_cast<s32>(addr) & 7);
    p = reinterpret_cast<u8*>(addr);
    u8* obj = *reinterpret_cast<u8**>(p + 8);
    if (obj[0x18] == 0)
        obj[0x18] = 1;
    return p + 0x10;
}

// @decomp va=0x140861560 symbol=C_Player__GetFOV status=cleaned name=C_Player::GetFOV subsys=client_entities
extern "C" DECOMP_NOINLINE f32 C_Player__GetFOV(PlayerFov* self)
{
    u8 tmp;
    f32 base = sub_1408610c0(self, &tmp);
    f32 mult = sub_140683d90(self);
    return ClampSS(mult * base, 1.0f, 179.0f);
}

} // namespace ClientRuiAndFov

// ===========================================================================
namespace GameMovementLeaves
{

struct Vec3
{
    f32 x, y, z;
};

struct PlayerState
{
    u8   pad_00[0x1A6C];
    f32  m_flMaxDist_1A6C;
    u8   pad_1A70[0x628];
    Vec3 m_vecAccum_2098;
    u8   pad_20A4[0x5C8];
    Vec3 m_vecGroundNormal_266C;
};

struct GameMovement
{
    u8           pad_00[0x08];
    PlayerState* m_pPlayer;
};

static FORCEINLINE f32 Dot(Vec3 a, const Vec3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static FORCEINLINE f32 MinF(f32 a, f32 b)
{
    return (a < b) ? a : b;
}

// @decomp va=0x1408161e0 symbol=GameMovement_SubtractGroundNormal status=cleaned name=GameMovement::SubtractGroundNormal subsys=client_entities
extern "C" DECOMP_NOINLINE void GameMovement_SubtractGroundNormal(GameMovement* self, const Vec3* dir)
{
    PlayerState* p = self->m_pPlayer;
    f32 d = Dot(p->m_vecGroundNormal_266C, *dir);
    f32 amt = MinF(p->m_flMaxDist_1A6C, d);
    Vec3 n = p->m_vecGroundNormal_266C;
    p->m_vecAccum_2098.x -= n.x * amt;
    p->m_vecAccum_2098.y -= n.y * amt;
    p->m_vecAccum_2098.z -= n.z * amt;
}

} // namespace GameMovementLeaves

// ===========================================================================
namespace ClientSqPushVecApi
{

struct SQVMShared
{
    u8    pad_00[0x4428];
    void* m_pErrCtx;
    u8    pad_4430[0x08];
    s32   m_nErrFlag;
};

struct SQObject
{
    union
    {
        struct { u32 type; f32 x, y, z; };
        struct
        {
            u32 type2;
            u32 pad;
            union
            {
                u64   raw;
                s32   i;
                f32   f;
                void* p;
            };
        };
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10");

struct SQState
{
    u8          pad_00[0x58];
    SQObject*   m_pArgs;
    SQVMShared* m_pShared;
    u8          pad_68[0x10];
    u32         m_nTop;
    u8          pad_7C[0x0C];
    SQObject*   m_pStack;
};

struct Vec3
{
    f32 x, y, z;
};

struct ViewSetupObj
{
    u8   pad_00[0xD0];
    Vec3 m_vecOrigin;
    Vec3 m_vecAngles;
};

extern "C"
{
    extern Vec3 g_vecZero_167215060;
    extern void* g_pViewRender_14D4138F0;

    void sub_141055b50(void* errCtx, SQState* s);
    void sub_1408ddb70(const char* fmt, ...);
    Vec3* sub_1407715c0(Vec3* out, s32 a, s32 b);
}

static FORCEINLINE s32 RetOne(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag == 0)
        return 1;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

static FORCEINLINE s32 PushVec(SQState* s, Vec3 v)
{
    u32 top = s->m_nTop;
    s->m_nTop = top + 1;
    SQObject* dst = &s->m_pStack[top];
    struct SQVecObj
    {
        u32 type;
        f32 x, y, z;
    };
    SQVecObj tmp;
    tmp.type = 0x40000;
    tmp.x = v.x;
    tmp.y = v.y;
    tmp.z = v.z;
    if (dst->type & 0x08000000u)
    {
        u8* pOld = reinterpret_cast<u8*>(dst->p);
        *reinterpret_cast<SQVecObj*>(dst) = tmp;
        if (--(*reinterpret_cast<u32*>(pOld + 8)) == 0)
        {
            typedef void (*Fn)(void*);
            void** vt = *reinterpret_cast<void***>(pOld);
            reinterpret_cast<Fn>(vt[1])(pOld);
        }
    }
    else
    {
        *reinterpret_cast<SQVecObj*>(dst) = tmp;
    }
    return RetOne(s);
}

static FORCEINLINE s32 PushVec3F(SQState* s, f32 x, f32 y, f32 z)
{
    u32 top = s->m_nTop;
    s->m_nTop = top + 1;
    SQObject* dst = &s->m_pStack[top];
    struct SQVecObj
    {
        u32 type;
        f32 x, y, z;
    };
    SQVecObj tmp;
    tmp.type = 0x40000;
    tmp.x = x;
    tmp.y = y;
    tmp.z = z;
    if (dst->type & 0x08000000u)
    {
        u8* pOld = reinterpret_cast<u8*>(dst->p);
        *reinterpret_cast<SQVecObj*>(dst) = tmp;
        if (--(*reinterpret_cast<u32*>(pOld + 8)) == 0)
        {
            typedef void (*Fn)(void*);
            void** vt = *reinterpret_cast<void***>(pOld);
            reinterpret_cast<Fn>(vt[1])(pOld);
        }
    }
    else
    {
        *reinterpret_cast<SQVecObj*>(dst) = tmp;
    }
    return RetOne(s);
}

static FORCEINLINE s32 GetIntArg(SQObject* arg)
{
    return (arg->type == 0x5000002) ? arg->i : static_cast<s32>(arg->f);
}

// @decomp va=0x1407af700 symbol=SQ_GetVecByPair status=cleaned name=SQ_GetVecByPair subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_GetVecByPair(SQState* s)
{
    SQObject* args = s->m_pArgs;
    s32 b = GetIntArg(&args[2]);
    s32 a = GetIntArg(&args[1]);
    Vec3 tmp;
    Vec3* r = sub_1407715c0(&tmp, a, b);
    Vec3 v = *r;
    return PushVec(s, v);
}

// @decomp va=0x1407b1760 symbol=SQ_ViewSetupGetOrigin status=cleaned name=SQ_ViewSetupGetOrigin subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ViewSetupGetOrigin(SQState* s)
{
    s32 slot = GetIntArg(&s->m_pArgs[1]);
    Vec3 v;
    if (slot >= 1)
    {
        sub_1408ddb70("ViewSetup does not exist for given slot: %d\n", slot);
        v = g_vecZero_167215060;
    }
    else
    {
        typedef ViewSetupObj* (*Fn)(void*, s32);
        void** vt = *reinterpret_cast<void***>(g_pViewRender_14D4138F0);
        ViewSetupObj* vs = reinterpret_cast<Fn>(vt[0x70 / 8])(g_pViewRender_14D4138F0, slot);
        if (!vs)
        {
            sub_1408ddb70("ViewSetup does not exist for given slot: %d\n", slot);
            v = g_vecZero_167215060;
        }
        else
        {
            v = vs->m_vecOrigin;
        }
    }
    return PushVec(s, v);
}

// @decomp va=0x1407b1620 symbol=SQ_ViewSetupGetAngles status=cleaned name=SQ_ViewSetupGetAngles subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ViewSetupGetAngles(SQState* s)
{
    s32 slot = GetIntArg(&s->m_pArgs[1]);
    f32 x, y, z;
    if (slot >= 1)
    {
        sub_1408ddb70("ViewSetup does not exist for given slot: %d\n", slot);
        x = g_vecZero_167215060.x;
        y = g_vecZero_167215060.y;
        z = g_vecZero_167215060.z;
    }
    else
    {
        typedef ViewSetupObj* (*Fn)(void*, s32);
        void** vt = *reinterpret_cast<void***>(g_pViewRender_14D4138F0);
        ViewSetupObj* vs = reinterpret_cast<Fn>(vt[0x70 / 8])(g_pViewRender_14D4138F0, slot);
        if (!vs)
        {
            sub_1408ddb70("ViewSetup does not exist for given slot: %d\n", slot);
            x = g_vecZero_167215060.x;
            y = g_vecZero_167215060.y;
            z = g_vecZero_167215060.z;
        }
        else
        {
            x = vs->m_vecAngles.x;
            y = vs->m_vecAngles.y;
            z = vs->m_vecAngles.z;
        }
    }
    return PushVec3F(s, x, y, z);
}

} // namespace ClientSqPushVecApi
