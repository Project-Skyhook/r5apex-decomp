#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity Squirrel native bindings (batch 9)
// ---------------------------------------------------------------------------

struct SQObjectW9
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

struct SQVecObjW9
{
    u32   _type;
    float x, y, z;
};

struct SQRefCountedW9
{
    void** vftable;
    u32    _uiRef;
};

struct SQSharedStateW9
{
    u8  pad0[0x4428];
    void* _lasterror; // +0x4428
    u8  pad_4430[0x8];
    s32 _hasError;    // +0x4438
};

struct SQVMW9
{
    u8  pad0[0x58];
    SQObjectW9* _stackbase;      // +0x58
    SQSharedStateW9* _sharedstate; // +0x60
    u8  pad_68[0x10];
    u32 _top;                    // +0x78
    u8  pad_7c[0xc];
    SQObjectW9* _stack;          // +0x88
};

struct SQStrW9
{
    u8   pad0[0x40];
    char m_szValue[1];
};

struct Vec3W9
{
    float x, y, z;
};

struct CDefRecW9
{
    u8 pad_000[0x684];
    float m_flVal; // +0x684
};

struct CDefSlotW9
{
    u8 pad_00[0x10];
    CDefRecW9* m_pRec; // +0x10
};

struct CEntSubW9
{
    u8 pad_00[0x34];
    u16 m_nDefIdx; // +0x34
};

struct CEntSubFlagW9
{
    u8 pad_00[0x74];
    u32 m_fFlags; // +0x74
};

struct CEntSubVecW9
{
    float m_flScale; // +0x00
    Vec3W9 m_vA;     // +0x04
    Vec3W9 m_vB;     // +0x10
};

struct CEntWrapW9
{
    void** vftable;
    void*  m_pSub;   // +0x08
};

struct CEntStatW9
{
    u8 pad_000[0x3e0];
    s32 m_nCur; // +0x3e0
    u8 pad_3e4[0x12c];
    s32 m_nMax; // +0x510
};

struct CEntBoolW9
{
    void** vftable;
    u8 pad_0008[0x3a8a];
    u8 m_bFlag2; // +0x3a92
    u8 m_bFlag3; // +0x3a93
};

struct CEntIdW9
{
    void** vftable;
    u32 m_nId; // +0x08
};

struct CEntFlag520W9
{
    u8 pad_000[0x394];
    u32 m_fFlags; // +0x394
    u8 pad_398[0x188];
    u8 m_bReady;  // +0x520
};

struct CEntIdxW9
{
    void** vftable;
    u8 pad_0008[0x1a2c];
    s32 m_nSlot; // +0x1a34
};

struct CStateEntryW9
{
    u8 pad_000[0xf8c];
    s32 m_nState; // +0xf8c
    u8 pad_f90[0xb38];
};

static inline s32 sq_getint9(const SQObjectW9& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static inline float sq_getfloat9(const SQObjectW9& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static inline void sq_pushobj9(SQVMW9* vm, const SQObjectW9& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectW9* pSlot = &vm->_stack[top];
    if (pSlot->_type & 0x08000000u)
    {
        SQRefCountedW9* pOld = static_cast<SQRefCountedW9*>(pSlot->_pPtr);
        *pSlot = obj;
        if (--pOld->_uiRef == 0)
            reinterpret_cast<void (*)(void*)>(pOld->vftable[1])(pOld);
    }
    else
    {
        *pSlot = obj;
    }
}

static inline s32 sq_ret9(SQVMW9* vm, s32 n)
{
    if (vm->_sharedstate->_hasError == 0)
        return n;
    extern void sq9_throw(void* pErr, SQVMW9* vm);
    sq9_throw(vm->_sharedstate->_lasterror, vm);
    return -1;
}

extern "C"
{
    extern u8 g_TagEntW9[];
    extern u8 g_TagObjW9[];
    extern u16 g_InvalidDefIdxW9;
    extern CDefSlotW9* g_pDefTableW9;
    extern CStateEntryW9* g_pStateTableW9;
    extern u32 g_nSavedIdW9;
    extern Vec3W9 g_vDefaultW9;
    extern const char g_szErrW9[];

    void* sq9_cast(SQVMW9* vm, SQObjectW9* pObj, void* pTag);
    void* sq9_cast_raw(void* unused, SQObjectW9* pObj, void* pTag);
    void sq9_throw(void* pErr, SQVMW9* vm);
    void sq9_warn(const char* fmt, ...);
    void sq9_pushbool(SQVMW9* vm, bool bVal);
    void sq9_pushstr(SQVMW9* vm, const char* s, s32 len);
    bool sq9_getctx(SQVMW9* vm, void** ppOut);

    void fn_702cc0(void* pEnt, s32 a);
    void fn_8b3b60(void* pEnt, const char* s, SQObjectW9* pOpt);
    void fn_7fb480(s32 a, s32 b, void* pEnt);
    void fn_702c30(s32 a, const float* pVec, void* pEnt, s32 b);
    void fn_774880(void* pEnt, s32 a, const char* s1, const char* s2, s32 b);
    void fn_8744d0(void* pEnt, float a, float b, float c, float d);
    void fn_7fb800(s32 a, s32 b, void* pEnt, s32 c, s32 d, const float* pVec);
    void fn_8ce600(void* pEnt, s32 a, s32 b, s32 c, float f1, float f2, s32 d);
    const char* fn_7fa250(void* pEnt);
    void* fn_7719c0(void* pEnt, const char* s);
    void sq9_pushobjptr(SQVMW9* vm, void* pObj);
    bool fn_8ba680(void* pEnt, const float* pA, const float* pB);
    bool fn_89d1b0(void* pEnt, s32 a);
    bool fn_89d530(void* pEnt, s32 a, bool b);
    void fn_87a9b0(void* pCtx, void* pEnt, s32 a, s32 b);
    void fn_7cdfa0(void* pCtx, void* pEnt, float a, float b, const char* s);
    bool fn_871f30(void* pEnt, float a, float b, float c);
    void fn_690000(void* pCtx, void* pEnt, float a, bool b, s32 c, float d);
    float fn_874250(void* pEnt, const float* pVec, float f1, float f2);
}

extern "C" {

// @decomp va=0x14082b110 symbol=Client_GetDefFloatW9 status=cleaned name=Client_GetDefFloatW9 subsys=client_entities
float Client_GetDefFloatW9(SQObjectW9* pObj)
{
    if (pObj)
    {
        CEntWrapW9* pEnt = static_cast<CEntWrapW9*>(sq9_cast_raw(pObj, pObj, g_TagEntW9));
        if (pEnt)
        {
            CEntSubW9* pSub = static_cast<CEntSubW9*>(pEnt->m_pSub);
            if (pSub && pSub->m_nDefIdx != g_InvalidDefIdxW9)
            {
                CDefRecW9* pRec = g_pDefTableW9[pSub->m_nDefIdx].m_pRec;
                if (pRec)
                    return pRec->m_flVal;
            }
            return 1.0f;
        }
    }
    sq9_warn(g_szErrW9);
    return 0.0f;
}

// @decomp va=0x140848d50 symbol=SqClient_848D50 status=cleaned name=SqClient_848D50 subsys=client_entities
s32 SqClient_848D50(SQVMW9* vm)
{
    SQObjectW9* sb = vm->_stackbase;
    SQObjectW9 obj = sb[3];
    void* pEnt = sq9_cast(vm, &obj, g_TagEntW9);
    sb = vm->_stackbase;
    s32 a2 = sq_getint9(sb[2]);
    s32 a1 = sq_getint9(sb[1]);
    fn_7fb480(a1, a2, pEnt);
    return sq_ret9(vm, 0);
}

// @decomp va=0x140849150 symbol=SqClient_849150 status=cleaned name=SqClient_849150 subsys=client_entities
s32 SqClient_849150(SQVMW9* vm)
{
    SQObjectW9 obj = vm->_stackbase[1];
    const char* s = fn_7fa250(sq9_cast(vm, &obj, g_TagEntW9));
    sq9_pushstr(vm, s, -1);
    return sq_ret9(vm, 1);
}

// @decomp va=0x1408fc470 symbol=SqClient_8FC470 status=cleaned name=SqClient_8FC470 subsys=client_entities
s32 SqClient_8FC470(SQVMW9* vm)
{
    SQObjectW9 obj = vm->_stackbase[1];
    CEntIdW9* pEnt = static_cast<CEntIdW9*>(sq9_cast(vm, &obj, g_TagEntW9));
    if (pEnt && reinterpret_cast<bool (*)(void*)>(pEnt->vftable[0x518 / 8])(pEnt))
        g_nSavedIdW9 = pEnt->m_nId;
    else
        sq9_warn(g_szErrW9);
    return sq_ret9(vm, 0);
}

// @decomp va=0x140843c30 symbol=SqClient_843C30 status=cleaned name=SqClient_843C30 subsys=client_entities
s32 SqClient_843C30(SQVMW9* vm)
{
    SQObjectW9 obj = vm->_stackbase[1];
    Vec3W9 v;
    if (obj._type != 0x1000001u)
    {
        CEntWrapW9* pEnt = static_cast<CEntWrapW9*>(sq9_cast(vm, &obj, g_TagEntW9));
        if (pEnt)
        {
            CEntSubVecW9* pSub = static_cast<CEntSubVecW9*>(pEnt->m_pSub);
            v.x = pSub->m_flScale * pSub->m_vA.x;
            v.y = pSub->m_flScale * pSub->m_vA.y;
            v.z = pSub->m_flScale * pSub->m_vA.z;
            goto push;
        }
    }
    sq9_warn(g_szErrW9);
    v = g_vDefaultW9;
push:
    SQVecObjW9* pRet = reinterpret_cast<SQVecObjW9*>(&obj);
    pRet->_type = 0x40000u;
    pRet->x = v.x;
    pRet->y = v.y;
    pRet->z = v.z;
    sq_pushobj9(vm, obj);
    return sq_ret9(vm, 1);
}

} // extern "C"
