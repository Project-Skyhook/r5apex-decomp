// Squirrel HUD element method, handle, and native commit adapters.

#include "vscript/client_script_class.h"
#include "tier0/sized_delete.h"
#include "vscript/script_cast.h"
#include "vscript/script_diagnostics.h"
#include "vscript/native_calls.h"

using ClientScript::g_HudElemScriptClassDesc_142337A70;

// ---------------------------------------------------------------------------
// HUD element Squirrel native adapters (return array handle of ints/pairs)
// ---------------------------------------------------------------------------

namespace HudElemHandleAdapters
{

struct SQSharedState
{
    u8    pad_00[0x4050];
    u8    m_FreeList[0x3d8];
    void* m_pErrorHandler; // +0x4428
    u8    pad_4430[0x08];
    s32   m_nErrorFlag;    // +0x4438
};

struct SQVM
{
    u8             pad_00[0x60];
    SQSharedState* m_pSharedState;   // +0x60
};

struct SQTempHandle
{
    u64 m_pData;   // +0x00
    u32 m_nPad;    // +0x08
    u16 m_nFlags;  // +0x0c
    u16 m_nTag;    // +0x0e
};

} // namespace HudElemHandleAdapters

namespace HudElemHandleAdapters {

extern "C"
{
    void  SQ_PushHandle_hea_141059A60(SQVM* vm, SQTempHandle* h);
    void  SQ_ReleaseRef_hea_140B34440(void* pool, void* obj);

    SQTempHandle* HudElement_GetSize_hea_14097F120(void* ent, SQTempHandle* out);
    SQTempHandle* HudElement_GetPos_hea_14097F380(void* ent, SQTempHandle* out);
    SQTempHandle* HudElement_Query_140982910(void* ent, SQTempHandle* out);
}

static __forceinline void PushHandleAndRelease(SQVM* vm, SQTempHandle val)
{
    SQ_PushHandle_hea_141059A60(vm, &val);
    if (val.m_nTag == 0x23)
    {
        u32* pRef = reinterpret_cast<u32*>(val.m_pData);
        if (pRef && (val.m_nFlags & 2))
        {
            if (*pRef & 0x08000000u)
                SQ_ReleaseRef_hea_140B34440(vm->m_pSharedState->m_FreeList, pRef);
            if (val.m_nFlags & 1)
                operator_delete_sized(pRef, 8);
        }
    }
}

template <SQTempHandle* (*Fn)(void*, SQTempHandle*)>
static __forceinline s32 HudElemHandleAdapter(SQVM* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQTempHandle buf;
    PushHandleAndRelease(vm, *Fn(ent, &buf));
    SQSharedState* ss = vm->m_pSharedState;
    if (!ss->m_nErrorFlag)
        return 1;
    ScriptNative::PopPendingError(ss->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x1409bf430 symbol=SQ_HudElement_GetSize status=cleaned name=SQ_HudElement_GetSize subsys=hud_and_rui
extern "C" s32 SQ_HudElement_GetSize(SQVM* vm) { return HudElemHandleAdapter<HudElement_GetSize_hea_14097F120>(vm); }
// @decomp va=0x1409bf5f0 symbol=SQ_HudElement_GetPos status=cleaned name=SQ_HudElement_GetPos subsys=hud_and_rui
extern "C" s32 SQ_HudElement_GetPos(SQVM* vm) { return HudElemHandleAdapter<HudElement_GetPos_hea_14097F380>(vm); }
// @decomp va=0x1409bf6c0 symbol=SQ_HudElement_Query_1409BF6C0 status=cleaned name=SQ_HudElement_Query_1409BF6C0 subsys=hud_and_rui
extern "C" s32 SQ_HudElement_Query_1409BF6C0(SQVM* vm) { return HudElemHandleAdapter<HudElement_Query_140982910>(vm); }
} // namespace HudElemHandleAdapters

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Squirrel native adapters for HUD element methods (remove slot 1 + dispatch)
// ---------------------------------------------------------------------------

namespace HudElemMethodAdapters
{

struct SQRefCounted
{
    virtual void _r0() = 0;
    virtual void Release() = 0; // +0x08
    u32          m_uiRef;       // +0x08 (including vtbl ptr)
};

struct SQObject
{
    u32 m_nType;     // +0x00
    u32 m_nPad;      // +0x04
    union
    {
        SQRefCounted* m_pRefCounted;
        u64           m_nRaw;
    };               // +0x08
};

struct SQSharedState
{
    u8    pad_00[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8    pad_4430[0x08];
    s32   m_nErrorFlag;    // +0x4438
};

struct SQVM
{
    u8             pad_00[0x54];
    s32            m_nStackBase;   // +0x54
    SQObject*      m_pStackBase;   // +0x58
    SQSharedState* m_pSharedState; // +0x60
    u8             pad_68[0x10];
    s32            m_nTop;         // +0x78
    u8             pad_7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

static FORCEINLINE void SQ_Release(SQRefCounted* p)
{
    if (--p->m_uiRef == 0)
        p->Release();
}

static FORCEINLINE void SQ_Assign(SQObject& dst, const SQObject& src)
{
    if (src.m_nType & 0x08000000u)
        ++src.m_pRefCounted->m_uiRef;
    u32 oldType = dst.m_nType;
    if (oldType & 0x08000000u)
    {
        SQRefCounted* oldObj = dst.m_pRefCounted;
        dst = src;
        SQ_Release(oldObj);
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE void SQ_SetNull(SQObject& dst)
{
    if (dst.m_nType & 0x08000000u)
    {
        SQRefCounted* oldObj = dst.m_pRefCounted;
        dst.m_nType = 0x01000001u;
        dst.m_nPad = 0;
        dst.m_pRefCounted = nullptr;
        SQ_Release(oldObj);
    }
    else
    {
        dst.m_nType = 0x01000001u;
        dst.m_nPad = 0;
        dst.m_pRefCounted = nullptr;
    }
}

static FORCEINLINE void SQ_RemoveArg1(SQVM* vm)
{
    s32 idx = vm->m_nStackBase + 1;
    s32 top = vm->m_nTop;
    for (s32 i = idx; i < top; i = idx)
    {
        idx = i + 1;
        SQObject* stack = vm->m_pStack;
        SQ_Assign(stack[static_cast<u32>(i)], stack[static_cast<u32>(idx)]);
        top = vm->m_nTop;
    }
    SQ_SetNull(vm->m_pStack[static_cast<u32>(top)]);
    --vm->m_nTop;
}

} // namespace HudElemMethodAdapters

namespace HudElemMethodAdapters {

extern "C"
{

    s32 HudElemMethod_0_140985250(void* elem, SQVM* vm);
    s32 HudElemMethod_1_140985E20(void* elem, SQVM* vm);
    s32 HudElemMethod_2_140985B60(void* elem, SQVM* vm);
    s32 HudElemMethod_3_140985500(void* elem, SQVM* vm);
    s32 HudElemMethod_4_140985FC0(void* elem, SQVM* vm);
    s32 HudElemMethod_5_140985660(void* elem, SQVM* vm);
    s32 HudElemMethod_6_140985780(void* elem, SQVM* vm);
    s32 HudElemMethod_7_1409858A0(void* elem, SQVM* vm);
    s32 HudElemMethod_8_1409859C0(void* elem, SQVM* vm);
    s32 HudElemMethod_9_140986070(void* elem, SQVM* vm);
    s32 HudElemMethod_10_140986150(void* elem, SQVM* vm);
    s32 HudElemMethod_11_140986400(void* elem, SQVM* vm);
    s32 HudElemMethod_12_140980EA0(void* elem, SQVM* vm);
    s32 HudElemFlagMethod_140982420(void* elem, SQVM* vm, bool flag);
}

template <s32 (*Fn)(void*, SQVM*, bool), bool Flag>
static __forceinline s32 HudElemFlagAdapter(SQVM* vm)
{
    SQObject obj = vm->m_pStackBase[1];
    void* elem = ScriptNative::Cast<void>(vm, &obj, &g_HudElemScriptClassDesc_142337A70);
    s32 ret;
    if (!elem)
    {
        DevWarning_8ddb70("First parameter is not a hud element");
        ret = -1;
    }
    else
    {
        SQ_RemoveArg1(vm);
        ret = Fn(elem, vm, Flag);
    }
    SQSharedState* ss = vm->m_pSharedState;
    if (ss->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(ss->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

template <s32 (*Fn)(void*, SQVM*)>
static __forceinline s32 HudElemAdapter(SQVM* vm)
{
    SQObject obj = vm->m_pStackBase[1];
    void* elem = ScriptNative::Cast<void>(vm, &obj, &g_HudElemScriptClassDesc_142337A70);
    s32 ret;
    if (!elem)
    {
        DevWarning_8ddb70("First parameter is not a hud element");
        ret = -1;
    }
    else
    {
        SQ_RemoveArg1(vm);
        ret = Fn(elem, vm);
    }
    SQSharedState* ss = vm->m_pSharedState;
    if (ss->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(ss->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x1409b3240 symbol=SQ_HudElemMethodAdapter_0 status=cleaned name=SQ_HudElemMethodAdapter_0 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_0(SQVM* vm) { return HudElemAdapter<HudElemMethod_0_140985250>(vm); }
// @decomp va=0x1409b3380 symbol=SQ_HudElemMethodAdapter_1 status=cleaned name=SQ_HudElemMethodAdapter_1 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_1(SQVM* vm) { return HudElemAdapter<HudElemMethod_1_140985E20>(vm); }
// @decomp va=0x1409b34c0 symbol=SQ_HudElemMethodAdapter_2 status=cleaned name=SQ_HudElemMethodAdapter_2 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_2(SQVM* vm) { return HudElemAdapter<HudElemMethod_2_140985B60>(vm); }
// @decomp va=0x1409b3600 symbol=SQ_HudElemMethodAdapter_3 status=cleaned name=SQ_HudElemMethodAdapter_3 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_3(SQVM* vm) { return HudElemAdapter<HudElemMethod_3_140985500>(vm); }
// @decomp va=0x1409b3740 symbol=SQ_HudElemMethodAdapter_4 status=cleaned name=SQ_HudElemMethodAdapter_4 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_4(SQVM* vm) { return HudElemAdapter<HudElemMethod_4_140985FC0>(vm); }
// @decomp va=0x1409b3950 symbol=SQ_HudElemMethodAdapter_5 status=cleaned name=SQ_HudElemMethodAdapter_5 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_5(SQVM* vm) { return HudElemAdapter<HudElemMethod_5_140985660>(vm); }
// @decomp va=0x1409b3a90 symbol=SQ_HudElemMethodAdapter_6 status=cleaned name=SQ_HudElemMethodAdapter_6 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_6(SQVM* vm) { return HudElemAdapter<HudElemMethod_6_140985780>(vm); }
// @decomp va=0x1409b3bd0 symbol=SQ_HudElemMethodAdapter_7 status=cleaned name=SQ_HudElemMethodAdapter_7 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_7(SQVM* vm) { return HudElemAdapter<HudElemMethod_7_1409858A0>(vm); }
// @decomp va=0x1409b3d10 symbol=SQ_HudElemMethodAdapter_8 status=cleaned name=SQ_HudElemMethodAdapter_8 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_8(SQVM* vm) { return HudElemAdapter<HudElemMethod_8_1409859C0>(vm); }
// @decomp va=0x1409b3e50 symbol=SQ_HudElemMethodAdapter_9 status=cleaned name=SQ_HudElemMethodAdapter_9 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_9(SQVM* vm) { return HudElemAdapter<HudElemMethod_9_140986070>(vm); }
// @decomp va=0x1409b3f90 symbol=SQ_HudElemMethodAdapter_10 status=cleaned name=SQ_HudElemMethodAdapter_10 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_10(SQVM* vm) { return HudElemAdapter<HudElemMethod_10_140986150>(vm); }
// @decomp va=0x1409b40d0 symbol=SQ_HudElemMethodAdapter_11 status=cleaned name=SQ_HudElemMethodAdapter_11 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_11(SQVM* vm) { return HudElemAdapter<HudElemMethod_11_140986400>(vm); }
// @decomp va=0x1409b4210 symbol=SQ_HudElemMethodAdapter_12 status=cleaned name=SQ_HudElemMethodAdapter_12 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_12(SQVM* vm) { return HudElemAdapter<HudElemMethod_12_140980EA0>(vm); }
// @decomp va=0x1409b2d20 symbol=SQ_HudElemFlagAdapter_False status=cleaned name=SQ_HudElemFlagAdapter_False subsys=hud_and_rui
extern "C" s32 SQ_HudElemFlagAdapter_False(SQVM* vm) { return HudElemFlagAdapter<HudElemFlagMethod_140982420, false>(vm); }
// @decomp va=0x1409b2e60 symbol=SQ_HudElemFlagAdapter_True status=cleaned name=SQ_HudElemFlagAdapter_True subsys=hud_and_rui
extern "C" s32 SQ_HudElemFlagAdapter_True(SQVM* vm) { return HudElemFlagAdapter<HudElemFlagMethod_140982420, true>(vm); }
} // namespace HudElemMethodAdapters

// ---------------------------------------------------------------------------

// HUD Squirrel native bindings.

namespace
{

struct SQObjectW7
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

struct SQSharedStateW7
{
    u8  pad0[0x4428];
    SQObjectW7* _lasterror;
    u8  pad_4430[0x8];
    s32 _hasError;
};

struct SQVMW7
{
    u8  pad0[0x58];
    SQObjectW7* _stackbase;
    SQSharedStateW7* _sharedstate;
};

struct CStringObjW7
{
    u8   pad0[0x40];
    char m_szValue[1];
};

extern void HudSetObjMode_w7(const SQObjectW7* pObj, bool bFlag);
extern void HudDispatchStrInt_w7(const SQObjectW7* pObj, const char* pszStr, s32 val, const void* pVec);

extern s32 g_nHudStageW7_1656057D8;
extern s32 g_HudBaseSequence_1656057DC;
extern s32 g_HudSequence_1656057E0;
extern u64 g_uHudPendingW7_1656DD268;
extern u32 g_uHudSeedW7_1656057E0;
extern u32 g_uHudSaltAW7_16859D660;
extern u32 g_uHudSaltBW7_1685ACB68;

inline s32 SqEpilogue(SQVMW7* vm, s32 ret)
{
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    ScriptNative::PopPendingError(ss->_lasterror, vm);
    return -1;
}

} // namespace

// @decomp va=0x1409be610 symbol=SqHudCommitStage3 status=cleaned name=SqHudCommitStage3 subsys=hud_and_rui
extern "C" s32 SqHudCommitStage3(SQVMW7* vm)
{
    if (g_nHudStageW7_1656057D8 < 2)
        DevWarning_8ddb70("Haven't finished registering common functions.");
    else if (g_nHudStageW7_1656057D8 > 2)
        DevWarning_8ddb70("Already called this function.");
    else
    {
        g_HudSequence_1656057E0 = g_HudBaseSequence_1656057DC;
        g_uHudPendingW7_1656DD268 = 0;
        g_nHudStageW7_1656057D8 = 3;
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1409be4a0 symbol=SqHudCommitStage4 status=cleaned name=SqHudCommitStage4 subsys=hud_and_rui
extern "C" s32 SqHudCommitStage4(SQVMW7* vm)
{
    if (g_nHudStageW7_1656057D8 < 3)
        DevWarning_8ddb70("Can't end - Never called BeginRegisteringLevelFunctions().");
    else if (g_nHudStageW7_1656057D8 > 3)
        DevWarning_8ddb70("Already called EndRegisteringLevelFunctions().");
    else
    {
        u32 v = ~g_uHudSeedW7_1656057E0;
        g_nHudStageW7_1656057D8 = 4;
        g_uHudSeedW7_1656057E0 = (v ^ g_uHudSaltAW7_16859D660) ^ g_uHudSaltBW7_1685ACB68;
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1409be530 symbol=SqHudCommitStage2 status=cleaned name=SqHudCommitStage2 subsys=hud_and_rui
extern "C" s32 SqHudCommitStage2(SQVMW7* vm)
{
    if (g_nHudStageW7_1656057D8 < 1)
        DevWarning_8ddb70("Can't end - Never called BeginRegisteringFunctions().");
    else if (g_nHudStageW7_1656057D8 > 1)
        DevWarning_8ddb70("Already called EndRegisteringFunctions().");
    else
    {
        s32 seq = g_HudSequence_1656057E0;
        g_HudBaseSequence_1656057DC = seq;
        g_uHudSeedW7_1656057E0 = ((~static_cast<u32>(seq)) ^ g_uHudSaltAW7_16859D660) ^ g_uHudSaltBW7_1685ACB68;
        g_nHudStageW7_1656057D8 = 2;
    }
    return SqEpilogue(vm, 0);
}

// ---------------------------------------------------------------------------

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
    extern void* g_pHudVGuiH2;
    extern void* g_pHudFallbackH2;
    extern const char g_szHudErrH2_141499160[];
    extern const char g_szEmptyH2[];

    void* h2_cast(SQVMH2* vm, SQObjectH2* pObj, void* pTag);
    void h2_throw(void* pErr, SQVMH2* vm);
    void h2_pushbool(SQVMH2* vm, bool bVal);
    void* h2_gettarget();
    void h2_dispatch(void* pTarget, void* pPanel, const char* msg);
    void h2_setpanel_a(void* pPanel, const char* s1, const char* s2);
    void h2_setval_float_14094DD90(void* pPanel, float val, bool bFlag);
    void h2_fn_94dff0_14094DFF0(void* pPanel, const char* s);
    void h2_fn_948cb0_140948CB0(void* pPanel, const char* s);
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
        HudWrapH2* p = static_cast<HudWrapH2*>(ScriptNative::Cast<void>(pObj, pObj, &g_HudElemScriptClassDesc_142337A70));
        if (p)
        {
            void** vtbl = *reinterpret_cast<void***>(p->m_pPanel);
            if (!reinterpret_cast<bool (*)(void*)>(vtbl[0x620 / 8])(p->m_pPanel))
            {
                vtbl = *reinterpret_cast<void***>(p->m_pPanel);
                const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0xc0 / 8])(p->m_pPanel);
                DevWarning_8ddb70("Element %s is not a SliderControl.", name);
            }
            float cur = *reinterpret_cast<float*>(p->m_pPanel + 0x320);
            *reinterpret_cast<float*>(p->m_pPanel + 0x318) = val;
            h2_setval_float_14094DD90(p->m_pPanel, cur, true);
            return;
        }
    }
    DevWarning_8ddb70(g_szHudErrH2_141499160);
}

// @decomp va=0x1409837a0 symbol=Hud_SetMaxValW2 status=cleaned name=Hud_SetMaxValW2 subsys=hud_and_rui
void Hud_SetMaxValW2(SQObjectH2* pObj, float val)
{
    if (pObj)
    {
        HudWrapH2* p = static_cast<HudWrapH2*>(ScriptNative::Cast<void>(pObj, pObj, &g_HudElemScriptClassDesc_142337A70));
        if (p)
        {
            void** vtbl = *reinterpret_cast<void***>(p->m_pPanel);
            if (!reinterpret_cast<bool (*)(void*)>(vtbl[0x620 / 8])(p->m_pPanel))
            {
                vtbl = *reinterpret_cast<void***>(p->m_pPanel);
                const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0xc0 / 8])(p->m_pPanel);
                DevWarning_8ddb70("Element %s is not a SliderControl.", name);
            }
            float cur = *reinterpret_cast<float*>(p->m_pPanel + 0x320);
            *reinterpret_cast<float*>(p->m_pPanel + 0x31c) = val;
            h2_setval_float_14094DD90(p->m_pPanel, cur, true);
            return;
        }
    }
    DevWarning_8ddb70(g_szHudErrH2_141499160);
}

// @decomp va=0x140983950 symbol=Hud_SetPanelTextW2 status=cleaned name=Hud_SetPanelTextW2 subsys=hud_and_rui
void Hud_SetPanelTextW2(SQObjectH2* pObj, const char* s)
{
    if (pObj)
    {
        HudWrapH2* p = static_cast<HudWrapH2*>(ScriptNative::Cast<void>(pObj, pObj, &g_HudElemScriptClassDesc_142337A70));
        if (p)
        {
            void** vtbl = *reinterpret_cast<void***>(p->m_pPanel);
            if (reinterpret_cast<bool (*)(void*)>(vtbl[0x620 / 8])(p->m_pPanel))
            {
                h2_fn_94dff0_14094DFF0(p->m_pPanel, s);
                return;
            }
            vtbl = *reinterpret_cast<void***>(p->m_pPanel);
            if (reinterpret_cast<bool (*)(void*)>(vtbl[0x618 / 8])(p->m_pPanel))
            {
                h2_fn_948cb0_140948CB0(p->m_pPanel, s);
                return;
            }
            vtbl = *reinterpret_cast<void***>(p->m_pPanel);
            const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0xc0 / 8])(p->m_pPanel);
            DevWarning_8ddb70("Element %s is not a SliderControl or DialogListButton.", name);
            return;
        }
    }
    DevWarning_8ddb70(g_szHudErrH2_141499160);
}

} // extern "C"

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Source Engine HUD and RUI Squirrel native bindings (batch 3)
// ---------------------------------------------------------------------------

struct SQObjectH3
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

struct SQRefCountedH3
{
    void** vftable;
    u32    _uiRef;
};

struct SQSharedStateH3
{
    u8    pad0[0x4428];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x8];
    s32   _hasError;  // +0x4438
};

struct SQVMH3
{
    u8               pad0[0x58];
    SQObjectH3*      _stackbase;   // +0x58
    SQSharedStateH3* _sharedstate; // +0x60
    u8               pad_68[0x10];
    u32              _top;         // +0x78
    u8               pad_7c[0xc];
    SQObjectH3*      _stack;       // +0x88
};

struct SQStrH3
{
    u8   pad0[0x40];
    char m_szValue[1];
};

static inline s32 sq_getintH3(const SQObjectH3& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static inline float sq_getfloatH3(const SQObjectH3& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static inline void sq_pushobjH3(SQVMH3* vm, const SQObjectH3& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectH3* pSlot = &vm->_stack[top];
    if (pSlot->_type & 0x08000000u)
    {
        SQRefCountedH3* pOld = static_cast<SQRefCountedH3*>(pSlot->_pPtr);
        *pSlot = obj;
        if (--pOld->_uiRef == 0)
            reinterpret_cast<void (*)(void*)>(pOld->vftable[1])(pOld);
    }
    else
    {
        *pSlot = obj;
    }
}

static inline s32 sq_retH3(SQVMH3* vm, s32 n)
{
    if (vm->_sharedstate->_hasError == 0)
        return n;
    ScriptNative::PopPendingError(vm->_sharedstate->_lasterror, vm);
    return -1;
}

extern "C"
{
    extern s32 g_nHudCounterH3_14D4DCFF8;
    extern const char g_szHudLimitErrH3_141498AE0[];
    void h3_fn_97e7e0(SQObjectH3* pOpt, const char* s, float f1, float f2, float f3);
    float h3_fn_9a81d0_1409A81D0(s32 idx);
}

extern "C" {

// @decomp va=0x1409be790 symbol=SqHud_9BE790 status=cleaned name=SqHud_9BE790 subsys=hud_and_rui
s32 SqHud_9BE790(SQVMH3* vm)
{
    s32 cur = g_nHudCounterH3_14D4DCFF8;
    s32 next = cur + 1;
    g_nHudCounterH3_14D4DCFF8 = next;
    if (next > 0x40)
        DevWarning_8ddb70(g_szHudLimitErrH3_141498AE0);
    SQObjectH3 ret;
    ret._pPtr = nullptr;
    ret._type = 0x5000002u;
    ret._flags = 0;
    ret._nInteger = (next <= 0x40) ? cur : 0;
    sq_pushobjH3(vm, ret);
    return sq_retH3(vm, 1);
}

// @decomp va=0x1409b6b60 symbol=SqHud_9B6B60 status=cleaned name=SqHud_9B6B60 subsys=hud_and_rui
s32 SqHud_9B6B60(SQVMH3* vm)
{
    s32 idx = sq_getintH3(vm->_stackbase[1]);
    SQObjectH3 ret;
    ret._type = 0x5000004u;
    ret._flags = 0;
    ret._pPtr = nullptr;
    ret._flFloat = h3_fn_9a81d0_1409A81D0(idx);
    sq_pushobjH3(vm, ret);
    return sq_retH3(vm, 1);
}

} // extern "C"