// Client Squirrel native bindings and team statistic queries.
#include "tier0/platform.h"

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

struct SQRefCountedW7
{
    void** vftable;
    u32    _uiRef;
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
    u8  pad_68[0x10];
    u32 _top;
    u8  pad_7c[0xc];
    SQObjectW7* _stack;
};

struct CTeamW7
{
    u8  pad0[0xa14];
    s32 m_nTeamId;
    u8  pad_a18[0x120];
    s32 m_nStatB38;
    s32 m_nStatB3C;
    s32 m_nStatB40;
};

struct CStringObjW7
{
    u8  pad0[0x40];
    char m_szValue[1];
};

struct CStateFlagObjW7
{
    u8  pad0[0x3];
    u8  m_bActive;
};

struct CFloatPairObjW7
{
    u8  pad0[0xa24];
    float m_flA;
    float m_flB;
};

struct CByteFlagObjW7
{
    u8  pad0[0x3dc];
    u8  m_bFlag;
};

struct CTimeStateW7
{
    u8  pad0[0xec];
    s32 m_nLastFrame;
    s32 m_nMode;
};

struct CGlobalVarsW7
{
    u8  pad0[0x10];
    s32 m_nFrameCount;
};

struct CSlotEntryW7
{
    s32 m_nUsed;
    u8  pad_4[0x18];
};

struct IVFuncObjW7
{
    void** vftable;
};

struct CTeamVecW7
{
    CTeamW7** m_pMemory;
    s32       m_nAllocCount;
    s32       m_nGrowSize;
    u8        pad_10[0x8];
    s32       m_nSize;
};

extern CTeamVecW7 g_TeamsW7;

extern CStateFlagObjW7* g_pStateFlagW7;
extern s32 g_nRefCountW7;
extern s32 g_nDepthW7;
extern IVFuncObjW7 g_VObjW7;
extern CFloatPairObjW7* g_pFloatPairW7;
extern void* g_pCheckPtrW7;
extern u8 g_bCachedBoolW7;
extern u8 g_bReadyFlagW7;
extern u8 g_bSubFlagW7;
extern u8 g_bInitFlagW7;
extern IVFuncObjW7* g_pSysObjW7;
extern CByteFlagObjW7* g_pByteFlagW7;
extern float g_flActiveValueW7;
extern float g_flModeScaleW7;
extern CTimeStateW7* g_pTimeStateW7;
extern CGlobalVarsW7* g_pGlobalVarsW7;
extern IVFuncObjW7 g_AudioObjW7;
extern s32 g_nQualityModeW7;
extern CSlotEntryW7 g_SlotEntriesW7[4];
extern char g_szLookupTblW7[];
extern IVFuncObjW7* g_pPoolMgrW7;
extern IVFuncObjW7 g_EventMgrW7;
extern u8 g_bEventMgrReadyW7;

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void LogNotReady_w7(const char* fmt, ...);
extern void* LookupVecEnt_w7(const char* pName, const void* pA, const void* pB);
extern s32 PushEnt_w7(SQVMW7* vm, void* pEnt);
extern void sq_pushbool_w7(SQVMW7* vm, bool bVal);
extern s32 SqHelperIntBool_w7(SQVMW7* vm, s32 val, bool bFlag);
extern void SqHelperIntBool2_w7(SQVMW7* vm, s32 val, bool bFlag);
extern void SetModeFlags_w7(s32 mode, bool bA, bool bB);
extern u16 FindSymbolId_w7(void* pTbl, const char* pszName);

inline s32 SqEpilogue(SQVMW7* vm, s32 ret)
{
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

inline void sq_pushint_inline(SQVMW7* vm, s32 val)
{
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0u;
    obj._pPtr = nullptr;
    obj._nInteger = val;
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectW7* dst = &vm->_stack[top];
    if (dst->_type & 0x8000000u)
    {
        SQRefCountedW7* ref = static_cast<SQRefCountedW7*>(dst->_pPtr);
        *dst = obj;
        if ((ref->_uiRef += -1) == 0)
            reinterpret_cast<void(*)(SQRefCountedW7*)>(ref->vftable[1])(ref);
    }
    else
    {
        *dst = obj;
    }
}

inline float sq_getfloat_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000004u)
        return o->_flFloat;
    return static_cast<float>(o->_nInteger);
}

inline s32 sq_getint_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000002u)
        return o->_nInteger;
    return static_cast<s32>(o->_flFloat);
}

inline s32 sq_getint_opt(SQVMW7* vm, s32 idx, s32 defVal)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if ((o->_type & 0x04000000u) == 0)
        return defVal;
    if (o->_type == 0x5000004u)
        return static_cast<s32>(o->_flFloat);
    return o->_nInteger;
}

inline CTeamW7* FindTeamById(s32 id)
{
    for (s32 i = 0; i < g_TeamsW7.m_nSize; ++i)
    {
        if (g_TeamsW7.m_pMemory[i]->m_nTeamId == id)
            return g_TeamsW7.m_pMemory[i];
    }
    return nullptr;
}

} // namespace

// @decomp va=0x140845dd0 symbol=SqTeam_GetStatB40 status=cleaned name=SqTeam_GetStatB40 subsys=client_entities
extern "C" s32 SqTeam_GetStatB40(SQVMW7* vm)
{
    s32 id = sq_getint_arg(vm, 1);
    CTeamW7* t = FindTeamById(id);
    s32 val = t ? t->m_nStatB40 : 0;
    sq_pushint_inline(vm, val);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x140845ec0 symbol=SqTeam_GetStatB3C status=cleaned name=SqTeam_GetStatB3C subsys=client_entities
extern "C" s32 SqTeam_GetStatB3C(SQVMW7* vm)
{
    s32 id = sq_getint_arg(vm, 1);
    CTeamW7* t = FindTeamById(id);
    s32 val = t ? t->m_nStatB3C : 0;
    sq_pushint_inline(vm, val);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x140845fb0 symbol=SqTeam_GetStatB38 status=cleaned name=SqTeam_GetStatB38 subsys=client_entities
extern "C" s32 SqTeam_GetStatB38(SQVMW7* vm)
{
    s32 id = sq_getint_arg(vm, 1);
    CTeamW7* t = FindTeamById(id);
    s32 val = t ? t->m_nStatB38 : 0;
    sq_pushint_inline(vm, val);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407b0590 symbol=SqSetStateFlagActive status=cleaned name=SqSetStateFlagActive subsys=client_entities
extern "C" s32 SqSetStateFlagActive(SQVMW7* vm)
{
    CStateFlagObjW7* p = g_pStateFlagW7;
    if (!p)
        Warning_w7("ModelFX_HideFromLocalPlayer: group is not set");
    else
        p->m_bActive = 1;
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407af830 symbol=SqDecrementRefCount status=cleaned name=SqDecrementRefCount subsys=client_entities
extern "C" s32 SqDecrementRefCount(SQVMW7* vm)
{
    if (g_nRefCountW7 == 0)
        Warning_w7("PopLockFOV called more often than PushLockFOV. This could also be caused by calling PushLockFOV before level init.\n");
    else
        --g_nRefCountW7;
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407af020 symbol=SqVObjCall58 status=cleaned name=SqVObjCall58 subsys=client_entities
extern "C" s32 SqVObjCall58(SQVMW7* vm)
{
    ++g_nDepthW7;
    reinterpret_cast<void(*)(IVFuncObjW7*, s32, s32)>(g_VObjW7.vftable[0x58 / 8])(&g_VObjW7, -1, 0);
    SQSharedStateW7* ss = vm->_sharedstate;
    --g_nDepthW7;
    if (ss->_hasError == 0)
        return 0;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x1407b0c10 symbol=SqSetFloatPairA status=cleaned name=SqSetFloatPairA subsys=client_entities
extern "C" s32 SqSetFloatPairA(SQVMW7* vm)
{
    float val = sq_getfloat_arg(vm, 1);
    g_pFloatPairW7->m_flA = val;
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407b0d40 symbol=SqSetFloatPairB status=cleaned name=SqSetFloatPairB subsys=client_entities
extern "C" s32 SqSetFloatPairB(SQVMW7* vm)
{
    float val = sq_getfloat_arg(vm, 1);
    g_pFloatPairW7->m_flB = val;
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1408fb7f0 symbol=SqFindEntityByVec status=cleaned name=SqFindEntityByVec subsys=client_entities
extern "C" s32 SqFindEntityByVec(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    CStringObjW7* sObj = static_cast<CStringObjW7*>(sb[1]._pPtr);
    void* ent = LookupVecEnt_w7(sObj->m_szValue, reinterpret_cast<u8*>(sb) + 0x24, reinterpret_cast<u8*>(sb) + 0x34);
    PushEnt_w7(vm, ent);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408f0220 symbol=SqHelperIntFalse status=cleaned name=SqHelperIntFalse subsys=client_entities
extern "C" s32 SqHelperIntFalse(SQVMW7* vm)
{
    s32 val;
    SQObjectW7* o = &vm->_stackbase[1];
    if (o->_type & 0x04000000u)
        val = (o->_type == 0x5000004u) ? static_cast<s32>(o->_flFloat) : o->_nInteger;
    return SqEpilogue(vm, SqHelperIntBool_w7(vm, val, false));
}

// @decomp va=0x1408f0280 symbol=SqHelperIntTrue status=cleaned name=SqHelperIntTrue subsys=client_entities
extern "C" s32 SqHelperIntTrue(SQVMW7* vm)
{
    s32 val;
    SQObjectW7* o = &vm->_stackbase[1];
    if (o->_type & 0x04000000u)
        val = (o->_type == 0x5000004u) ? static_cast<s32>(o->_flFloat) : o->_nInteger;
    return SqEpilogue(vm, SqHelperIntBool_w7(vm, val, true));
}

// @decomp va=0x1407b1ba0 symbol=SqEnableTimeMode status=cleaned name=SqEnableTimeMode subsys=client_entities
extern "C" s32 SqEnableTimeMode(SQVMW7* vm)
{
    if (g_pTimeStateW7->m_nMode != 1)
    {
        g_pTimeStateW7->m_nMode = 1;
        g_pTimeStateW7->m_nLastFrame = g_pGlobalVarsW7->m_nFrameCount;
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407ad480 symbol=SqShutdownSysObj status=cleaned name=SqShutdownSysObj subsys=client_entities
extern "C" s32 SqShutdownSysObj(SQVMW7* vm)
{
    if (!g_bReadyFlagW7)
        Warning_w7("LiveStream_Suspend called when live stream was disabled.\n");
    else
    {
        reinterpret_cast<void(*)(IVFuncObjW7*)>(g_pSysObjW7->vftable[0x8a8 / 8])(g_pSysObjW7);
        g_bReadyFlagW7 = 0;
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407af290 symbol=SqSetAudioFloat status=cleaned name=SqSetAudioFloat subsys=client_entities
extern "C" s32 SqSetAudioFloat(SQVMW7* vm)
{
    float val = sq_getfloat_arg(vm, 1);
    reinterpret_cast<void(*)(IVFuncObjW7*, float)>(g_AudioObjW7.vftable[0x248 / 8])(&g_AudioObjW7, val);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407b0e90 symbol=SqSetQualityMode status=cleaned name=SqSetQualityMode subsys=client_entities
extern "C" s32 SqSetQualityMode(SQVMW7* vm)
{
    s32 mode = sq_getint_arg(vm, 1);
    if (static_cast<u32>(mode) <= 2u)
        g_nQualityModeW7 = mode;
    else
        Warning_w7("Enum state value %d does not index CROSSHAIR_STATE_COUNT");
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407b2420 symbol=SqDispatchSymbol78 status=cleaned name=SqDispatchSymbol78 subsys=client_entities
extern "C" s32 SqDispatchSymbol78(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    u16 id = FindSymbolId_w7(g_szLookupTblW7, sObj->m_szValue);
    if (id != 0xffffu)
    {
        reinterpret_cast<void(*)(IVFuncObjW7*, u32)>(g_pPoolMgrW7->vftable[0x78 / 8])(g_pPoolMgrW7, id);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1408efe70 symbol=SqHelper2IntFalse status=cleaned name=SqHelper2IntFalse subsys=client_entities
extern "C" s32 SqHelper2IntFalse(SQVMW7* vm)
{
    s32 val;
    SQObjectW7* o = &vm->_stackbase[1];
    if (o->_type & 0x04000000u)
        val = (o->_type == 0x5000004u) ? static_cast<s32>(o->_flFloat) : o->_nInteger;
    SqHelperIntBool2_w7(vm, val, false);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408efee0 symbol=SqHelper2IntTrue status=cleaned name=SqHelper2IntTrue subsys=client_entities
extern "C" s32 SqHelper2IntTrue(SQVMW7* vm)
{
    s32 val;
    SQObjectW7* o = &vm->_stackbase[1];
    if (o->_type & 0x04000000u)
        val = (o->_type == 0x5000004u) ? static_cast<s32>(o->_flFloat) : o->_nInteger;
    SqHelperIntBool2_w7(vm, val, true);
    return SqEpilogue(vm, 1);
}

