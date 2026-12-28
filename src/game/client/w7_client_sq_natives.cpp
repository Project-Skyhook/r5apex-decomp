#include "tier0/platform.h"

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
extern void sq_pushbool_W7(SQVMClient* vm, u32 b);
extern void sq_pushinteger_W7(SQVMClient* vm, int v);
extern void sq_pushfloat_W7(SQVMClient* vm, float v);
extern void sq_pushstring_W7(SQVMClient* vm, const char* s, int len);
extern void sq_pushstring_w_W7(SQVMClient* vm, const void* s, int len);
extern void sq_pushvec_W7(SQVMClient* vm, const void* v);
extern void sq_throwerror_W7(void* pErr, SQVMClient* vm);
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
    sq_throwerror_W7(ss->_lasterror, vm);
    return -1;
}

static inline int FinishSqOne(SQVMClient* vm)
{
    SQSharedStateClient* ss = vm->_shared;
    if (ss->_hasError == 0)
    {
        return 1;
    }
    sq_throwerror_W7(ss->_lasterror, vm);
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
    sq_pushbool_W7(vm, g_pClientEngineB->GetMode78() == 3);
    return FinishSqOne(vm);
}

// @decomp va=0x1407aa580 symbol=SqIsLevelFlagClear status=cleaned name=SqIsLevelFlagClear subsys=client_entities
extern "C" DECOMP_NOINLINE int SqIsLevelFlagClear(SQVMClient* vm)
{
    CLevelInfoClient* pInfo = g_pClientEngineA->GetLevelInfo();
    bool bRes = (!pInfo || pInfo->m_bFlag1FE);
    sq_pushbool_W7(vm, bRes);
    return FinishSqOne(vm);
}

// @decomp va=0x140846110 symbol=SqIsLevelActiveAndValid status=cleaned name=SqIsLevelActiveAndValid subsys=client_entities
extern "C" DECOMP_NOINLINE int SqIsLevelActiveAndValid(SQVMClient* vm)
{
    CLevelInfoClient* pInfo = g_pClientEngineA->GetLevelInfo();
    bool bRes = (pInfo && pInfo->m_bFlag1FF && pInfo->m_bFlag1FE && pInfo->m_nState >= 1);
    sq_pushbool_W7(vm, bRes);
    return FinishSqOne(vm);
}

// @decomp va=0x1407b09f0 symbol=SqQueryFlags7E8And7F8 status=cleaned name=SqQueryFlags7E8And7F8 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlags7E8And7F8(SQVMClient* vm)
{
    bool bRes = (g_pClientEngineA->QueryFlag7E8() && g_pClientEngineA->QueryFlag7F8() == true);
    sq_pushbool_W7(vm, bRes);
    return FinishSqOne(vm);
}

// @decomp va=0x1407b0ac0 symbol=SqQueryFlags7E8AndNot7F8 status=cleaned name=SqQueryFlags7E8AndNot7F8 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlags7E8AndNot7F8(SQVMClient* vm)
{
    bool bRes = (g_pClientEngineA->QueryFlag7E8() && !g_pClientEngineA->QueryFlag7F8());
    sq_pushbool_W7(vm, bRes);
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
        sq_pushbool_W7(vm, *pVal);
        ret = 1;
    }
    SQSharedStateClient* ss = vm->_shared;
    if (ss->_hasError == 0)
    {
        return ret;
    }
    sq_throwerror_W7(ss->_lasterror, vm);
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
    sq_throwerror_W7(ss->_lasterror, vm);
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
    sq_throwerror_W7(ss->_lasterror, vm);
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
    sq_throwerror_W7(ss->_lasterror, vm);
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
    sq_throwerror_W7(ss->_lasterror, vm);
    return -1;
}
