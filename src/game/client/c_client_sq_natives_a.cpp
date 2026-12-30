// Client Squirrel native bindings and team statistic queries (part A).
#include "tier0/platform.h"
#include "vscript/native_calls.h"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client Squirrel native bindings (queries, settings, flags)
// ---------------------------------------------------------------------------

struct SQStringClient
{
    u8 pad_00[0x40];
    char m_szVal[1]; // +0x40
};

struct SQObjectClient
{
    u32 _type;
    u32 _pad;
    union
    {
        int _integer;
        float _float;
        SQStringClient* _string;
        void* _ptr;
    } _unVal;
};

struct SQSharedStateClient
{
    u8 pad_0000[0x4428];
    void* _lasterror; // +0x4428
    u8 pad_4430[8];
    int _hasError;    // +0x4438
};

struct SQVMClient
{
    u8 pad_00[0x58];
    SQObjectClient* _stack;       // +0x58
    SQSharedStateClient* _shared; // +0x60
};

struct CLevelInfoClient
{
    u8 pad_000[0x178];
    int m_nState;       // +0x178
    u8 pad_17c[0x82];
    bool m_bFlag1FE;    // +0x1fe
    bool m_bFlag1FF;    // +0x1ff
};

class ICommandLineClient
{
public:
    virtual void vf00(); virtual void vf08(); virtual void vf10();
    virtual void vf18(); virtual void vf20(); virtual void vf28();
    virtual void vf30(); virtual void vf38(); virtual void vf40();
    virtual void vf48(); virtual void vf50();
    virtual int CheckParm(const char* psz); // +0x58
};

class IClientEngineExt
{
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070();
    virtual int GetMode78(); // +0x78
    virtual void vf080(); virtual void vf088(); virtual void vf090();
    virtual bool QueryFlag98(); // +0x98
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0();
    virtual void CallStrB8(const char* s); // +0xb8
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0();
    virtual bool QueryFlag2B8(); // +0x2b8
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3a0(); virtual void vf3a8(); virtual void vf3b0(); virtual void vf3b8();
    virtual void vf3c0(); virtual void vf3c8(); virtual void vf3d0(); virtual void vf3d8();
    virtual void vf3e0(); virtual void vf3e8(); virtual void vf3f0(); virtual void vf3f8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480();
    virtual bool QueryFlag488(); // +0x488
    virtual bool QueryFlag490(); // +0x490
    virtual void vf498(); virtual void vf4a0(); virtual void vf4a8(); virtual void vf4b0();
    virtual void vf4b8(); virtual void vf4c0(); virtual void vf4c8(); virtual void vf4d0();
    virtual void vf4d8(); virtual void vf4e0(); virtual void vf4e8(); virtual void vf4f0();
    virtual void vf4f8(); virtual void vf500(); virtual void vf508(); virtual void vf510();
    virtual void vf518(); virtual void vf520(); virtual void vf528();
    virtual bool QueryFlag530(); // +0x530
    virtual void vf538(); virtual void vf540(); virtual void vf548(); virtual void vf550();
    virtual void vf558(); virtual void vf560(); virtual void vf568(); virtual void vf570();
    virtual void vf578(); virtual void vf580(); virtual void vf588(); virtual void vf590();
    virtual void vf598(); virtual void vf5a0(); virtual void vf5a8(); virtual void vf5b0();
    virtual void vf5b8(); virtual void vf5c0(); virtual void vf5c8(); virtual void vf5d0();
    virtual void vf5d8(); virtual void vf5e0(); virtual void vf5e8(); virtual void vf5f0();
    virtual void vf5f8(); virtual void vf600(); virtual void vf608(); virtual void vf610();
    virtual void vf618(); virtual void vf620(); virtual void vf628(); virtual void vf630();
    virtual void vf638(); virtual void vf640(); virtual void vf648(); virtual void vf650();
    virtual void vf658(); virtual void vf660(); virtual void vf668(); virtual void vf670();
    virtual void vf678(); virtual void vf680(); virtual void vf688(); virtual void vf690();
    virtual void vf698(); virtual void vf6a0(); virtual void vf6a8(); virtual void vf6b0();
    virtual void vf6b8(); virtual void vf6c0(); virtual void vf6c8(); virtual void vf6d0();
    virtual void vf6d8(); virtual void vf6e0(); virtual void vf6e8(); virtual void vf6f0();
    virtual void vf6f8(); virtual void vf700(); virtual void vf708(); virtual void vf710();
    virtual void vf718(); virtual void vf720(); virtual void vf728(); virtual void vf730();
    virtual void vf738(); virtual void vf740(); virtual void vf748(); virtual void vf750();
    virtual void vf758(); virtual void vf760(); virtual void vf768(); virtual void vf770();
    virtual void vf778(); virtual void vf780(); virtual void vf788(); virtual void vf790();
    virtual void vf798(); virtual void vf7a0(); virtual void vf7a8(); virtual void vf7b0();
    virtual void vf7b8(); virtual void vf7c0(); virtual void vf7c8(); virtual void vf7d0();
    virtual void vf7d8(); virtual void vf7e0();
    virtual bool QueryFlag7E8(); // +0x7e8
    virtual void vf7f0();
    virtual bool QueryFlag7F8(); // +0x7f8
    virtual void vf800(); virtual void vf808(); virtual void vf810(); virtual void vf818();
    virtual void vf820(); virtual void vf828(); virtual void vf830(); virtual void vf838();
    virtual void vf840(); virtual void vf848(); virtual void vf850(); virtual void vf858();
    virtual void vf860(); virtual void vf868(); virtual void vf870(); virtual void vf878();
    virtual void vf880(); virtual void vf888(); virtual void vf890(); virtual void vf898();
    virtual void vf8a0(); virtual void vf8a8(); virtual void vf8b0(); virtual void vf8b8();
    virtual void vf8c0(); virtual void vf8c8(); virtual void vf8d0(); virtual void vf8d8();
    virtual void vf8e0(); virtual void vf8e8(); virtual void vf8f0(); virtual void vf8f8();
    virtual void vf900(); virtual void vf908(); virtual void vf910(); virtual void vf918();
    virtual void vf920(); virtual void vf928(); virtual void vf930(); virtual void vf938();
    virtual void vf940(); virtual void vf948(); virtual void vf950(); virtual void vf958();
    virtual void vf960(); virtual void vf968(); virtual void vf970(); virtual void vf978();
    virtual void vf980(); virtual void vf988(); virtual void vf990(); virtual void vf998();
    virtual void vf9a0(); virtual void vf9a8(); virtual void vf9b0(); virtual void vf9b8();
    virtual void vf9c0(); virtual void vf9c8(); virtual void vf9d0(); virtual void vf9d8();
    virtual void vf9e0(); virtual void vf9e8(); virtual void vf9f0(); virtual void vf9f8();
    virtual void vfa00(); virtual void vfa08(); virtual void vfa10(); virtual void vfa18();
    virtual void vfa20(); virtual void vfa28(); virtual void vfa30(); virtual void vfa38();
    virtual void vfa40(); virtual void vfa48(); virtual void vfa50(); virtual void vfa58();
    virtual void vfa60(); virtual void vfa68(); virtual void vfa70(); virtual void vfa78();
    virtual void vfa80(); virtual void vfa88(); virtual void vfa90(); virtual void vfa98();
    virtual void vfaa0(); virtual void vfaa8(); virtual void vfab0(); virtual void vfab8();
    virtual void vfac0(); virtual void vfac8(); virtual void vfad0(); virtual void vfad8();
    virtual void vfae0(); virtual void vfae8(); virtual void vfaf0(); virtual void vfaf8();
    virtual void vfb00(); virtual void vfb08(); virtual void vfb10(); virtual void vfb18();
    virtual void vfb20(); virtual void vfb28(); virtual void vfb30(); virtual void vfb38();
    virtual void vfb40(); virtual void vfb48(); virtual void vfb50(); virtual void vfb58();
    virtual void vfb60(); virtual void vfb68(); virtual void vfb70(); virtual void vfb78();
    virtual void vfb80(); virtual void vfb88(); virtual void vfb90(); virtual void vfb98();
    virtual void vfba0(); virtual void vfba8(); virtual void vfbb0(); virtual void vfbb8();
    virtual void vfbc0(); virtual void vfbc8(); virtual void vfbd0(); virtual void vfbd8();
    virtual void vfbe0(); virtual void vfbe8(); virtual void vfbf0(); virtual void vfbf8();
    virtual void vfc00(); virtual void vfc08(); virtual void vfc10(); virtual void vfc18();
    virtual void vfc20(); virtual void vfc28(); virtual void vfc30(); virtual void vfc38();
    virtual void vfc40(); virtual void vfc48(); virtual void vfc50(); virtual void vfc58();
    virtual void vfc60(); virtual void vfc68(); virtual void vfc70(); virtual void vfc78();
    virtual void vfc80(); virtual void vfc88();
    virtual void CallStrC90(const char* s); // +0xc90
    virtual void vfC98(); virtual void vfCA0(); virtual void vfCA8(); virtual void vfCB0();
    virtual void vfCB8(); virtual void vfCC0(); virtual void vfCC8(); virtual void vfCD0();
    virtual void vfCD8(); virtual void vfCE0(); virtual void vfCE8();
    virtual void CallTwoStrCF0(const char* a, const char* b); // +0xcf0
    virtual void vfCF8(); virtual void vfD00(); virtual void vfD08(); virtual void vfD10();
    virtual void vfD18(); virtual void vfD20(); virtual void vfD28(); virtual void vfD30();
    virtual void vfD38(); virtual void vfD40(); virtual void vfD48(); virtual void vfD50();
    virtual CLevelInfoClient* GetLevelInfo(); // +0xd58
};

struct ConVarRefStub
{
    void* m_pSelf;
    struct ConVarData
    {
        u8 pad_00[0x6c];
        int m_nValue; // +0x6c
    }* m_pParent[2];
};

struct NamedSlotEntry
{
    char m_szName[0xb4];
};

extern "C" {
extern IClientEngineExt* g_pClientEngineA;
extern IClientEngineExt* g_pClientEngineB;
extern IClientEngineExt* g_pClientEngineC;
extern IClientEngineExt* g_pClientEngineD;
extern IClientEngineExt g_GlobalClientSys;
extern ICommandLineClient g_CommandLine;
extern bool g_bCommandLineInit;
extern u8 g_byStateIdx;
extern const char* g_pszStateNames[];
extern int g_nCurSlotIdx;
extern NamedSlotEntry g_SlotEntries[];
extern bool g_bSomeFlag;
extern int g_nSomeInt;
extern int g_nConVarSlot;
extern bool (*g_pfnCheckStr)(const char* s);
extern void sq_pushinteger_W7(SQVMClient* vm, int v);
extern void sq_pushfloat_W7(SQVMClient* vm, float v);
extern void sq_pushstring_W7(SQVMClient* vm, const char* s, int len);
extern void sq_pushstring_w_W7(SQVMClient* vm, const void* s, int len);
extern void sq_pushvec_W7(SQVMClient* vm, const void* v);
extern void* GetScriptSetting_W7(SQVMClient* vm, int type, int extra);
extern void CallSlotAction_W7(int slot, int val, SQVMClient* vm);
extern bool QueryStrFlag_W7(const char* s, bool bFlag);
extern bool QueryTwoStrFlag_W7(const char* a, const char* b);
extern bool QueryOptObj_W7(const SQObjectClient* pObj);
extern void ConVarRef_Init_W7(ConVarRefStub* pRef, const char* name);
extern void DevWarning_W7(const char* msg);
}

static inline int FinishSqVoid(SQVMClient* vm)
{
    SQSharedStateClient* ss = vm->_shared;
    if (ss->_hasError == 0)
    {
        return 0;
    }
    ScriptNative::PopPendingError(ss->_lasterror, vm);
    return -1;
}

static inline int FinishSqOne(SQVMClient* vm)
{
    SQSharedStateClient* ss = vm->_shared;
    if (ss->_hasError == 0)
    {
        return 1;
    }
    ScriptNative::PopPendingError(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x1407aa010 symbol=SqEngineCallStrC90 status=cleaned name=SqEngineCallStrC90 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqEngineCallStrC90(SQVMClient* vm)
{
    g_pClientEngineA->CallStrC90(vm->_stack[1]._unVal._string->m_szVal);
    return FinishSqVoid(vm);
}

// @decomp va=0x1407ad700 symbol=SqEngineCallStrB8 status=cleaned name=SqEngineCallStrB8 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqEngineCallStrB8(SQVMClient* vm)
{
    g_pClientEngineA->CallStrB8(vm->_stack[1]._unVal._string->m_szVal);
    return FinishSqVoid(vm);
}

// @decomp va=0x1407a9fb0 symbol=SqEngineCallTwoStrCF0 status=cleaned name=SqEngineCallTwoStrCF0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqEngineCallTwoStrCF0(SQVMClient* vm)
{
    SQObjectClient* pStack = vm->_stack;
    g_pClientEngineA->CallTwoStrCF0(pStack[1]._unVal._string->m_szVal, pStack[2]._unVal._string->m_szVal);
    return FinishSqVoid(vm);
}

// @decomp va=0x1407ab340 symbol=SqPushStateName status=cleaned name=SqPushStateName subsys=client_entities
extern "C" DECOMP_NOINLINE int SqPushStateName(SQVMClient* vm)
{
    sq_pushstring_W7(vm, g_pszStateNames[g_byStateIdx], -1);
    return FinishSqOne(vm);
}

// @decomp va=0x1407ab5c0 symbol=SqPushSlotName status=cleaned name=SqPushSlotName subsys=client_entities
extern "C" DECOMP_NOINLINE int SqPushSlotName(SQVMClient* vm)
{
    int idx = g_nCurSlotIdx;
    const char* psz = (idx == -1) ? "" : g_SlotEntries[idx].m_szName;
    sq_pushstring_W7(vm, psz, -1);
    return FinishSqOne(vm);
}

// @decomp va=0x1407ae220 symbol=SqIsModeThree status=cleaned name=SqIsModeThree subsys=client_entities
extern "C" DECOMP_NOINLINE int SqIsModeThree(SQVMClient* vm)
{
    ScriptNative::PushBool(vm, g_pClientEngineB->GetMode78() == 3);
    return FinishSqOne(vm);
}

// @decomp va=0x1407aa580 symbol=SqIsLevelFlagClear status=cleaned name=SqIsLevelFlagClear subsys=client_entities
extern "C" DECOMP_NOINLINE int SqIsLevelFlagClear(SQVMClient* vm)
{
    CLevelInfoClient* pInfo = g_pClientEngineA->GetLevelInfo();
    bool bRes = (!pInfo || pInfo->m_bFlag1FE);
    ScriptNative::PushBool(vm, bRes);
    return FinishSqOne(vm);
}

// @decomp va=0x140846110 symbol=SqIsLevelActiveAndValid status=cleaned name=SqIsLevelActiveAndValid subsys=client_entities
extern "C" DECOMP_NOINLINE int SqIsLevelActiveAndValid(SQVMClient* vm)
{
    CLevelInfoClient* pInfo = g_pClientEngineA->GetLevelInfo();
    bool bRes = (pInfo && pInfo->m_bFlag1FF && pInfo->m_bFlag1FE && pInfo->m_nState >= 1);
    ScriptNative::PushBool(vm, bRes);
    return FinishSqOne(vm);
}

// @decomp va=0x1407b09f0 symbol=SqQueryFlags7E8And7F8 status=cleaned name=SqQueryFlags7E8And7F8 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlags7E8And7F8(SQVMClient* vm)
{
    bool bRes = (g_pClientEngineA->QueryFlag7E8() && g_pClientEngineA->QueryFlag7F8() == true);
    ScriptNative::PushBool(vm, bRes);
    return FinishSqOne(vm);
}

// @decomp va=0x1407b0ac0 symbol=SqQueryFlags7E8AndNot7F8 status=cleaned name=SqQueryFlags7E8AndNot7F8 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlags7E8AndNot7F8(SQVMClient* vm)
{
    bool bRes = (g_pClientEngineA->QueryFlag7E8() && !g_pClientEngineA->QueryFlag7F8());
    ScriptNative::PushBool(vm, bRes);
    return FinishSqOne(vm);
}

// @decomp va=0x1408420d0 symbol=SqGetSettingBool status=cleaned name=SqGetSettingBool subsys=client_entities
extern "C" DECOMP_NOINLINE int SqGetSettingBool(SQVMClient* vm)
{
    bool* pVal = reinterpret_cast<bool*>(GetScriptSetting_W7(vm, 0, -1));
    int ret;
    if (!pVal)
    {
        ret = -1;
    }
    else
    {
        ScriptNative::PushBool(vm, *pVal);
        ret = 1;
    }
    SQSharedStateClient* ss = vm->_shared;
    if (ss->_hasError == 0)
    {
        return ret;
    }
    ScriptNative::PopPendingError(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x1408421a0 symbol=SqGetSettingFloat status=cleaned name=SqGetSettingFloat subsys=client_entities
extern "C" DECOMP_NOINLINE int SqGetSettingFloat(SQVMClient* vm)
{
    float* pVal = reinterpret_cast<float*>(GetScriptSetting_W7(vm, 2, -1));
    int ret;
    if (!pVal)
    {
        ret = -1;
    }
    else
    {
        sq_pushfloat_W7(vm, *pVal);
        ret = 1;
    }
    SQSharedStateClient* ss = vm->_shared;
    if (ss->_hasError == 0)
    {
        return ret;
    }
    ScriptNative::PopPendingError(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x140842200 symbol=SqGetSettingVec status=cleaned name=SqGetSettingVec subsys=client_entities
extern "C" DECOMP_NOINLINE int SqGetSettingVec(SQVMClient* vm)
{
    void* pVal = GetScriptSetting_W7(vm, 3, -1);
    int ret;
    if (!pVal)
    {
        ret = -1;
    }
    else
    {
        sq_pushvec_W7(vm, pVal);
        ret = 1;
    }
    SQSharedStateClient* ss = vm->_shared;
    if (ss->_hasError == 0)
    {
        return ret;
    }
    ScriptNative::PopPendingError(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x140842260 symbol=SqGetSettingString status=cleaned name=SqGetSettingString subsys=client_entities
extern "C" DECOMP_NOINLINE int SqGetSettingString(SQVMClient* vm)
{
    const char** ppVal = reinterpret_cast<const char**>(GetScriptSetting_W7(vm, 4, -1));
    int ret;
    if (!ppVal)
    {
        ret = -1;
    }
    else
    {
        sq_pushstring_W7(vm, *ppVal, -1);
        ret = 1;
    }
    SQSharedStateClient* ss = vm->_shared;
    if (ss->_hasError == 0)
    {
        return ret;
    }
    ScriptNative::PopPendingError(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x1408422c0 symbol=SqGetSettingWideString status=cleaned name=SqGetSettingWideString subsys=client_entities
extern "C" DECOMP_NOINLINE int SqGetSettingWideString(SQVMClient* vm)
{
    const void** ppVal = reinterpret_cast<const void**>(GetScriptSetting_W7(vm, 5, 6));
    int ret;
    if (!ppVal)
    {
        ret = -1;
    }
    else
    {
        sq_pushstring_w_W7(vm, *ppVal, -1);
        ret = 1;
    }
    SQSharedStateClient* ss = vm->_shared;
    if (ss->_hasError == 0)
    {
        return ret;
    }
    ScriptNative::PopPendingError(ss->_lasterror, vm);
    return -1;
}

// ===========================================================================
namespace Sec_w7_client_sq_natives_2
{
// Client Squirrel native bindings and team statistic queries.

namespace Inner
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

}
using namespace Inner; // namespace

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
} // namespace Sec_w7_client_sq_natives_2

// ===========================================================================
namespace Sec_w7_client_sq_natives_3
{
// Additional client Squirrel native bindings.

namespace Inner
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
    u8  pad_68[0x10];
    u32 _top;
    u8  pad_7c[0xc];
    SQObjectW7* _stack;
};

struct CStringObjW7
{
    u8   pad0[0x40];
    char m_szValue[1];
};

struct CGlobalVarsW7
{
    u8    pad0[0x10];
    float m_flCurTime;
};

struct CStrResultW7
{
    s32  m_nLen;
    u8   pad_4[0xc];
    char m_szText[0x1ef];
    u8   m_bValid;
};

struct CSlotDescW7
{
    const char* m_pszName;
    u8          pad_8[0x118];
};

struct CTaskParamsW7
{
    s32   m_nSize;
    s32   m_nPad;
    void* m_pCallback;
    s32   m_nParam0;
    s32   m_nParam1;
    s32   m_nParam2;
};

struct IVFuncObjW7
{
    void** vftable;
};

struct CFloat2W7
{
    float x;
    float y;
};

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void sq_pushbool_w7(SQVMW7* vm, bool bVal);
extern void sq_pushstring_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern void sq_pushasset_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern bool sq_getentity_w7(SQVMW7* vm, void** ppEnt);
extern void SetSlotFlag_w7(void* pObj, s32 slot);
extern void (*g_pfnScheduleTask_w7)(const CTaskParamsW7* pParams);
extern void* g_pTaskCallback_w7;
extern void EntitySetFlagInt_w7(void* pEnt, bool bFlag, s32 val);
extern void* HashString_w7(const char* pszStr);
extern bool EntityCheckPair_w7(void* pEnt, const char* pszA, const char* pszB);
extern void* GetObjFromArg_w7(const SQObjectW7* pObj);
extern void DoObjActionA_w7(void* pObj);
extern void DoObjActionB_w7(void* pObj);
extern void DoObjActionStr_w7(const SQObjectW7* pObj, const char* pszStr);
extern void SetIntFloatFlag_w7(s32 nVal, float flVal, bool bFlag);

extern u8 g_SlotTableW7[];
extern CFloat2W7 g_Vec2GlobalW7;
extern IVFuncObjW7* g_pClientSysW7;
extern IVFuncObjW7* g_pHudSysW7;
extern CGlobalVarsW7* g_pGlobalVarsW7;
extern float g_flLastTimeW7;
extern IVFuncObjW7 g_EventMgrW7;
extern u8 g_bEventMgrReadyW7;
extern IVFuncObjW7 g_ConfigObjW7;
extern s32 g_nSelectedIdxW7;
extern u8 g_ItemEntriesW7[];
extern IVFuncObjW7* g_pEngineSysW7;
extern u8 g_bSysInitializedW7;
extern CSlotDescW7* g_pSlotDescsW7;
extern const char g_szEmptyW7[];

inline s32 SqEpilogue(SQVMW7* vm, s32 ret)
{
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

inline s32 sq_getint_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000002u)
        return o->_nInteger;
    return static_cast<s32>(o->_flFloat);
}

inline float sq_getfloat_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000004u)
        return o->_flFloat;
    return static_cast<float>(o->_nInteger);
}

}
using namespace Inner; // namespace

// @decomp va=0x1406b2a60 symbol=SqSetSlotFlagChecked status=cleaned name=SqSetSlotFlagChecked subsys=client_entities
extern "C" s32 SqSetSlotFlagChecked(SQVMW7* vm)
{
    s32 slot = sq_getint_arg(vm, 1);
    if (static_cast<u32>(slot) <= 0x1fu)
        SetSlotFlag_w7(g_SlotTableW7, slot);
    else
        Warning_w7("ScriptColorCorrection_Release: Invalid colorcorrection index: %d\n");
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407a83c0 symbol=SqScheduleDefaultTask status=cleaned name=SqScheduleDefaultTask subsys=client_entities
extern "C" s32 SqScheduleDefaultTask(SQVMW7* vm)
{
    CTaskParamsW7 params;
    params.m_nSize = 0x20;
    params.m_pCallback = g_pTaskCallback_w7;
    params.m_nParam0 = 0xe;
    params.m_nParam1 = 8;
    params.m_nParam2 = 0x1f4;
    g_pfnScheduleTask_w7(&params);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407a90e0 symbol=SqCheckClientSysDD8 status=cleaned name=SqCheckClientSysDD8 subsys=client_entities
extern "C" s32 SqCheckClientSysDD8(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    if (!reinterpret_cast<bool(*)(IVFuncObjW7*, s32)>(g_pClientSysW7->vftable[0xdd8 / 8])(g_pClientSysW7, idx))
        Warning_w7("Unable to execute this message");
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1406af430 symbol=SqEntitySetFlagInt status=cleaned name=SqEntitySetFlagInt subsys=client_entities
extern "C" s32 SqEntitySetFlagInt(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7* sb = vm->_stackbase;
    s32 val = (sb[2]._type == 0x5000002u) ? sb[2]._nInteger : static_cast<s32>(sb[2]._flFloat);
    EntitySetFlagInt_w7(pEnt, sb[1]._nInteger != 0, val);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407aae40 symbol=SqDispatchHashC48 status=cleaned name=SqDispatchHashC48 subsys=client_entities
extern "C" s32 SqDispatchHashC48(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    if (sObj->m_szValue[0] == '\0')
        Warning_w7("userIdString cannot be an empty string");
    else
    {
        void* h = HashString_w7(sObj->m_szValue);
        reinterpret_cast<void(*)(IVFuncObjW7*, void*)>(g_pClientSysW7->vftable[0xc48 / 8])(g_pClientSysW7, h);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407aaf30 symbol=SqDispatchHashC20 status=cleaned name=SqDispatchHashC20 subsys=client_entities
extern "C" s32 SqDispatchHashC20(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    if (sObj->m_szValue[0] == '\0')
        Warning_w7("userIdString cannot be an empty string");
    else
    {
        void* h = HashString_w7(sObj->m_szValue);
        reinterpret_cast<void(*)(IVFuncObjW7*, void*)>(g_pClientSysW7->vftable[0xc20 / 8])(g_pClientSysW7, h);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407aafa0 symbol=SqDispatchHash5E8 status=cleaned name=SqDispatchHash5E8 subsys=client_entities
extern "C" s32 SqDispatchHash5E8(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    if (sObj->m_szValue[0] == '\0')
        Warning_w7("userIdString cannot be an empty string");
    else
    {
        void* h = HashString_w7(sObj->m_szValue);
        reinterpret_cast<void(*)(IVFuncObjW7*, void*)>(g_pClientSysW7->vftable[0x5e8 / 8])(g_pClientSysW7, h);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1408463a0 symbol=SqHudSysCall4C8 status=cleaned name=SqHudSysCall4C8 subsys=client_entities
extern "C" s32 SqHudSysCall4C8(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    if (idx < 0)
        Warning_w7("Count must be >= 0 (%d)");
    else
        reinterpret_cast<void(*)(IVFuncObjW7*, s32)>(g_pHudSysW7->vftable[0x4c8 / 8])(g_pHudSysW7, idx);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x140847410 symbol=SqHudSysCall528 status=cleaned name=SqHudSysCall528 subsys=client_entities
extern "C" s32 SqHudSysCall528(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    if (idx < 0)
        Warning_w7("achievementId CANNOT be negative");
    else
        reinterpret_cast<void(*)(IVFuncObjW7*, s32)>(g_pHudSysW7->vftable[0x528 / 8])(g_pHudSysW7, idx);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407abd50 symbol=SqDoObjActionA status=cleaned name=SqDoObjActionA subsys=client_entities
extern "C" s32 SqDoObjActionA(SQVMW7* vm)
{
    SQObjectW7 obj = vm->_stackbase[1];
    void* p = GetObjFromArg_w7((obj._type != 0x1000001u) ? &obj : nullptr);
    DoObjActionA_w7(p);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407abe40 symbol=SqDoObjActionB status=cleaned name=SqDoObjActionB subsys=client_entities
extern "C" s32 SqDoObjActionB(SQVMW7* vm)
{
    SQObjectW7 obj = vm->_stackbase[1];
    void* p = GetObjFromArg_w7((obj._type != 0x1000001u) ? &obj : nullptr);
    DoObjActionB_w7(p);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x14070b5c0 symbol=SqSetConfigMode status=cleaned name=SqSetConfigMode subsys=client_entities
extern "C" s32 SqSetConfigMode(SQVMW7* vm)
{
    s32 mode = sq_getint_arg(vm, 1);
    if (static_cast<u32>(mode) <= 5u)
        reinterpret_cast<void(*)(IVFuncObjW7*, s32)>(g_ConfigObjW7.vftable[0x238 / 8])(&g_ConfigObjW7, mode);
    else
        Warning_w7("ActivateOffhandWeaponByIndex: Invalid offhand weapon index specified.");
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407aa970 symbol=SqGetClientSysStr270 status=cleaned name=SqGetClientSysStr270 subsys=client_entities
extern "C" s32 SqGetClientSysStr270(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    const char* s = reinterpret_cast<const char*(*)(IVFuncObjW7*, s64)>(g_pClientSysW7->vftable[0x270 / 8])(g_pClientSysW7, idx);
    sq_pushstring_w7(vm, s, -1);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407ad400 symbol=SqInitClientSys8B0 status=cleaned name=SqInitClientSys8B0 subsys=client_entities
extern "C" s32 SqInitClientSys8B0(SQVMW7* vm)
{
    reinterpret_cast<void(*)(IVFuncObjW7*)>(g_pClientSysW7->vftable[0x8b0 / 8])(g_pClientSysW7);
    if (g_bSysInitializedW7)
        Warning_w7("LiveStream_Resume called when live stream wasn't disabled.\n");
    else
    {
        reinterpret_cast<void(*)(IVFuncObjW7*)>(g_pClientSysW7->vftable[0x8b0 / 8])(g_pClientSysW7);
        g_bSysInitializedW7 = 1;
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1408fa6b0 symbol=SqGetSlotDescName status=cleaned name=SqGetSlotDescName subsys=client_entities
extern "C" s32 SqGetSlotDescName(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    sq_pushstring_w7(vm, g_pSlotDescsW7[idx].m_pszName, -1);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407aa450 symbol=SqGetClientSysStrD58 status=cleaned name=SqGetClientSysStrD58 subsys=client_entities
extern "C" s32 SqGetClientSysStrD58(SQVMW7* vm)
{
    CStrResultW7* res = reinterpret_cast<CStrResultW7*(*)(IVFuncObjW7*)>(g_pClientSysW7->vftable[0xd58 / 8])(g_pClientSysW7);
    const char* psz = (res && res->m_bValid && res->m_nLen >= 1) ? res->m_szText : g_szEmptyW7;
    sq_pushstring_w7(vm, psz, -1);
    return SqEpilogue(vm, 1);
}
} // namespace Sec_w7_client_sq_natives_3

// ===========================================================================
namespace Sec_w7_client_sq_natives_4
{
// Additional client and HUD Squirrel native bindings (batch 4).

namespace Inner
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
    u8  pad_68[0x10];
    u32 _top;
    u8  pad_7c[0xc];
    SQObjectW7* _stack;
};

struct CStringObjW7
{
    u8   pad0[0x40];
    char m_szValue[1];
};

struct CConVarW7
{
    void** vftable;
    u8     pad_8[0x64];
    s32    m_nValue;
};

struct CFloatPairObjW7
{
    u8    pad0[0xa1c];
    float m_flX;
    float m_flY;
};

struct CKeyEntryW7
{
    u8 pad0[0x4a];
    u8 m_bReadOnly;
};

struct CStateObj2dcW7
{
    u8  pad0[0x2dc];
    u16 m_wHandle;
    u8  pad_2de[0x1e];
    u8  m_bFlag2fc;
    u8  pad_2fd;
    u8  m_bFlag2fe;
};

struct IVFuncObjW7
{
    void** vftable;
};

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void sq_pushbool_w7(SQVMW7* vm, bool bVal);
extern void sq_pushstring_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern bool sq_getentity_w7(SQVMW7* vm, void** ppEnt);
extern void* GetCtx_w7();
extern void SetCtxValue_w7(void* pCtx, void* pKey, const char* pszVal);
extern void ValidateName_w7(const char* pszName);
extern void DispatchStr_w7(const SQObjectW7* pObj, const char* pszA, const char* pszB);
extern const char* LookupByIntStrBool_w7(s32 nVal, const char* pszStr, bool bFlag);
extern void DispatchHudStrPair_w7(const SQObjectW7* pObj, const char* pszA, const char* pszB);
extern void SetSlotBool_w7(s32 slot, bool bVal);
extern void* LookupObjA_w7(const SQObjectW7* pObj, const char* pszA, const char* pszB);
extern void* LookupObjB_w7(const SQObjectW7* pObj, const char* pszA, const char* pszB);
extern void PushObjResult_w7(SQVMW7* vm, void* pObj);
extern s32 GetKeyIndex_w7(s32 arg);
extern void ResetKey_w7(s32 idx);
extern bool CheckEntObj_w7(void* pEnt, const SQObjectW7* pObj);

extern float g_flWidthW7;
extern float g_flHeightW7;
extern IVFuncObjW7* g_pUISysW7;
extern IVFuncObjW7* g_pRenderSysW7;
extern IVFuncObjW7* g_pClientSysW7;
extern IVFuncObjW7* g_pServerSysW7;
extern IVFuncObjW7* g_pAudioSysW7;
extern IVFuncObjW7 g_EventMgrW7;
extern u8 g_bEventMgrReadyW7;
extern IVFuncObjW7 g_StringSysW7;
extern CConVarW7* g_pCvarToggleW7;
extern CConVarW7* g_pCvarModeAW7;
extern CConVarW7* g_pCvarModeBW7;
extern void* g_pCurKeyW7;
extern CFloatPairObjW7* g_pFloatPairW7;
extern CStateObj2dcW7* g_pState2dcW7;
extern IVFuncObjW7* g_pHandleMgrW7;
extern u64 g_uCachedIdW7;
extern u64 g_uCachedTimeW7;
extern u64 g_uCurTimeW7;
extern const char g_szConstArgW7[];
extern const char g_szEmptyW7[];
extern const char g_szTagW7[];
extern const char g_szCmdW7[];
extern const char g_szPrefixW7[];
extern CKeyEntryW7* g_pKeyTableW7;

inline s32 SqEpilogue(SQVMW7* vm, s32 ret)
{
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

inline s32 sq_getint_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000002u)
        return o->_nInteger;
    return static_cast<s32>(o->_flFloat);
}

inline float sq_getfloat_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000004u)
        return o->_flFloat;
    return static_cast<float>(o->_nInteger);
}

}
using namespace Inner; // namespace

// @decomp va=0x1407a8340 symbol=SqResizeViewport status=cleaned name=SqResizeViewport subsys=client_entities
extern "C" s32 SqResizeViewport(SQVMW7* vm)
{
    s32 x, y;
    reinterpret_cast<void(*)(IVFuncObjW7*, s32, s32, s32*, s32*)>(g_pUISysW7->vftable[0xa8 / 8])(
        g_pUISysW7, static_cast<s32>(g_flWidthW7), static_cast<s32>(g_flHeightW7), &x, &y);
    reinterpret_cast<void(*)(IVFuncObjW7*)>(g_pRenderSysW7->vftable[0x258 / 8])(g_pRenderSysW7);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407a7ff0 symbol=SqValidateAndRegisterStr status=cleaned name=SqValidateAndRegisterStr subsys=client_entities
extern "C" s32 SqValidateAndRegisterStr(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    const char* psz = sObj->m_szValue;
    if (psz)
        ValidateName_w7(psz);
    reinterpret_cast<void(*)(IVFuncObjW7*, const char*, const char*)>(g_StringSysW7.vftable[0x138 / 8])(&g_StringSysW7, psz, g_szTagW7);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407aaa90 symbol=SqGetClientSysStr220 status=cleaned name=SqGetClientSysStr220 subsys=client_entities
extern "C" s32 SqGetClientSysStr220(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    const char* res = reinterpret_cast<const char*(*)(IVFuncObjW7*, const char*, const char*)>(g_pClientSysW7->vftable[0x220 / 8])(g_pClientSysW7, sObj->m_szValue, g_szConstArgW7);
    sq_pushstring_w7(vm, res ? res : g_szEmptyW7, -1);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1406a59a0 symbol=SqCheckEntObj status=cleaned name=SqCheckEntObj subsys=client_entities
extern "C" s32 SqCheckEntObj(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7 obj = vm->_stackbase[1];
    bool res = CheckEntObj_w7(pEnt, (obj._type != 0x1000001u) ? &obj : nullptr);
    sq_pushbool_w7(vm, res);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407af500 symbol=SqRefreshCachedId status=cleaned name=SqRefreshCachedId subsys=client_entities
extern "C" s32 SqRefreshCachedId(SQVMW7* vm)
{
    void* p = reinterpret_cast<void*(*)(IVFuncObjW7*)>(g_pServerSysW7->vftable[0x220 / 8])(g_pServerSysW7);
    u64 id = reinterpret_cast<u64(*)(IVFuncObjW7*, void*, const char*)>(g_pAudioSysW7->vftable[0x270 / 8])(g_pAudioSysW7, p, g_szPrefixW7);
    if (g_uCachedIdW7 != id)
    {
        g_uCachedIdW7 = id;
        g_uCachedTimeW7 = g_uCurTimeW7;
    }
    return SqEpilogue(vm, 0);
}
} // namespace Sec_w7_client_sq_natives_4

// ===========================================================================
namespace Sec_w7_client_sq_natives_5
{
// Client Squirrel native bindings (batch 5).

namespace Inner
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
    u8  pad0[0x54];
    u32 _stackbase_idx;
    SQObjectW7* _stackbase;
    SQSharedStateW7* _sharedstate;
    u8  pad_68[0x10];
    u32 _top;
    u8  pad_7c[0xc];
    SQObjectW7* _stack;
};

struct CStringObjW7
{
    u8   pad0[0x40];
    char m_szValue[1];
};

struct CConVarW7
{
    void** vftable;
    u8     pad_8[0x64];
    s32    m_nValue;
};

struct IVFuncObjW7
{
    void** vftable;
};

struct CEntInfoW7
{
    void* m_pEntity;
    u32   m_SerialNumber;
    s32   m_Pad;
    void* m_pPrev;
    void* m_pNext;
};

struct CEntWithSub3e8W7
{
    u8 pad0[0x3e8];
    IVFuncObjW7* m_pSub;
};

struct CPlayerDataW7
{
    u8    pad0[0x2219];
    u8    m_bTeamIdx;
    u8    pad_221a[0x6];
    void* m_pData;
};

struct CSlotFlagW7
{
    u8 pad0[0x19];
    u8 m_nFlags;
    u8 pad_1a[0xe];
};

struct CFloat2W7
{
    float x;
    float y;
};

struct CFloat3W7
{
    float x;
    float y;
    float z;
};

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void sq_pushbool_w7(SQVMW7* vm, bool bVal);
extern void sq_pushstring_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern bool sq_getentity_w7(SQVMW7* vm, void** ppEnt);
extern void PushEnt_w7(SQVMW7* vm, void* pEnt);
extern void* HashString_w7(const char* pszStr);
extern void DoSlotActionA_w7(s32 slot, const SQObjectW7* pObj);
extern void DoSlotActionB_w7(s32 slot, const SQObjectW7* pObj);
extern void* EntLookupVec_w7(void* pEnt, const void* pA, const void* pB, float flVal);
extern bool CheckStringKey_w7(const char* pszKey);
extern void CallPos3_w7(s32 idx, const void* pPosA, const CFloat3W7* pPosB, void* pGlobal);
extern u16 FindSymId_w7(void* pTbl, const char* pszName);
extern void CallVec3_w7(SQVMW7* vm, const CFloat3W7* pVec);
extern void CallMultiArg_w7(s32 g, s32 a, const char* sA, const char* sB, s32 b);
extern s32 SetSlotFlagObj_w7(SQVMW7* vm, s32 slot, const SQObjectW7* pObj, s32 flag);
extern void SetSlotFlagObjBool_w7(SQVMW7* vm, s32 slot, const SQObjectW7* pObj, s32 flag, bool bVal);
extern CEntWithSub3e8W7* GetObjFromArg_w7(const SQObjectW7* pObj);
extern void CallFloat4Str_w7(float flVal, const char* s1, const char* s2, bool bFlag, const char* s3, const char* s4);
extern s32 CallPlayerHelper_w7(const void* pTbl, void* pData, void* pCtx);
extern const char* GetPlayerName_w7(void* pEnt);
extern s32 GetKeyIdx_w7(s32 slot);
extern void* GetObjIdx_w7(s32 slot);
extern void ValidateStr_w7(const char* pszStr);
extern s32 FormatStr_w7(char* pBuf, s32 size, const char* fmt, ...);
extern void RegisterStr_w7(const char* pBuf, const char* pRaw, s32 zero);
extern u64 ParseUint_w7(const char* pStr, char** ppEnd, s32 base);
extern void* GetAsyncMgr_w7();
extern void DispatchAsync_w7(void* pMgr, u64 id, s32 timeout, void* pCb, void* pNull);
extern void AsyncCallback_w7();

extern IVFuncObjW7* g_pClientSysW7;
extern IVFuncObjW7* g_pHudSysW7;
extern IVFuncObjW7 g_EventMgrW7;
extern u8 g_bEventMgrReadyW7;
extern IVFuncObjW7 g_HandlePoolW7;
extern u8 g_bHandleValidW7;
extern u32 g_hActiveEntW7;
extern CEntInfoW7 g_EntityListW7[];
extern void* g_pGlobalCtxW7;
extern char g_szSymTblW7[];
extern IVFuncObjW7* g_pSymMgrW7;
extern s32 g_nGlobalIdW7;
extern CConVarW7* g_pCvarAW7;
extern CConVarW7* g_pCvarBW7;
extern s32 g_nHandleVal0W7;
extern s32 g_nHandleVal1W7;
extern IVFuncObjW7* g_pMatSysW7;
extern const void* g_pTeamTableW7[];
extern u32 g_hLocalPlayerW7;
extern u8 g_pLocalCtxW7[];
extern const char g_szEmptyW7[];
extern IVFuncObjW7* g_pFactoryW7;
extern CSlotFlagW7 g_SlotFlagsW7[];
extern void* g_pBoundObjsW7[];
extern u8 g_bFlagByteW7;
extern IVFuncObjW7 g_ScreenObjW7;
extern const char g_szFmtW7[];
extern char g_szBufW7[0x40];
extern const char g_szFmtShortW7[];
extern float g_flParamAW7;
extern float g_flParamBW7;

inline s32 SqEpilogue(SQVMW7* vm, s32 ret)
{
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

inline void sq_pushobj_inline(SQVMW7* vm, u32 type, u64 payload)
{
    SQObjectW7 obj;
    obj._type = type;
    obj._flags = 0;
    obj._pPtr = reinterpret_cast<void*>(payload);
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectW7* dst = &vm->_stack[top];
    if (dst->_type & 0x8000000u)
    {
        SQRefCountedW7* ref = static_cast<SQRefCountedW7*>(dst->_pPtr);
        *dst = obj;
        if (--ref->_uiRef == 0)
            reinterpret_cast<void(*)(SQRefCountedW7*)>(ref->vftable[1])(ref);
    }
    else
    {
        *dst = obj;
    }
}

inline void sq_pushint_inline(SQVMW7* vm, s32 val)
{
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = val;
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectW7* dst = &vm->_stack[top];
    if (dst->_type & 0x8000000u)
    {
        SQRefCountedW7* ref = static_cast<SQRefCountedW7*>(dst->_pPtr);
        *dst = obj;
        if (--ref->_uiRef == 0)
            reinterpret_cast<void(*)(SQRefCountedW7*)>(ref->vftable[1])(ref);
    }
    else
    {
        *dst = obj;
    }
}

inline void* ResolveHandle(u32 idx)
{
    if (idx != 0xffffffffu)
    {
        CEntInfoW7* info = &g_EntityListW7[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

inline s32 sq_getint_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000002u)
        return o->_nInteger;
    return static_cast<s32>(o->_flFloat);
}

inline float sq_getfloat_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000004u)
        return o->_flFloat;
    return static_cast<float>(o->_nInteger);
}

}
using namespace Inner; // namespace

// @decomp va=0x1407aadc0 symbol=SqCheckHashC50 status=cleaned name=SqCheckHashC50 subsys=client_entities
extern "C" s32 SqCheckHashC50(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    bool res;
    if (sObj->m_szValue[0] == '\0')
    {
        Warning_w7("userIdString cannot be an empty string");
        res = false;
    }
    else
    {
        void* h = HashString_w7(sObj->m_szValue);
        res = reinterpret_cast<bool(*)(IVFuncObjW7*, void*)>(g_pClientSysW7->vftable[0xc50 / 8])(g_pClientSysW7, h);
    }
    sq_pushbool_w7(vm, res);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407aaeb0 symbol=SqCheckHashC28 status=cleaned name=SqCheckHashC28 subsys=client_entities
extern "C" s32 SqCheckHashC28(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    bool res;
    if (sObj->m_szValue[0] == '\0')
    {
        Warning_w7("userIdString cannot be an empty string");
        res = false;
    }
    else
    {
        void* h = HashString_w7(sObj->m_szValue);
        res = reinterpret_cast<bool(*)(IVFuncObjW7*, void*)>(g_pClientSysW7->vftable[0xc28 / 8])(g_pClientSysW7, h);
    }
    sq_pushbool_w7(vm, res);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408fa7c0 symbol=SqDoSlotActionA status=cleaned name=SqDoSlotActionA subsys=client_entities
extern "C" s32 SqDoSlotActionA(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    SQObjectW7 obj = sb[2];
    const SQObjectW7* pObj = (obj._type != 0x1000001u) ? &obj : nullptr;
    s32 slot = (sb[1]._type == 0x5000002u) ? sb[1]._nInteger : static_cast<s32>(sb[1]._flFloat);
    DoSlotActionA_w7(slot, pObj);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1408fa850 symbol=SqDoSlotActionB status=cleaned name=SqDoSlotActionB subsys=client_entities
extern "C" s32 SqDoSlotActionB(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    SQObjectW7 obj = sb[2];
    const SQObjectW7* pObj = (obj._type != 0x1000001u) ? &obj : nullptr;
    s32 slot = (sb[1]._type == 0x5000002u) ? sb[1]._nInteger : static_cast<s32>(sb[1]._flFloat);
    DoSlotActionB_w7(slot, pObj);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1406a46d0 symbol=SqEntLookupVec status=cleaned name=SqEntLookupVec subsys=client_entities
extern "C" s32 SqEntLookupVec(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7* sb = vm->_stackbase;
    float flVal = (sb[3]._type == 0x5000004u) ? sb[3]._flFloat : static_cast<float>(sb[3]._nInteger);
    void* res = EntLookupVec_w7(pEnt, reinterpret_cast<u8*>(sb) + 0x14, reinterpret_cast<u8*>(sb) + 0x24, flVal);
    PushEnt_w7(vm, res);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407ae280 symbol=SqCallMultiArg status=cleaned name=SqCallMultiArg subsys=client_entities
extern "C" s32 SqCallMultiArg(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    s32 b = (sb[5]._type == 0x5000002u) ? sb[5]._nInteger : static_cast<s32>(sb[5]._flFloat);
    s32 a = (sb[2]._type == 0x5000002u) ? sb[2]._nInteger : static_cast<s32>(sb[2]._flFloat);
    CStringObjW7* sA = static_cast<CStringObjW7*>(sb[3]._pPtr);
    CStringObjW7* sB = static_cast<CStringObjW7*>(sb[4]._pPtr);
    CallMultiArg_w7(g_nGlobalIdW7, a, sA->m_szValue, sB->m_szValue, b);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407a6210 symbol=SqSetSlotObj0 status=cleaned name=SqSetSlotObj0 subsys=client_entities
extern "C" s32 SqSetSlotObj0(SQVMW7* vm)
{
    SQObjectW7* o = &vm->_stackbase[1];
    s32 slot;
    if (o->_type & 0x04000000u)
        slot = (o->_type == 0x5000004u) ? static_cast<s32>(o->_flFloat) : o->_nInteger;
    s32 ret;
    if (static_cast<u32>(slot) <= 0x8au)
    {
        SQObjectW7 obj = vm->_stackbase[2];
        ret = SetSlotFlagObj_w7(vm, slot, &obj, 0);
    }
    else
    {
        Warning_w7("Invalid button ID %d\n");
        ret = -1;
    }
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x1407a6340 symbol=SqSetSlotObj1 status=cleaned name=SqSetSlotObj1 subsys=client_entities
extern "C" s32 SqSetSlotObj1(SQVMW7* vm)
{
    SQObjectW7* o = &vm->_stackbase[1];
    s32 slot;
    if (o->_type & 0x04000000u)
        slot = (o->_type == 0x5000004u) ? static_cast<s32>(o->_flFloat) : o->_nInteger;
    s32 ret;
    if (static_cast<u32>(slot) <= 0x8au)
    {
        SQObjectW7 obj = vm->_stackbase[2];
        ret = SetSlotFlagObj_w7(vm, slot, &obj, 1);
    }
    else
    {
        Warning_w7("Invalid button ID %d\n");
        ret = -1;
    }
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x1407a5ee0 symbol=SqPushHandle0 status=cleaned name=SqPushHandle0 subsys=client_entities
extern "C" s32 SqPushHandle0(SQVMW7* vm)
{
    sq_pushobj_inline(vm, 0x800u, static_cast<u32>(g_nHandleVal0W7));
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407a5f70 symbol=SqPushHandle1 status=cleaned name=SqPushHandle1 subsys=client_entities
extern "C" s32 SqPushHandle1(SQVMW7* vm)
{
    sq_pushobj_inline(vm, 0x800u, static_cast<u32>(g_nHandleVal1W7));
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408f9cb0 symbol=SqValidateMatSysKey status=cleaned name=SqValidateMatSysKey subsys=client_entities
extern "C" s32 SqValidateMatSysKey(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    const char* psz = sObj->m_szValue;
    if (psz && psz[0] != '\0')
    {
        if (!reinterpret_cast<s32(*)(IVFuncObjW7*, const char*)>(g_pMatSysW7->vftable[0x10 / 8])(g_pMatSysW7, psz))
            Warning_w7("Couldn't precache '%s'.\n", psz);
    }
    else
    {
        Warning_w7("Empty model name.\n");
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407b0420 symbol=SqCallFloat4Str status=cleaned name=SqCallFloat4Str subsys=client_entities
extern "C" s32 SqCallFloat4Str(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    float flVal = (sb[1]._type == 0x5000004u) ? sb[1]._flFloat : static_cast<float>(sb[1]._nInteger);
    CStringObjW7* s1 = static_cast<CStringObjW7*>(sb[2]._pPtr);
    CStringObjW7* s2 = static_cast<CStringObjW7*>(sb[3]._pPtr);
    CStringObjW7* s3 = static_cast<CStringObjW7*>(sb[5]._pPtr);
    CStringObjW7* s4 = static_cast<CStringObjW7*>(sb[6]._pPtr);
    CallFloat4Str_w7(flVal, s1->m_szValue, s2->m_szValue, sb[4]._nInteger != 0, s3->m_szValue, s4->m_szValue);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407ab1c0 symbol=SqPushFlagByteInt status=cleaned name=SqPushFlagByteInt subsys=client_entities
extern "C" s32 SqPushFlagByteInt(SQVMW7* vm)
{
    sq_pushint_inline(vm, g_bFlagByteW7);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407af3a0 symbol=SqSetScreenVec2 status=cleaned name=SqSetScreenVec2 subsys=client_entities
extern "C" s32 SqSetScreenVec2(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    float y = (sb[2]._type == 0x5000004u) ? sb[2]._flFloat : static_cast<float>(sb[2]._nInteger);
    float x = (sb[1]._type == 0x5000004u) ? sb[1]._flFloat : static_cast<float>(sb[1]._nInteger);
    CFloat2W7 v;
    v.x = x;
    v.y = y;
    reinterpret_cast<void(*)(IVFuncObjW7*, const CFloat2W7*)>(g_ScreenObjW7.vftable[0x258 / 8])(&g_ScreenObjW7, &v);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407a8070 symbol=SqFormatAndRegisterStr status=cleaned name=SqFormatAndRegisterStr subsys=client_entities
extern "C" s32 SqFormatAndRegisterStr(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    const char* psz = sObj->m_szValue;
    if (psz)
        ValidateStr_w7(psz);
    char buf[0x104];
    FormatStr_w7(buf, sizeof(buf), g_szFmtW7, psz);
    RegisterStr_w7(buf, psz, 0);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x140846300 symbol=SqHudSysGetFormattedStr status=cleaned name=SqHudSysGetFormattedStr subsys=client_entities
extern "C" s32 SqHudSysGetFormattedStr(SQVMW7* vm)
{
    const char* s = reinterpret_cast<const char*(*)(IVFuncObjW7*)>(g_pHudSysW7->vftable[0x450 / 8])(g_pHudSysW7);
    const char* out;
    if (!s)
        out = g_szEmptyW7;
    else
    {
        FormatStr_w7(g_szBufW7, sizeof(g_szBufW7), g_szFmtShortW7, s);
        out = g_szBufW7;
    }
    sq_pushstring_w7(vm, out, -1);
    return SqEpilogue(vm, 1);
}
} // namespace Sec_w7_client_sq_natives_5

// ===========================================================================
namespace Sec_w7_client_sq_natives_6
{
// Client Squirrel native bindings (batch 6).

namespace Inner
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

struct CStringObjW7
{
    u8   pad0[0x40];
    char m_szValue[1];
};

struct IVFuncObjW7
{
    void** vftable;
};

struct CEntInfoW7
{
    void* m_pEntity;
    u32   m_SerialNumber;
    s32   m_Pad;
    void* m_pPrev;
    void* m_pNext;
};

struct CEntWith38W7
{
    u8  pad0[0x38];
    s32 m_iEntIndex;
    u8  pad_3c[0x54];
    u8  m_bFlag90;
};

struct CSlotRecW7
{
    u8  pad0[0x8];
    u8  m_bValid;
    u8  pad_9[0x7];
    // wait: r10+0x15 = valid byte, r8 = r10+8, r8+0xc = target byte
};

struct CSlotItem16W7
{
    u8 pad0[0x8];
    u8 m_pad8[0x5];
    u8 m_bActive;
    u8 m_padE[2];
};

struct CFloat2W7
{
    float x;
    float y;
};

struct CFloat3W7
{
    float x;
    float y;
    float z;
};

struct CEntry40W7
{
    u8    m_bId;
    u8    pad1[0xb];
    CFloat2W7 m_a;
    float m_az;
    CFloat2W7 m_b;
    float m_bz;
    CFloat2W7 m_c;
    float m_cz;
};

struct CItemB4W7
{
    s32 m_nValue;
    u8  pad4[0xb0];
};

struct CTable36W7
{
    s32 m_nId;
    u8  pad4[0x20];
};

struct CStateObj40W7
{
    u8 pad0[0x19];
    u8 m_bFlag;
};

struct CGlobalEntryW7
{
    s32   m_nType;
    s32   m_nArg0;
    s32   m_nPad8;
    s32   m_nArg1;
    u8    pad_10[0xc];
};

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void sq_pushbool_w7(SQVMW7* vm, bool bVal);
extern void sq_pushstring_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern bool sq_getentity_w7(SQVMW7* vm, void** ppEnt);
extern void PushEnt_w7(SQVMW7* vm, void* pEnt);
extern double GetDoubleVal_w7();
extern const char* LookupByIdx_w7(s32 idx);
extern bool IsValidStr_w7(const char* pszStr);
extern s32 FormatStr_w7(char* pBuf, s32 size, const char* fmt, ...);
extern void GetSlotIntOut_w7(s32 zero, s32* pOut);
extern CEntry40W7* GetEntry40_w7(s32 one);
extern s32 GetEntIntArg_w7(const char* pszStr, s32 four);
extern s32 LookupHash_w7(s32 val);
extern s32 LookupPair_w7(const char* sA, const char* sB);
extern s32 GetKeyIdx0_w7(s32 zero);
extern void PreSetByte_w7(s32 idx);
extern void PostSetByte_w7(s32 idx);
extern bool GetSlotBit_w7(s32 two, u16* pOut);
extern float GetFloatByIdx_w7(s32 idx);
extern s32 GetIdx22cc0_w7();
extern s32 GetEntProp3cc380_w7(u8* pSub);
extern s32 GetEntProp3cc350_w7(u8* pSub);
extern void EntAction690120_w7(void* pEnt, float a, bool b, s32 c, float d);
extern float GetScaleByIdx_w7(s32 idx);
extern void Call6ec070_w7(s32 a, const char* s1, const char* s2, float f1, float f2, const char* s3);

extern u32 g_hLocalPlayerW7;
extern CEntInfoW7 g_EntityListW7[];
extern void* g_pTableW7;
extern const char g_szEmptyW7[];
extern IVFuncObjW7* g_pClientSysW7;
extern IVFuncObjW7* g_pHudSysW7;
extern IVFuncObjW7* g_pSubSysW7;
extern IVFuncObjW7 g_ScreenObjW7;
extern IVFuncObjW7* g_pKeyMgrW7;
extern const char g_szFmtCmdW7[];
extern u64 g_BitSetW7[];
extern s32 g_nArr3W7[3];
extern CSlotItem16W7 g_Slots16W7[32];
extern CGlobalEntryW7 g_GlobalEntriesW7[4];
extern u8 g_bByteTableW7[];
extern CTable36W7 g_Table36W7[];
extern s32 g_nSelectedIdxW7;
extern CItemB4W7 g_ItemsB4W7[];
extern CFloat3W7 g_Vec3GlobalAW7;
extern CFloat3W7 g_Vec3GlobalBW7;
extern CFloat2W7 g_Vec2GlobalW7;
extern CFloat2W7 g_Vec2ArrayW7[];
extern s32 g_nScaleIdxW7;
extern CStateObj40W7 g_StateObjsW7[];
extern const char g_szFmtKeyW7[];
extern void (*g_pfnLockW7)(void* p);
extern void (*g_pfnUnlockW7)(void* p);
extern u8 g_LockObjW7[];
extern u32 g_BitMaskW7[];

inline s32 SqEpilogue(SQVMW7* vm, s32 ret)
{
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

inline void sq_push_obj(SQVMW7* vm, const SQObjectW7& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectW7* dst = &vm->_stack[top];
    if (dst->_type & 0x8000000u)
    {
        SQRefCountedW7* ref = static_cast<SQRefCountedW7*>(dst->_pPtr);
        *dst = obj;
        if (--ref->_uiRef == 0)
            reinterpret_cast<void(*)(SQRefCountedW7*)>(ref->vftable[1])(ref);
    }
    else
    {
        *dst = obj;
    }
}

inline void sq_pushfloat_inline(SQVMW7* vm, float val)
{
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = val;
    sq_push_obj(vm, obj);
}

inline void sq_pushint_inline(SQVMW7* vm, s32 val)
{
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = val;
    sq_push_obj(vm, obj);
}

inline void sq_pushvec3_inline(SQVMW7* vm, float x, float y, float z)
{
    SQObjectW7 obj;
    obj._type = 0x40000u;
    *reinterpret_cast<float*>(&obj._flags) = x;
    *reinterpret_cast<float*>(&obj._pPtr) = y;
    *(reinterpret_cast<float*>(&obj._pPtr) + 1) = z;
    sq_push_obj(vm, obj);
}

inline s32 sq_getint_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000002u)
        return o->_nInteger;
    return static_cast<s32>(o->_flFloat);
}

inline void* ResolveHandleExt(u32 idx)
{
    if (idx == 0xffffffu)
        return nullptr;
    u32 h = (idx & 0x3fffu) | ((idx << 2) & 0xffff0000u);
    CEntInfoW7* info = &g_EntityListW7[static_cast<u16>(h)];
    if (info->m_SerialNumber == (h >> 16))
        return info->m_pEntity;
    return nullptr;
}

}
using namespace Inner; // namespace

// @decomp va=0x1407ac9b0 symbol=SqPushDoubleAsFloat status=cleaned name=SqPushDoubleAsFloat subsys=client_entities
extern "C" s32 SqPushDoubleAsFloat(SQVMW7* vm)
{
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = static_cast<float>(GetDoubleVal_w7());
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407ac5b0 symbol=SqExecFormattedCmd status=cleaned name=SqExecFormattedCmd subsys=client_entities
extern "C" s32 SqExecFormattedCmd(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    if (IsValidStr_w7(sObj->m_szValue))
    {
        char buf[0x80];
        FormatStr_w7(buf, sizeof(buf), g_szFmtCmdW7, sObj->m_szValue);
        reinterpret_cast<void(*)(IVFuncObjW7*, const char*)>(g_pClientSysW7->vftable[0xb8 / 8])(g_pClientSysW7, buf);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407ad1d0 symbol=SqPushSlotIntOut status=cleaned name=SqPushSlotIntOut subsys=client_entities
extern "C" s32 SqPushSlotIntOut(SQVMW7* vm)
{
    s32 val;
    GetSlotIntOut_w7(0, &val);
    sq_pushint_inline(vm, val);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407ad130 symbol=SqPushSlotLookupHash status=cleaned name=SqPushSlotLookupHash subsys=client_entities
extern "C" s32 SqPushSlotLookupHash(SQVMW7* vm)
{
    s32 val;
    GetSlotIntOut_w7(0, &val);
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = LookupHash_w7(val);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407af300 symbol=SqPushScreenFloat250 status=cleaned name=SqPushScreenFloat250 subsys=client_entities
extern "C" s32 SqPushScreenFloat250(SQVMW7* vm)
{
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = reinterpret_cast<float(*)(IVFuncObjW7*)>(g_ScreenObjW7.vftable[0x250 / 8])(&g_ScreenObjW7);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407b0240 symbol=SqCall6ec070 status=cleaned name=SqCall6ec070 subsys=client_entities
extern "C" s32 SqCall6ec070(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    float f2 = (sb[5]._type == 0x5000004u) ? sb[5]._flFloat : static_cast<float>(sb[5]._nInteger);
    float f1 = (sb[4]._type == 0x5000004u) ? sb[4]._flFloat : static_cast<float>(sb[4]._nInteger);
    s32 a = (sb[1]._type == 0x5000002u) ? sb[1]._nInteger : static_cast<s32>(sb[1]._flFloat);
    CStringObjW7* s1 = static_cast<CStringObjW7*>(sb[2]._pPtr);
    CStringObjW7* s2 = static_cast<CStringObjW7*>(sb[3]._pPtr);
    CStringObjW7* s3 = static_cast<CStringObjW7*>(sb[6]._pPtr);
    Call6ec070_w7(a, s1->m_szValue, s2->m_szValue, f1, f2, s3->m_szValue);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407ae590 symbol=SqPushFloatByIdx status=cleaned name=SqPushFloatByIdx subsys=client_entities
extern "C" s32 SqPushFloatByIdx(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = GetFloatByIdx_w7(idx);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407af650 symbol=SqPushVec3GlobalA status=cleaned name=SqPushVec3GlobalA subsys=client_entities
extern "C" s32 SqPushVec3GlobalA(SQVMW7* vm)
{
    sq_pushvec3_inline(vm, g_Vec3GlobalAW7.x, g_Vec3GlobalAW7.y, g_Vec3GlobalAW7.z);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408f8670 symbol=SqPushVec3GlobalB status=cleaned name=SqPushVec3GlobalB subsys=client_entities
extern "C" s32 SqPushVec3GlobalB(SQVMW7* vm)
{
    sq_pushvec3_inline(vm, g_Vec3GlobalBW7.x, g_Vec3GlobalBW7.y, g_Vec3GlobalBW7.z);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1406b0790 symbol=SqPushEntProp3cc380 status=cleaned name=SqPushEntProp3cc380 subsys=client_entities
extern "C" s32 SqPushEntProp3cc380(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = GetEntProp3cc380_w7(static_cast<u8*>(pEnt) + 0x10);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1406b0b20 symbol=SqPushEntProp3cc350 status=cleaned name=SqPushEntProp3cc350 subsys=client_entities
extern "C" s32 SqPushEntProp3cc350(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = GetEntProp3cc350_w7(static_cast<u8*>(pEnt) + 0x10);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}
} // namespace Sec_w7_client_sq_natives_6
