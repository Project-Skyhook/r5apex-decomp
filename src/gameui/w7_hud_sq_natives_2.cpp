#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine HUD and RUI Squirrel native bindings (batch 2)
// ---------------------------------------------------------------------------

struct SQObjectH2
{
    u32 _type;
    u32 _flags;
    union
    {
        s32         _nInteger;
        float       _flFloat;
        void*       _pPtr;
        const char* _pszString;
    };
};

struct SQSharedStateH2
{
    u8    pad0[0x4428];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x8];
    s32   _hasError;  // +0x4438
};

struct SQVMH2
{
    u8               pad0[0x58];
    SQObjectH2*      _stackbase;   // +0x58
    SQSharedStateH2* _sharedstate; // +0x60
};

struct SQStrH2
{
    u8   pad0[0x40];
    char m_szValue[1];
};

struct HudRectMgrH2
{
    u8  pad0[0x38];
    s32 m_nMode; // +0x38
};

struct HudCtxH2
{
    u8            pad0[0xfa20];
    HudRectMgrH2* m_pRectMgr; // +0xfa20
};

struct HudWrapH2
{
    u8        pad0[0x28];
    u8*       m_pPanel; // +0x28
    u8        pad_30[0x08];
    HudCtxH2* m_pCtx;   // +0x38
};

struct HudColorObjH2
{
    u8 pad0[0x134];
    u8 r, g, b, a;
};

struct HudSubFlagH2
{
    u8 pad0[0x08];
    u8 m_bActive; // +0x08
};

struct HudObjFlagH2
{
    u8            pad0[0x158];
    HudSubFlagH2* m_pSub; // +0x158
};

static inline s32 sq_getintH2(const SQObjectH2& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static inline float sq_getfloatH2(const SQObjectH2& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static inline s32 sq_retH2(SQVMH2* vm, s32 n)
{
    if (vm->_sharedstate->_hasError == 0)
        return n;
    extern void h2_throw(void* pErr, SQVMH2* vm);
    h2_throw(vm->_sharedstate->_lasterror, vm);
    return -1;
}

extern "C"
{
    extern u8 g_TagHudH2[];
    extern void* g_pHudVGuiH2;
    extern void* g_pHudFallbackH2;
    extern const char g_szHudErrH2[];
    extern const char g_szHudWarnFmtH2[];
    extern const char g_szEmptyH2[];

    void* h2_cast(SQVMH2* vm, SQObjectH2* pObj, void* pTag);
    void* h2_cast_raw(void* unused, SQObjectH2* pObj, void* pTag);
    void h2_throw(void* pErr, SQVMH2* vm);
    void h2_warn(const char* fmt, ...);
    void h2_pushbool(SQVMH2* vm, bool bVal);
    void* h2_gettarget();
    void h2_dispatch(void* pTarget, void* pPanel, const char* msg);
    void h2_setpanel_a(void* pPanel, const char* s1, const char* s2);
    void h2_setval_float(void* pPanel, float val, bool bFlag);
    void h2_fn_94dff0(void* pPanel, const char* s);
    void h2_fn_948cb0(void* pPanel, const char* s);
    void h2_fn_97e4f0(SQObjectH2* pOpt, const char* s, s32 idx, void* pObj);
    void h2_fn_987790(void* pObj, const char* s);
    void h2_fn_981270(void* pObj, const char* s);
    void h2_fn_986990(void* pObj, const char* s, bool bFlag);
    void h2_fn_986f40(void* pObj, SQObjectH2* pOpt);
    void h2_fn_4c95f0(void* pPanel, const char* s, s32 a, s32 b);
    void h2_fn_986e20(void* pObj, s32 idx, SQObjectH2* pOpt);
    void h2_fn_986d10(void* pObj, s32 idx, SQObjectH2* pOpt);
    void h2_fn_9736d0(void* pObj, const char* s1, const char* s2, const char* s3, s32 idx, float f);
}

extern "C" {

// @decomp va=0x140983700 symbol=Hud_SetMinValW2 status=cleaned name=Hud_SetMinValW2 subsys=hud_and_rui
void Hud_SetMinValW2(SQObjectH2* pObj, float val)
{
    if (pObj)
    {
        HudWrapH2* p = static_cast<HudWrapH2*>(h2_cast_raw(pObj, pObj, g_TagHudH2));
        if (p)
        {
            void** vtbl = *reinterpret_cast<void***>(p->m_pPanel);
            if (!reinterpret_cast<bool (*)(void*)>(vtbl[0x620 / 8])(p->m_pPanel))
            {
                vtbl = *reinterpret_cast<void***>(p->m_pPanel);
                const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0xc0 / 8])(p->m_pPanel);
                h2_warn(g_szHudWarnFmtH2, name);
            }
            float cur = *reinterpret_cast<float*>(p->m_pPanel + 0x320);
            *reinterpret_cast<float*>(p->m_pPanel + 0x318) = val;
            h2_setval_float(p->m_pPanel, cur, true);
            return;
        }
    }
    h2_warn(g_szHudErrH2);
}

// @decomp va=0x1409837a0 symbol=Hud_SetMaxValW2 status=cleaned name=Hud_SetMaxValW2 subsys=hud_and_rui
void Hud_SetMaxValW2(SQObjectH2* pObj, float val)
{
    if (pObj)
    {
        HudWrapH2* p = static_cast<HudWrapH2*>(h2_cast_raw(pObj, pObj, g_TagHudH2));
        if (p)
        {
            void** vtbl = *reinterpret_cast<void***>(p->m_pPanel);
            if (!reinterpret_cast<bool (*)(void*)>(vtbl[0x620 / 8])(p->m_pPanel))
            {
                vtbl = *reinterpret_cast<void***>(p->m_pPanel);
                const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0xc0 / 8])(p->m_pPanel);
                h2_warn(g_szHudWarnFmtH2, name);
            }
            float cur = *reinterpret_cast<float*>(p->m_pPanel + 0x320);
            *reinterpret_cast<float*>(p->m_pPanel + 0x31c) = val;
            h2_setval_float(p->m_pPanel, cur, true);
            return;
        }
    }
    h2_warn(g_szHudErrH2);
}

// @decomp va=0x140983950 symbol=Hud_SetPanelTextW2 status=cleaned name=Hud_SetPanelTextW2 subsys=hud_and_rui
void Hud_SetPanelTextW2(SQObjectH2* pObj, const char* s)
{
    if (pObj)
    {
        HudWrapH2* p = static_cast<HudWrapH2*>(h2_cast_raw(pObj, pObj, g_TagHudH2));
        if (p)
        {
            void** vtbl = *reinterpret_cast<void***>(p->m_pPanel);
            if (reinterpret_cast<bool (*)(void*)>(vtbl[0x620 / 8])(p->m_pPanel))
            {
                h2_fn_94dff0(p->m_pPanel, s);
                return;
            }
            vtbl = *reinterpret_cast<void***>(p->m_pPanel);
            if (reinterpret_cast<bool (*)(void*)>(vtbl[0x618 / 8])(p->m_pPanel))
            {
                h2_fn_948cb0(p->m_pPanel, s);
                return;
            }
            vtbl = *reinterpret_cast<void***>(p->m_pPanel);
            const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0xc0 / 8])(p->m_pPanel);
            h2_warn(g_szHudWarnFmtH2, name);
            return;
        }
    }
    h2_warn(g_szHudErrH2);
}

} // extern "C"
