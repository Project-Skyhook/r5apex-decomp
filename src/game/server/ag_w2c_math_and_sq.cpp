// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Server math conversion helpers, curve/state queries, and Squirrel entity natives.

#include "tier0/platform.h"
#include <emmintrin.h>

namespace AgW2CMathAndSq
{

struct Vector
{
    float x, y, z;
};

struct CBaseEnt
{
    u8 pad00[0x230];
    u32 m_iEFlags;       // +0x230
    u8 pad234[0xf4];
    u8 m_transformObj[0x28]; // +0x328
    u8 pad350[0x04];
    u8 m_bBodyActive;    // +0x354
    u8 pad355[0x5b];
    s32 m_nBodyVal;      // +0x3b0
    u8 pad3B4[0x9c];
    Vector m_absOrigin;  // +0x450
};

struct CEntState
{
    u8 pad00[0x14dc];
    s32 m_nMode;       // +0x14dc
    u8 pad14E0[0x68];
    float m_flDefault; // +0x1548
};

struct SQVMInner
{
    u8 pad00[0x4428];
    void* m_pErrorState; // +0x4428
    u8 pad4430[0x08];
    s32 m_nErrorCount;   // +0x4438
};

struct HSquirrelVM
{
    u8 pad00[0x58];
    void* m_stackBase;   // +0x58
    SQVMInner* m_pInner; // +0x60
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime; // +0x10
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern u8 g_bUseOverride_169582EEC;
    extern float g_flOverrideTime_169582EE8;
    extern float g_flGlobalTime_14D4ED1E8;
    extern u8* g_pWorldCurve_14D4ECEF8;

    float AngleFromDir_1402FE780(const __m128* dir);
    const char* GetEntClassName_140B61E30(CEntState* self);
    void Warning_1408DDB70(const char* fmt, ...);
    float Mode4Func_140C26D60(CEntState* self, float time);

    bool sq_getentity_1410586E0(HSquirrelVM* sqvm, CBaseEnt** outEnt);
    void sq_pushbool_141061CD0(HSquirrelVM* sqvm, bool val);
    void SQ_ReportError_141055B50(void* errorState, HSquirrelVM* sqvm);

    void CalcAbsOrigin_140D00790(CBaseEnt* self);
    bool CheckOrigin_140BFD500(CBaseEnt* self, const Vector* origin, s32 unk);
    void SetBodyVal_140B72690(void* transformObj, s32 unk);
}

// @decomp va=0x140c40e80 symbol=VecToYawDeg_140C40E80 status=cleaned name=sub_140c40e80 subsys=server_and_world
// Converts a 2D direction vector into a yaw angle normalized to [0, 360) degrees.
extern "C" DECOMP_NOINLINE float VecToYawDeg_140C40E80(const Vector* v)
{
    if (v->y == 0.0f && v->x == 0.0f)
        return 0.0f;
    __m128 dir = _mm_shuffle_ps(_mm_set_ss(v->y), _mm_set_ss(v->x), 0);
    float yaw = AngleFromDir_1402FE780(&dir) * 6.2831854820251465f * 57.2957763671875f;
    if (yaw < 0.0f)
        yaw += 360.0f;
    return yaw;
}

// @decomp va=0x140c24ff0 symbol=GetStateFloat_140C24FF0 status=cleaned name=sub_140c24ff0 subsys=server_and_world
// Evaluates a state float using the active override, global, or current world time.
extern "C" DECOMP_NOINLINE float GetStateFloat_140C24FF0(CEntState* self)
{
    float t;
    if (g_bUseOverride_169582EEC)
        t = g_flOverrideTime_169582EE8;
    else if (g_flGlobalTime_14D4ED1E8 != 0.0f)
        t = g_flGlobalTime_14D4ED1E8;
    else
        t = gpGlobals_14D4EC368->curtime;

    if (self->m_nMode == 4)
        return Mode4Func_140C26D60(self, t);
    if (self->m_nMode != 0)
    {
        Warning_1408DDB70("Mover %s is not stopped or moving to a train node\n", GetEntClassName_140B61E30(self));
        return 0.0f;
    }
    return self->m_flDefault;
}

// @decomp va=0x140c42e60 symbol=GetCurveFloat_140C42E60 status=cleaned name=sub_140c42e60 subsys=server_and_world
// Remaps an input value through the global world curve parameters when enabled.
extern "C" DECOMP_NOINLINE float GetCurveFloat_140C42E60(float val)
{
    u8* obj = g_pWorldCurve_14D4ECEF8;
    if (!obj[0xb3c])
        return 3.4028234663852886e+38f;
    float b = *reinterpret_cast<float*>(obj + 0xb58);
    float a = *reinterpret_cast<float*>(obj + 0xb54);
    float d = *reinterpret_cast<float*>(obj + 0xb50);
    float c = *reinterpret_cast<float*>(obj + 0xb4c);
    if (a == b)
        return (val - b >= 0.0f) ? d : c;
    float t = (val - a) / (b - a);
    t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(t), _mm_set_ss(0.0f)));
    t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t), _mm_set_ss(1.0f)));
    return c + (d - c) * t;
}

// @decomp va=0x140e6d9e0 symbol=SQ_CheckEntOrigin_140E6D9E0 status=cleaned name=sub_140e6d9e0 subsys=server_and_world
// Squirrel native that updates the entity's absolute origin if dirty and pushes the origin check result.
extern "C" DECOMP_NOINLINE s32 SQ_CheckEntOrigin_140E6D9E0(HSquirrelVM* sqvm)
{
    CBaseEnt* ent;
    if (sq_getentity_1410586E0(sqvm, &ent))
    {
        CBaseEnt* e = ent;
        if (u8(e->m_iEFlags >> 11) & 1)
            CalcAbsOrigin_140D00790(e);
        bool res = CheckOrigin_140BFD500(e, &e->m_absOrigin, 0);
        sq_pushbool_141061CD0(sqvm, res);

        SQVMInner* inner = sqvm->m_pInner;
        if (inner->m_nErrorCount == 0)
            return 1;
        SQ_ReportError_141055B50(inner->m_pErrorState, sqvm);
    }
    return -1;
}

// @decomp va=0x140d18b60 symbol=SQ_UpdateBodyVal_140D18B60 status=cleaned name=sub_140d18b60 subsys=server_and_world
// Squirrel native that synchronizes an entity's body value when active.
extern "C" DECOMP_NOINLINE s32 SQ_UpdateBodyVal_140D18B60(HSquirrelVM* sqvm)
{
    CBaseEnt* ent;
    if (sq_getentity_1410586E0(sqvm, &ent))
    {
        CBaseEnt* e = ent;
        if (e->m_bBodyActive != 0)
        {
            e->m_nBodyVal = e->m_bBodyActive;
            SetBodyVal_140B72690(e->m_transformObj, 0);
        }

        SQVMInner* inner = sqvm->m_pInner;
        if (inner->m_nErrorCount == 0)
            return 0;
        SQ_ReportError_141055B50(inner->m_pErrorState, sqvm);
    }
    return -1;
}

} // namespace AgW2CMathAndSq
