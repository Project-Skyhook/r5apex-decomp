#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine GameUI / HUD Element Helpers & Squirrel VM Script Bindings
// ---------------------------------------------------------------------------

struct IVGuiPanelHud2
{
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0;
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0;
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0;
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0;
    virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0; virtual void vf2c0() = 0;
    virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0;
    virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0;
    virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0;
    virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0;
    virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0;
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0;
    virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0;
    virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0;
    virtual void SetMouseInputEnabled(bool bState) = 0; // +0x470
};

struct HudSortElem2
{
    u8    m_pad00[0x20];
    float m_flScore; // +0x20
};

struct SoundRingSlot2
{
    u8  m_pad00[0x4828];
    int m_nTick;   // +0x4828
    int m_pad482c;
    int m_nActive; // +0x4830
    u8  m_pad4834[0x1af50 - 0x4834];
}; // sizeof == 0x1af50

struct SoundRingState2
{
    int            m_nHead;
    SoundRingSlot2 m_Slots[8];
};

struct EntHandleEntryHud2
{
    u8* m_pEntity; // +0x00
    u32 m_nSerial; // +0x08
    u32 m_pad0c;
    u64 m_q10;
    u64 m_q18;
};

struct ITitanOwnerEntHud2
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0;
    virtual u8* GetTitanData550() = 0; // +0x550
};

struct GlobalVarsHud2
{
    u8    m_pad00[0x10];
    float m_flCurTime; // +0x10
};

struct TitanCockpit2
{
    u8  m_pad00[0x43c];
    u32 m_hOwnerEnt; // +0x43c
};

struct SQRefCountedHud2
{
    virtual void vf00() = 0;
    virtual void Release() = 0; // +0x08
    u32 m_uiRef;                // +0x08
};

struct SQStringHud2
{
    u8   m_pad00[0x40];
    char m_szVal[1]; // +0x40
};

struct SQObjectHud2
{
    union
    {
        u64 m_qTypeAndPad;
        struct
        {
            u32 m_nType; // +0x00
            u32 m_nPad;  // +0x04
        };
    };
    union
    {
        s64               m_nInteger;
        int               m_nInt;
        float             m_flFloat;
        SQStringHud2*     m_pString;
        SQRefCountedHud2* m_pRefCounted;
    }; // +0x08
};

struct ScriptVariantHud2
{
    void* m_pValue;      // +0x00
    u32   m_nPad08;      // +0x08
    u8    m_bFree : 1;   // +0x0c bit 0
    u8    m_bOwned : 1;  // +0x0c bit 1
    u8    m_nFlagPad : 6;
    u8    m_nPad0d;      // +0x0d
    u16   m_nType;       // +0x0e
};

struct SQSharedStateHud2
{
    u8    m_pad00[0x4050];
    u8    m_RefTable[0x3d8]; // +0x4050
    void* m_pErrorCtx;       // +0x4428
    u8    m_pad4430[0x08];
    int   m_nErrorFlag;      // +0x4438
};

struct HSQUIRRELVM_Hud2
{
    u8                 m_pad00[0x54];
    int                m_nStackBase; // +0x54
    SQObjectHud2*      m_pStackBase; // +0x58
    SQSharedStateHud2* m_pShared;    // +0x60
    u8                 m_pad68[0x10];
    u32                m_nTop;       // +0x78
    u8                 m_pad7c[0x0c];
    SQObjectHud2*      m_pStack;     // +0x88
};

extern void*           g_pMilesHandle2;
extern void*           g_pSoundEvent2;
extern bool            g_bSoundPollFlag2;
extern SoundRingState2 g_SoundRingState2;
extern EntHandleEntryHud2 g_EntHandleListHud2[];
extern GlobalVarsHud2* g_pGlobalsHud2;
extern int             g_nHudFlagCount2;
extern bool            g_bHudFlags2[64];

extern "C" __declspec(dllimport) void __stdcall MilesQueueEventRun(void* hQueue, const char* pszCmd);
extern "C" __declspec(dllimport) int  __stdcall MilesServiceDrivers();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

extern void  Hud_Sub9524D0();
extern void  Panel_BaseApplyScheme2(void* self);
extern void  Hud_ColorLerp97AEB0(void* a, void* b, void* c, float d, float e);
extern void  Hud_ColorLerp97B140(void* a, void* b, void* c, float d, float e);
extern void  TitanCockpit_BaseV101(void* self);
extern void  Hud_ScriptErr2(const char* pszFmt, ...);

extern void  Script_ThrowVMErrorHud2(void* pCtx, HSQUIRRELVM_Hud2* vm);
extern bool  sq_getentity_hud2(HSQUIRRELVM_Hud2* vm, void** ppEnt);
extern void  sq_pushbool_hud2(HSQUIRRELVM_Hud2* vm, bool bVal);
extern void  sq_pushbool_u32_hud2(HSQUIRRELVM_Hud2* vm, u32 bVal);
extern void  sq_pushstring_hud2(HSQUIRRELVM_Hud2* vm, const char* psz, int nLen);
extern void  Script_PushEntityHud2(HSQUIRRELVM_Hud2* vm, void* pEnt);
extern void  Script_PushVariantHud2(HSQUIRRELVM_Hud2* vm, ScriptVariantHud2* pVar);
extern void  Script_ReleaseRefTableEntryHud2(void* pRefTable, void* pObj);
extern void  HudOperatorDelete2(void* pMem, u64 nSize);

// Bound HUD / RUI backend functions
extern int   HudBind_IntObj(SQObjectHud2* pObj);
extern float HudBind_FloatObj(SQObjectHud2* pObj);
extern void  HudBind_VoidObjInt(SQObjectHud2* pObj, int nVal);
extern void  HudBind_VoidObjFloat(SQObjectHud2* pObj, float flVal);
extern void  HudBind_VoidObjFloatFloat(SQObjectHud2* pObj, float f1, float f2);
extern void  HudBind_VoidObjObj(SQObjectHud2* pObj1, SQObjectHud2* pObj2);
extern void  HudBind_VoidObjStr(SQObjectHud2* pObj, const char* psz);
extern void  HudBind_VoidObjStrStr(SQObjectHud2* pObj, const char* s1, const char* s2);
extern void  HudBind_VoidObjBool(SQObjectHud2* pObj, bool bVal);
extern bool  HudBind_BoolObj(SQObjectHud2* pObj);
extern bool  HudBind_BoolObjStr(SQObjectHud2* pObj, const char* psz);
extern void* HudBind_EntObj(SQObjectHud2* pObj);
extern void* HudBind_EntObjStr(SQObjectHud2* pObj, const char* psz);
extern const char* HudBind_StrObj(SQObjectHud2* pObj);
extern void  HudBind_VoidObjStrFloat3(SQObjectHud2* pObj, const char* psz, float a, float b, float c);
extern void  HudBind_VoidObjStrIntVec(SQObjectHud2* pObj, const char* psz, int a, void* pVec);
extern int   HudBind_EntVM(void* pEnt, HSQUIRRELVM_Hud2* vm);
extern int   HudBind_VMOnly(HSQUIRRELVM_Hud2* vm);
extern int   HudBind_VMInt(HSQUIRRELVM_Hud2* vm, int nVal);
extern int   HudBind_VM2Bools(HSQUIRRELVM_Hud2* vm, HSQUIRRELVM_Hud2* vm2, bool b1, bool b2);
extern void  HudBind_VoidNoArg();
extern void  HudBind_VoidStr(HSQUIRRELVM_Hud2* vm, const char* psz);
extern float HudBind_FloatInt(int nVal);
extern ScriptVariantHud2* HudBind_VariantNoArg(ScriptVariantHud2* pOut);
extern ScriptVariantHud2* HudBind_VariantEnt(void* pEnt, ScriptVariantHud2* pOut);
extern bool  HudBind_BoolEnt(void* pEnt);
extern bool  HudBind_BoolEntStr(void* pEnt, const char* psz);
extern void* HudBind_EntEnt(void* pEnt);
extern void* HudBind_EntEntStr(void* pEnt, const char* psz);
extern void* HudBind_EntEntInt(void* pEnt, int nVal);
extern const char* HudBind_StrEnt_140987670(void* pEnt);
extern const char* AgW4b_Script_HudElem_ListGetSelectedKey(void* pEnt);
extern int   HudBind_IntEnt(void* pEnt);
extern float HudBind_FloatEnt(void* pEnt);
extern void  HudBind_VoidEnt(void* pEnt);
extern void  HudBind_VoidEntInt(void* pEnt, int nVal);
extern void  HudBind_VoidEntIntInt(void* pEnt, int a, int b);
extern void  HudBind_VoidEntFloat(void* pEnt, float flVal);
extern void  HudBind_VoidEntFloatInt(void* pEnt, float flVal, int nVal);
extern void  HudBind_VoidEntStr(void* pEnt, const char* psz);
extern void  HudBind_VoidEntStrBool(void* pEnt, const char* psz, bool bVal);
extern void  HudBind_VoidEntBool(void* pEnt, bool bVal);
extern void  HudBind_VoidEntStrF3IF(void* pEnt, const char* psz, float f1, float f2, float f3, int nVal, float f4);

// ---------------------------------------------------------------------------
// Inline Squirrel VM Helpers
// ---------------------------------------------------------------------------

static __forceinline int SQObj_ToInt2(const SQObjectHud2* pObj)
{
    return (pObj->m_nType == 0x05000002u) ? pObj->m_nInt : (int)pObj->m_flFloat;
}

static __forceinline float SQObj_ToFloat2(const SQObjectHud2* pObj)
{
    return (pObj->m_nType == 0x05000004u) ? pObj->m_flFloat : (float)pObj->m_nInt;
}

static __forceinline void SQVM_PushObj2(HSQUIRRELVM_Hud2* vm, SQObjectHud2 obj)
{
    u32 nTop = vm->m_nTop;
    vm->m_nTop = nTop + 1;
    SQObjectHud2* pSlot = &vm->m_pStack[nTop];
    if (pSlot->m_nType & 0x08000000u)
    {
        SQRefCountedHud2* pRef = pSlot->m_pRefCounted;
        *pSlot = obj;
        if (--pRef->m_uiRef == 0)
            pRef->Release();
    }
    else
    {
        *pSlot = obj;
    }
}

static __forceinline int HudVM_CheckErrorRet0(HSQUIRRELVM_Hud2* vm)
{
    SQSharedStateHud2* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag == 0)
        return 0;
    Script_ThrowVMErrorHud2(pShared->m_pErrorCtx, vm);
    return -1;
}

static __forceinline int HudVM_CheckErrorRet1(HSQUIRRELVM_Hud2* vm)
{
    SQSharedStateHud2* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag == 0)
        return 1;
    Script_ThrowVMErrorHud2(pShared->m_pErrorCtx, vm);
    return -1;
}

static __forceinline int HudVM_IntObjThunk(HSQUIRRELVM_Hud2* vm, int (*pfn)(SQObjectHud2*))
{
    SQObjectHud2 retObj;
    retObj.m_qTypeAndPad = 0x05000002ull;
    retObj.m_nInteger = 0;
    SQObjectHud2 arg = vm->m_pStackBase[1];
    retObj.m_nInt = pfn(arg.m_nType == 0x01000001u ? nullptr : &arg);
    SQVM_PushObj2(vm, retObj);
    return HudVM_CheckErrorRet1(vm);
}

static __forceinline int HudVM_FloatObjThunk(HSQUIRRELVM_Hud2* vm, float (*pfn)(SQObjectHud2*))
{
    SQObjectHud2 retObj;
    retObj.m_qTypeAndPad = 0x05000004ull;
    retObj.m_nInteger = 0;
    SQObjectHud2 arg = vm->m_pStackBase[1];
    retObj.m_flFloat = pfn(arg.m_nType == 0x01000001u ? nullptr : &arg);
    SQVM_PushObj2(vm, retObj);
    return HudVM_CheckErrorRet1(vm);
}

static __forceinline int HudVM_VoidObjIntThunk(HSQUIRRELVM_Hud2* vm, void (*pfn)(SQObjectHud2*, int))
{
    SQObjectHud2* pBase = vm->m_pStackBase;
    int nVal = SQObj_ToInt2(&pBase[2]);
    SQObjectHud2 arg = pBase[1];
    pfn(arg.m_nType == 0x01000001u ? nullptr : &arg, nVal);
    return HudVM_CheckErrorRet0(vm);
}

static __forceinline int HudVM_VoidObjFloatThunk(HSQUIRRELVM_Hud2* vm, void (*pfn)(SQObjectHud2*, float))
{
    SQObjectHud2* pBase = vm->m_pStackBase;
    float flVal = SQObj_ToFloat2(&pBase[2]);
    SQObjectHud2 arg = pBase[1];
    pfn(arg.m_nType == 0x01000001u ? nullptr : &arg, flVal);
    return HudVM_CheckErrorRet0(vm);
}

static __forceinline int HudVM_VoidObjObjThunk(HSQUIRRELVM_Hud2* vm, void (*pfn)(SQObjectHud2*, SQObjectHud2*))
{
    SQObjectHud2* pBase = vm->m_pStackBase;
    SQObjectHud2 a = pBase[1];
    SQObjectHud2 b = pBase[2];
    pfn(a.m_nType == 0x01000001u ? nullptr : &a, b.m_nType == 0x01000001u ? nullptr : &b);
    return HudVM_CheckErrorRet0(vm);
}

static __forceinline int HudVM_VoidObjStrThunk(HSQUIRRELVM_Hud2* vm, void (*pfn)(SQObjectHud2*, const char*))
{
    SQObjectHud2* pBase = vm->m_pStackBase;
    SQObjectHud2 arg = pBase[1];
    const char* psz = pBase[2].m_pString->m_szVal;
    pfn(arg.m_nType == 0x01000001u ? nullptr : &arg, psz);
    return HudVM_CheckErrorRet0(vm);
}

static __forceinline int HudVM_BoolObjThunk(HSQUIRRELVM_Hud2* vm, bool (*pfn)(SQObjectHud2*))
{
    SQObjectHud2 arg = vm->m_pStackBase[1];
    bool bVal = pfn(arg.m_nType == 0x01000001u ? nullptr : &arg);
    sq_pushbool_hud2(vm, bVal);
    return HudVM_CheckErrorRet1(vm);
}

static __forceinline int HudVM_StrObjThunk(HSQUIRRELVM_Hud2* vm, const char* (*pfn)(SQObjectHud2*))
{
    SQObjectHud2 arg = vm->m_pStackBase[1];
    const char* psz = pfn(arg.m_nType == 0x01000001u ? nullptr : &arg);
    sq_pushstring_hud2(vm, psz, -1);
    return HudVM_CheckErrorRet1(vm);
}

static __forceinline int HudVM_EntVMThunk(HSQUIRRELVM_Hud2* vm, int (*pfn)(void*, HSQUIRRELVM_Hud2*))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    int nRet = pfn(pEnt, vm);
    SQSharedStateHud2* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag != 0)
    {
        Script_ThrowVMErrorHud2(pShared->m_pErrorCtx, vm);
        return -1;
    }
    return nRet;
}

static __forceinline int HudVM_VMOnlyThunk(HSQUIRRELVM_Hud2* vm, int (*pfn)(HSQUIRRELVM_Hud2*))
{
    int nRet = pfn(vm);
    SQSharedStateHud2* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag != 0)
    {
        Script_ThrowVMErrorHud2(pShared->m_pErrorCtx, vm);
        return -1;
    }
    return nRet;
}

static __forceinline int HudVM_VMIntThunk(HSQUIRRELVM_Hud2* vm, int nVal, int (*pfn)(HSQUIRRELVM_Hud2*, int))
{
    int nRet = pfn(vm, nVal);
    SQSharedStateHud2* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag != 0)
    {
        Script_ThrowVMErrorHud2(pShared->m_pErrorCtx, vm);
        return -1;
    }
    return nRet;
}

static __forceinline int HudVM_BoolEntThunk(HSQUIRRELVM_Hud2* vm, bool (*pfn)(void*))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    bool bVal = pfn(pEnt);
    sq_pushbool_hud2(vm, bVal);
    return HudVM_CheckErrorRet1(vm);
}

static __forceinline int HudVM_EntEntThunk(HSQUIRRELVM_Hud2* vm, void* (*pfn)(void*))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    void* pRet = pfn(pEnt);
    Script_PushEntityHud2(vm, pRet);
    return HudVM_CheckErrorRet1(vm);
}

static __forceinline int HudVM_VoidEntThunk(HSQUIRRELVM_Hud2* vm, void (*pfn)(void*))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    pfn(pEnt);
    return HudVM_CheckErrorRet0(vm);
}

static __forceinline int HudVM_VoidEntIntThunk(HSQUIRRELVM_Hud2* vm, void (*pfn)(void*, int))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    int nVal = SQObj_ToInt2(&vm->m_pStackBase[1]);
    pfn(pEnt, nVal);
    return HudVM_CheckErrorRet0(vm);
}

static __forceinline int HudVM_VoidEntStrThunk(HSQUIRRELVM_Hud2* vm, void (*pfn)(void*, const char*))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    pfn(pEnt, vm->m_pStackBase[1].m_pString->m_szVal);
    return HudVM_CheckErrorRet0(vm);
}

static __forceinline int HudVM_VoidEntBoolThunk(HSQUIRRELVM_Hud2* vm, void (*pfn)(void*, bool))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    pfn(pEnt, vm->m_pStackBase[1].m_nInt != 0);
    return HudVM_CheckErrorRet0(vm);
}

static __forceinline int HudVM_StrEntThunk2(HSQUIRRELVM_Hud2* vm, const char* (*pfn)(void*))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    const char* psz = pfn(pEnt);
    int nRet = -1;
    sq_pushstring_hud2(vm, psz, nRet);
    SQSharedStateHud2* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag == 0)
        nRet = 1;
    else
        Script_ThrowVMErrorHud2(pShared->m_pErrorCtx, vm);
    return nRet;
}

static __forceinline int HudVM_VariantEntThunk2(HSQUIRRELVM_Hud2* vm, ScriptVariantHud2* (*pfn)(void*, ScriptVariantHud2*))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    ScriptVariantHud2 tmp;
    ScriptVariantHud2 var = *pfn(pEnt, &tmp);
    Script_PushVariantHud2(vm, &var);
    if (var.m_nType == 0x23)
    {
        void* pVal = var.m_pValue;
        if (pVal && var.m_bOwned)
        {
            if (*(u32*)pVal & 0x08000000u)
                Script_ReleaseRefTableEntryHud2(vm->m_pShared->m_RefTable, pVal);
            if (var.m_bFree)
                HudOperatorDelete2(pVal, 8);
        }
    }
    return HudVM_CheckErrorRet1(vm);
}

static __forceinline int HudVM_VoidEntFloatIntThunk(HSQUIRRELVM_Hud2* vm, void (*pfn)(void*, float, int))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    SQObjectHud2* pBase = vm->m_pStackBase;
    int nVal = SQObj_ToInt2(&pBase[2]);
    float flVal = SQObj_ToFloat2(&pBase[1]);
    pfn(pEnt, flVal, nVal);
    return HudVM_CheckErrorRet0(vm);
}

static __forceinline int HudVM_VoidEntIntIntThunk(HSQUIRRELVM_Hud2* vm, void (*pfn)(void*, int, int))
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    SQObjectHud2* pBase = vm->m_pStackBase;
    int b = SQObj_ToInt2(&pBase[2]);
    int a = SQObj_ToInt2(&pBase[1]);
    pfn(pEnt, a, b);
    return HudVM_CheckErrorRet0(vm);
}

struct SoundHashEntry32
{
    u64 m_q00;     // +0x00
    u64 m_nHandle; // +0x08
    u64 m_q10;     // +0x10
    u16 m_w18;     // +0x18
    u16 m_nNext;   // +0x1a
    u16 m_w1c;     // +0x1c
    u8  m_nFlagsE; // +0x1e
    u8  m_nFlagsF; // +0x1f
}; // sizeof == 32

struct SoundGlobalState2
{
    u8               m_pad00[0x2a380];
    SoundHashEntry32 m_Entries[1536];  // +0x2a380
    u8               m_pad36380[0x2c];
    u16              m_Buckets[2048];  // +0x363ac
};

struct SoundEventEntry48
{
    u32 m_nNext;   // +0x00
    u32 m_pad04;   // +0x04
    u64 m_nHash;   // +0x08
    u8  m_pad10[0x20];
}; // sizeof == 48 (0x30)

extern SoundGlobalState2 g_SoundGlobalState2;
extern SoundHashEntry32  g_SoundEntriesSep2[];
extern u16               g_SoundBucketsSep2[2048];
extern void*             g_pSoundMilesObj2;
extern u64               g_nActiveSoundHandle2;
extern int               g_nSoundMode2;
extern int               g_nSoundModeB2;
extern SoundEventEntry48* g_pSoundEventTable2;
extern u32               g_SoundEventBuckets2[4096];
extern int               g_nUiState2;
extern int               g_nUiSeed2;
extern int               g_nUiCopy2;
extern int               g_nUiXor2;
extern int               g_nKeyA2;
extern int               g_nKeyB2;
extern u64               g_qUiZero2;

extern __declspec(dllimport) void __stdcall MilesQueue_StopHandle2(void* pObj, u64 hSound);
extern __declspec(dllimport) void __stdcall MilesQueue_SendCmd2(void* pObj, const char* pszCmd);

extern void  sq_tostring_hud2(HSQUIRRELVM_Hud2* vm, SQObjectHud2* pSrc, SQObjectHud2* pDst);
extern void  sq_throwerror_fmt2(HSQUIRRELVM_Hud2* vm, const char* pszFmt, const char* pszExpected, const char* pszGot);
extern void  Sound_StopAll2(const char* pszName);
extern void  Sound_Trigger2(int nMode);
extern void* Sound_TriggerRet2(int nMode);
extern void  Hud_PushSoundHandle2(const char* pszFunc, int nZero, HSQUIRRELVM_Hud2* vm, const char* pszName, void* hSnd);
extern bool  Hud_GetSoundHandleArg2(const char* pszFunc, HSQUIRRELVM_Hud2* vm, u64* pOut);

static __forceinline void SQ_GetStringArg2(HSQUIRRELVM_Hud2* vm, const char** pOut)
{
    SQObjectHud2* pArg = &vm->m_pStackBase[1];
    if (pArg->m_nType == 0x08000010u)
    {
        *pOut = pArg->m_pString->m_szVal;
    }
    else
    {
        SQObjectHud2 tmp;
        tmp.m_qTypeAndPad = 0x01000001ull;
        tmp.m_nInteger = 0;
        sq_tostring_hud2(vm, pArg, &tmp);
        sq_throwerror_fmt2(vm, "expected %s got %s", "string", tmp.m_pString->m_szVal);
        if (tmp.m_nType & 0x08000000u)
        {
            if (--tmp.m_pRefCounted->m_uiRef == 0)
                tmp.m_pRefCounted->Release();
        }
    }
}

extern "C" {

// ---------------------------------------------------------------------------
// Non-VM HUD / Sound Helpers
// ---------------------------------------------------------------------------

// @decomp va=0x14096e690 symbol=HudSort_CompareScoreDesc status=cleaned name=HudSort_CompareScoreDesc subsys=hud_and_rui
int HudSort_CompareScoreDesc(const HudSortElem2* a, const HudSortElem2* b)
{
    float fa = a->m_flScore;
    float fb = b->m_flScore;
    if (fa > fb)
        return -1;
    return (fb > fa) ? 1 : 0;
}

// @decomp va=0x14095b990 symbol=Sound_StopNowAndReset status=cleaned name=Sound_StopNowAndReset subsys=hud_and_rui
void Sound_StopNowAndReset()
{
    MilesQueueEventRun(g_pMilesHandle2, "STOPNOW");
    Hud_Sub9524D0();
}

// @decomp va=0x140979aa0 symbol=CMouseMovementCapturePanel_ApplyScheme status=cleaned name=CMouseMovementCapturePanel::vfunc_94 subsys=hud_and_rui
void CMouseMovementCapturePanel_ApplyScheme(IVGuiPanelHud2* self)
{
    Panel_BaseApplyScheme2(self);
    self->SetMouseInputEnabled(true);
}

// @decomp va=0x1409594d0 symbol=Sound_PollStatusAndSignal status=cleaned name=Sound_PollStatusAndSignal subsys=hud_and_rui
void Sound_PollStatusAndSignal()
{
    g_bSoundPollFlag2 = (MilesServiceDrivers() != 0);
    SetEvent(g_pSoundEvent2);
}

// @decomp va=0x14097ae80 symbol=Hud_LerpColorA_Default status=cleaned name=Hud_LerpColorA_Default subsys=hud_and_rui
void* Hud_LerpColorA_Default(void* a, void* b, void* c)
{
    Hud_ColorLerp97AEB0(a, b, c, 0.85f, 0.85f);
    return b;
}

// @decomp va=0x14097b110 symbol=Hud_LerpColorB_Default status=cleaned name=Hud_LerpColorB_Default subsys=hud_and_rui
void* Hud_LerpColorB_Default(void* a, void* b, void* c)
{
    Hud_ColorLerp97B140(a, b, c, 0.85f, 0.85f);
    return b;
}

// @decomp va=0x140990610 symbol=SoundRing_FindFreeSlot status=cleaned name=SoundRing_FindFreeSlot subsys=hud_and_rui
int SoundRing_FindFreeSlot(void* unused, int nTick)
{
    for (int i = 0; i < 8; ++i)
    {
        int idx = (g_SoundRingState2.m_nHead + i) % 8;
        SoundRingSlot2* pSlot = (SoundRingSlot2*)((u8*)&g_SoundRingState2 + (s64)idx * (s64)sizeof(SoundRingSlot2));
        if (pSlot->m_nTick <= nTick)
        {
            if (pSlot->m_nActive != 0)
                return idx;
            pSlot->m_nTick = 0;
        }
    }
    return -1;
}

// @decomp va=0x14096b750 symbol=C_Titan_Cockpit_GetElapsedTime status=cleaned name=C_Titan_Cockpit_GetElapsedTime subsys=hud_and_rui
float C_Titan_Cockpit_GetElapsedTime(TitanCockpit2* self)
{
    u32 h;
    _addcarry_u32(0, self->m_hOwnerEnt, 0, &h);
    if (h != 0xffffffffu)
    {
        EntHandleEntryHud2* pEntry = &g_EntHandleListHud2[(u16)h];
        if (pEntry->m_nSerial == (h >> 16))
        {
            ITitanOwnerEntHud2* pOwner = (ITitanOwnerEntHud2*)pEntry->m_pEntity;
            if (pOwner)
            {
                u8* pData = pOwner->GetTitanData550();
                return g_pGlobalsHud2->m_flCurTime - *(float*)(pData + 0x1bf4);
            }
        }
    }
    Hud_ScriptErr2("Cockpit has no owner.\n");
    return 0.0f;
}

// ---------------------------------------------------------------------------
// Family F01: 174B x 14 = 2,436B - IntObj thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F16: 176B x 2 = 352B - FloatObj thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F02: 125B x 9 = 1,125B - VoidObjInt thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F03: 75B x 15 = 1,125B - EntVM thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F04: 137B x 6 = 822B - VoidObjObj thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F05: 108B x 6 = 648B - BoolObj thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F06: 195B x 3 = 585B - VariantEnt thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F07: 94B x 6 = 564B - BoolEnt thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F08: 53B x 10 = 530B - VMOnly thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F09: 130B x 4 = 520B - VoidObjFloat thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F10: 80B x 6 = 480B - VoidEnt thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F11: 117B x 4 = 468B - VoidObjStr thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F13: 103B x 4 = 412B - VoidEntInt thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F14: 92B x 4 = 368B - VoidEntStr thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F15: 91B x 4 = 364B - VoidEntBool thunks
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family F23, F24, F25, F27, F32, F49-F53: Pair thunks
// ---------------------------------------------------------------------------

// @decomp va=0x1409beb30 symbol=HudSq_StrEnt_0x1409beb30 status=cleaned name=HudSq_StrEnt_0x1409beb30 subsys=hud_and_rui
int HudSq_StrEnt_0x1409beb30(HSQUIRRELVM_Hud2* vm) { return HudVM_StrEntThunk2(vm, HudBind_StrEnt_140987670); }

// @decomp va=0x1409bfb30 symbol=HudSq_StrEnt_0x1409bfb30 status=cleaned name=HudSq_StrEnt_0x1409bfb30 subsys=hud_and_rui
int HudSq_StrEnt_0x1409bfb30(HSQUIRRELVM_Hud2* vm) { return HudVM_StrEntThunk2(vm, AgW4b_Script_HudElem_ListGetSelectedKey); }

// ---------------------------------------------------------------------------
// Single-Instance Clean Squirrel Thunks
// ---------------------------------------------------------------------------

// @decomp va=0x1409bf790 symbol=HudSq_VoidEntStrF3IF status=cleaned name=HudSq_VoidEntStrF3IF subsys=hud_and_rui
int HudSq_VoidEntStrF3IF(HSQUIRRELVM_Hud2* vm)
{
    void* pEnt;
    if (!sq_getentity_hud2(vm, &pEnt))
        return -1;
    SQObjectHud2* pBase = vm->m_pStackBase;
    float f4 = SQObj_ToFloat2(&pBase[6]);
    int nVal = SQObj_ToInt2(&pBase[5]);
    float f3 = SQObj_ToFloat2(&pBase[4]);
    float f2 = SQObj_ToFloat2(&pBase[3]);
    float f1 = SQObj_ToFloat2(&pBase[2]);
    const char* psz = pBase[1].m_pString->m_szVal;
    HudBind_VoidEntStrF3IF(pEnt, psz, f1, f2, f3, nVal, f4);
    return HudVM_CheckErrorRet0(vm);
}

static __forceinline bool Hud_DoesSoundEventExistImpl(const char* psz)
{
    u8 ch = (u8)*psz;
    if (ch == '\0')
    {
        Hud_ScriptErr2("%s: Sound name was empty string!\n", "ScriptDoesAliasExist_Client");
        return false;
    }
    u64 hash = 0xcbf29ce484222325ull;
    do
    {
        if ((u8)(ch - 'A') <= 25u)
            ch += 0x20;
        else if (ch == '.')
            ch = '_';
        hash = (hash * 0x100000001b3ull) ^ (u64)ch;
        ++psz;
        ch = (u8)*psz;
    } while (ch != '\0');

    SoundEventEntry48* pTable = g_pSoundEventTable2;
    u32 idx = g_SoundEventBuckets2[hash & 0xfff];
    SoundEventEntry48* pEntry = &pTable[idx];
    while (pEntry->m_nHash != hash)
    {
        idx = pEntry->m_nNext;
        if (idx == 0)
            return false;
        pEntry = &pTable[idx];
    }
    return true;
}

// @decomp va=0x1409b6d60 symbol=HudSq_DoesSoundEventExist status=cleaned name=HudSq_DoesSoundEventExist subsys=hud_and_rui
int HudSq_DoesSoundEventExist(HSQUIRRELVM_Hud2* vm)
{
    bool bFound = Hud_DoesSoundEventExistImpl(vm->m_pStackBase[1].m_pString->m_szVal);
    sq_pushbool_u32_hud2(vm, bFound ? 1u : 0u);
    return HudVM_CheckErrorRet1(vm);
}

} // extern "C"
