// HUD Squirrel native bindings.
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

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void HudSetObjMode_w7(const SQObjectW7* pObj, bool bFlag);
extern void HudDispatchStrInt_w7(const SQObjectW7* pObj, const char* pszStr, s32 val, const void* pVec);

extern s32 g_nHudStageW7;
extern s32 g_nHudNextSeqW7;
extern s32 g_nHudCurSeqW7;
extern u64 g_uHudPendingW7;
extern u32 g_uHudSeedW7;
extern u32 g_uHudSaltAW7;
extern u32 g_uHudSaltBW7;

inline s32 SqEpilogue(SQVMW7* vm, s32 ret)
{
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

} // namespace

// @decomp va=0x1409be610 symbol=SqHudCommitStage3 status=cleaned name=SqHudCommitStage3 subsys=hud_and_rui
extern "C" s32 SqHudCommitStage3(SQVMW7* vm)
{
    if (g_nHudStageW7 < 2)
        Warning_w7("Haven't finished registering common functions.");
    else if (g_nHudStageW7 > 2)
        Warning_w7("Already called this function.");
    else
    {
        g_nHudCurSeqW7 = g_nHudNextSeqW7;
        g_uHudPendingW7 = 0;
        g_nHudStageW7 = 3;
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1409be4a0 symbol=SqHudCommitStage4 status=cleaned name=SqHudCommitStage4 subsys=hud_and_rui
extern "C" s32 SqHudCommitStage4(SQVMW7* vm)
{
    if (g_nHudStageW7 < 3)
        Warning_w7("Can't end - Never called BeginRegisteringLevelFunctions().");
    else if (g_nHudStageW7 > 3)
        Warning_w7("Already called EndRegisteringLevelFunctions().");
    else
    {
        u32 v = ~g_uHudSeedW7;
        g_nHudStageW7 = 4;
        g_uHudSeedW7 = (v ^ g_uHudSaltAW7) ^ g_uHudSaltBW7;
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1409be530 symbol=SqHudCommitStage2 status=cleaned name=SqHudCommitStage2 subsys=hud_and_rui
extern "C" s32 SqHudCommitStage2(SQVMW7* vm)
{
    if (g_nHudStageW7 < 1)
        Warning_w7("Can't end - Never called BeginRegisteringFunctions().");
    else if (g_nHudStageW7 > 1)
        Warning_w7("Already called EndRegisteringFunctions().");
    else
    {
        s32 seq = g_nHudNextSeqW7;
        g_nHudCurSeqW7 = seq;
        g_uHudSeedW7 = ((~static_cast<u32>(seq)) ^ g_uHudSaltAW7) ^ g_uHudSaltBW7;
        g_nHudStageW7 = 2;
    }
    return SqEpilogue(vm, 0);
}

