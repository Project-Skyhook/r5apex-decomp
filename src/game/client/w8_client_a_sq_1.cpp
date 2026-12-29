#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client Squirrel native bindings (lower-half batch 1)
// ---------------------------------------------------------------------------

struct SQObj_A1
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

struct SQStr_A1
{
    u8   pad_00[0x40];
    char m_szValue[1];
};

struct SQShared_A1
{
    u8    pad_00[0x4428];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x08];
    s32   _hasError;  // +0x4438
};

struct SQVM_A1
{
    u8           pad_00[0x58];
    SQObj_A1*    _stackbase;   // +0x58
    SQShared_A1* _sharedstate; // +0x60
};

struct CCEntry_A1
{
    u8 pad_00[0x08];
    u8 pad_08[0x04];
    u8 m_bFlag;   // +0x0c
    u8 m_bLoaded; // +0x0d
    u8 pad_0e[0x02];
};

struct CCMgr_A1
{
    CCEntry_A1 m_Entries[32]; // +0x000..+0x1ff
    u8         pad_200[0x10];
    s32        m_nSlots[3];   // +0x210..+0x21b
};

extern "C"
{
    extern CCMgr_A1  g_CCMgr_A1;
    extern void*     g_pPhaseShift_A1;
    extern s32       g_CCLayerSlots_A1[3];
    extern u8        g_Tag_69CFC0[];

    void  sq_a1_throw(void* pErr, SQVM_A1* vm);
    void  sq_a1_pushbool(SQVM_A1* vm, s32 bVal);
    bool  sq_a1_getent(SQVM_A1* vm, void** ppEnt);
    void  sq_a1_warn(const char* fmt, ...);

    void* CC_FindSlot_A1(CCMgr_A1* pMgr, const char* pszFmt, const char* pszName, s32 zero);
    s32   CC_Activate_A1(CCMgr_A1* pMgr, void* pSlot, bool bFlag);
    void  CC_ClearSlot_A1(CCMgr_A1* pMgr, s32 idx, bool bFlag);

    bool  Ent_6A3B40(void* pEnt, const char* s1, const char* s2);
}

static __forceinline s32 sq_getint_a1(const SQObj_A1& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static __forceinline float sq_getfloat_a1(const SQObj_A1& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static __forceinline s32 sq_ret_a1(SQVM_A1* vm, s32 n)
{
    SQShared_A1* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return n;
    sq_a1_throw(ss->_lasterror, vm);
    return -1;
}

extern "C" {

// @decomp va=0x1406b2850 symbol=CC_ScriptRegisterPhaseShift_W8 status=cleaned name=CColorCorrectionMgr::ScriptRegisterPhaseShift subsys=client_entities
s32 CC_ScriptRegisterPhaseShift_W8(SQVM_A1* vm)
{
    const char* pszName = static_cast<SQStr_A1*>(vm->_stackbase[1]._pPtr)->m_szValue;
    if (g_pPhaseShift_A1)
    {
        sq_a1_warn("PhaseShift colorcorrection has already been registered.\n");
        sq_a1_pushbool(vm, 0);
    }
    else
    {
        void* pSlot = CC_FindSlot_A1(&g_CCMgr_A1, "PHASE_SHIFT_COLORCORRECTION", pszName, 0);
        s32 status = CC_Activate_A1(&g_CCMgr_A1, pSlot, true);
        s32 bOk = 0;
        void* pRes = (status == 1) ? pSlot : nullptr;
        g_pPhaseShift_A1 = pRes;
        if (pRes)
            bOk = 1;
        sq_a1_pushbool(vm, bOk);
    }
    return sq_ret_a1(vm, 1);
}

// @decomp va=0x1406a3b40 symbol=SqEnt_6A3B40 status=cleaned name=sub_1406a3b40 subsys=client_entities
s32 SqEnt_6A3B40(SQVM_A1* vm)
{
    void* pEnt;
    if (!sq_a1_getent(vm, &pEnt))
        return -1;
    SQObj_A1* sb = vm->_stackbase;
    const char* s2 = static_cast<SQStr_A1*>(sb[2]._pPtr)->m_szValue;
    const char* s1 = static_cast<SQStr_A1*>(sb[1]._pPtr)->m_szValue;
    bool bRes = Ent_6A3B40(pEnt, s1, s2);
    sq_a1_pushbool(vm, bRes);
    return sq_ret_a1(vm, 1);
}

} // extern "C"
