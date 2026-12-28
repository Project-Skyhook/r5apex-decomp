#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client Squirrel script bindings (client_entities)
// ---------------------------------------------------------------------------

struct CSQStringCli
{
    u8 pad0[0x40];
    char m_szText[1];
};

struct CSQStackSlotCli
{
    u32 m_nType;      // +0x00
    float m_flVecX;   // +0x04
    union
    {
        s64 m_nInt64;
        int m_nInt;
        float m_flFloat;
        CSQStringCli* m_pString;
        void* m_pPtr;
        struct { float y, z; } m_VecYZ;
    };                // +0x08 (total 0x10 bytes)
};

struct CSQSharedStateCli
{
    u8 pad0[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8 pad4430[0x08];
    int m_nErrorFlag;      // +0x4438
};

struct CSQVMCli
{
    u8 pad0[0x54];
    int m_nStackBase;           // +0x54
    CSQStackSlotCli* m_pStack;  // +0x58
    CSQSharedStateCli* m_pShared; // +0x60
    u8 pad68[0x10];
    int m_nTop;                 // +0x78
};

struct CConVarIntCli
{
    u8 pad0[0x6c];
    int m_nValue; // +0x6c
};

struct CSQEntBaseCli
{
    void** vftable;
    u8 pad08[0x1a2c];
    int m_nIndex1A34; // +0x1a34
};

struct CEntPropTableEntry
{
    u8 pad0[0xf8c];
    int m_nMode; // +0xf8c
    u8 padF90[0xb38]; // total 0x1ac8
};

struct CEntDataSlotCli
{
    u8 pad0[0x28];
    int m_nVal28; // +0x28
};

class IEngineClientCli
{
public:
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
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0;
    virtual bool IsGamePausedOrDemo() = 0; // +0x798
};

struct CVtableObjCli
{
    void** vftable;
};

struct CSQArgTypeVec
{
    int* m_pData;      // +0x00
    s64 m_nAllocCount; // +0x08
    s64 m_nGrowSize;   // +0x10
    int m_nSize;       // +0x18
};

struct CSQFuncSig
{
    u8 pad0[0x3c];
    int m_nRetType;        // +0x3c
    CSQArgTypeVec m_Args;  // +0x40
};

// Globals
extern u8 g_ScriptCritSecCli[];
extern u8 g_ScriptTableCli[];
extern void (*g_pfnAcquireLockCli)(void*);
extern void (*g_pfnReleaseLockCli)(void*);
extern CConVarIntCli* g_pCvarCli_8f4790;
extern CConVarIntCli* g_pCvarCli_8f4980;
extern CConVarIntCli* g_pCvarCli_8f49d0;
extern IEngineClientCli* g_pEngineClientCli;
extern u8 g_EntityTypeDescCli[];
extern CEntPropTableEntry* g_pEntPropTableCli;
extern u8 g_bGameFlag_8f5180;
extern CVtableObjCli g_GlobalInputCli;
extern u8 g_GlobalStringBuf_8f56f0[];
extern u8 g_bTimerStartedCli;
extern u64 g_uTimerStartTicksCli;
extern CVtableObjCli g_CommandLineCli;
extern u8 g_bCommandLineInitCli;

// Extern functions
extern void SQ_RaiseVMError(void* pHandler, CSQVMCli* sqvm);
extern void sq_pushinteger(CSQVMCli* sqvm, int val);
extern void sq_pushbool(CSQVMCli* sqvm, int val);
extern void sq_pushstring(CSQVMCli* sqvm, const char* str, int len);
extern void sq_pushasset(CSQVMCli* sqvm, const char* str, int len);
extern void* sq_getentity(CSQVMCli* sqvm, CSQStackSlotCli* pSlot, void* pTypeDesc);

extern int SQ_Helper_8b5d00(CSQVMCli* sqvm, int mode);
extern int SQ_Helper_8b7b30(CSQVMCli* sqvm, int a, int b);
extern void SQ_Helper_8cbe90(CSQVMCli* sqvm, int val, bool bFlag);
extern int SQ_Helper_8ccfb0(CSQVMCli* sqvm, int val, bool bFlag);
extern CEntDataSlotCli* SQ_Helper_c474d0();
extern void SQ_Helper_8cad90(CSQVMCli* sqvm, void* pTable);
extern void SQ_Helper_8d5a40(const char* a, int b, const char* c, const char* d);
extern void SQ_Helper_90baa0();
extern void SQ_Helper_8b2800(const char* s);
extern bool SQ_Helper_8d4cf0(void* pEnt);
extern void SQ_Helper_8d4c20(const char* s);
extern void SQ_Helper_8d4b40(const char* s, bool b);
extern void SQ_Helper_8d4a60(const char* s, float f);
extern void SQ_Helper_8d4990(const char* s, int i);
extern void SQ_Helper_8d48b0(const char* s1, const char* s2);
extern bool SQ_Helper_8d4810(const char* s);
extern const char* SQ_Helper_8d4630(const char* s);
extern void SQ_Helper_c617e0(int a, int b);
extern bool SQ_Helper_8d44b0(const char* s1, const char* s2);
extern const char* SQ_Helper_8d43e0(const char* s, int idx);
extern bool SQ_Helper_8d4170(const char* s);
extern void SQ_Helper_47ed80(void* pBuf, const char* s);
extern const char** SQ_Helper_8b3a50(const char** pOut, const char* s1, const char* s2);
extern const char** SQ_Helper_8b3690(const char** pOut, const char* s1, const char* s2);
extern const char** SQ_Helper_8b3530(const char** pOut, const char* s1, const char* s2);
extern bool SQ_Helper_8ecd80(const char* s1, const char* s2);
extern const char** SQ_Helper_8b3880(const char** pOut, int idx);
extern void SQ_Error_8ddb70(const char* msg);
extern bool SQ_Helper_8d4f40();
extern bool SQ_Helper_8d4ec0();
extern bool SQ_Helper_8d4e40();
extern void SQ_ArgVec_EnsureCapacity(CSQArgTypeVec* vec, int count);
extern void SQ_ArgVec_Grow(CSQArgTypeVec* vec, s64 delta);

static __forceinline int SQ_CheckErrCli(CSQVMCli* sqvm, int ret)
{
    CSQSharedStateCli* ss = sqvm->m_pShared;
    if (!ss->m_nErrorFlag)
        return ret;
    SQ_RaiseVMError(ss->m_pErrorHandler, sqvm);
    return -1;
}

static __forceinline int SQ_CheckErrDyn(CSQVMCli* sqvm, int ret)
{
    CSQSharedStateCli* ss = sqvm->m_pShared;
    if (ss->m_nErrorFlag)
    {
        SQ_RaiseVMError(ss->m_pErrorHandler, sqvm);
        return -1;
    }
    return ret;
}

static __forceinline int SQ_SlotToInt(const CSQStackSlotCli* slot)
{
    if (slot->m_nType == 0x5000002)
        return slot->m_nInt;
    return (int)slot->m_flFloat;
}

static __forceinline float SQ_SlotToFloat(const CSQStackSlotCli* slot)
{
    if (slot->m_nType == 0x5000004)
        return slot->m_flFloat;
    return (float)slot->m_nInt;
}

extern "C" {

// ===========================================================================
// Client Squirrel Script Bindings
// ===========================================================================

// @decomp va=0x1408ed520 symbol=SQ_Client_8ed520 status=cleaned name=sub_1408ed520 subsys=client_entities
int SQ_Client_8ed520(CSQVMCli* sqvm)
{
    int r = SQ_Helper_8b5d00(sqvm, 0);
    return SQ_CheckErrDyn(sqvm, r);
}

// @decomp va=0x1408ed560 symbol=SQ_Client_8ed560 status=cleaned name=sub_1408ed560 subsys=client_entities
int SQ_Client_8ed560(CSQVMCli* sqvm)
{
    int r = SQ_Helper_8b5d00(sqvm, 2);
    return SQ_CheckErrDyn(sqvm, r);
}

// @decomp va=0x1408f3240 symbol=SQ_Client_8f3240 status=cleaned name=sub_1408f3240 subsys=client_entities
int SQ_Client_8f3240(CSQVMCli* sqvm)
{
    CEntDataSlotCli* pData = SQ_Helper_c474d0();
    int ret;
    if (!pData)
    {
        ret = -1;
    }
    else
    {
        sq_pushinteger(sqvm, pData->m_nVal28);
        ret = 1;
    }
    return SQ_CheckErrDyn(sqvm, ret);
}

// @decomp va=0x1408f4620 symbol=SQ_Client_8f4620 status=cleaned name=sub_1408f4620 subsys=client_entities
int SQ_Client_8f4620(CSQVMCli* sqvm)
{
    g_pfnAcquireLockCli(g_ScriptCritSecCli);
    SQ_Helper_8cad90(sqvm, g_ScriptTableCli);
    g_pfnReleaseLockCli(g_ScriptCritSecCli);
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f4690 symbol=SQ_Client_8f4690 status=cleaned name=sub_1408f4690 subsys=client_entities
int SQ_Client_8f4690(CSQVMCli* sqvm)
{
    CSQStackSlotCli* stack = sqvm->m_pStack;
    int idx = SQ_SlotToInt(&stack[2]);
    SQ_Helper_8d5a40(stack[1].m_pString->m_szText, idx, stack[3].m_pString->m_szText, stack[4].m_pString->m_szText);
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f4790 symbol=SQ_Client_8f4790 status=cleaned name=sub_1408f4790 subsys=client_entities
int SQ_Client_8f4790(CSQVMCli* sqvm)
{
    sq_pushbool(sqvm, g_pCvarCli_8f4790->m_nValue != 0);
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f47e0 symbol=SQ_Client_8f47e0 status=cleaned name=sub_1408f47e0 subsys=client_entities
int SQ_Client_8f47e0(CSQVMCli* sqvm)
{
    sq_pushbool(sqvm, g_pEngineClientCli->IsGamePausedOrDemo());
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f4980 symbol=SQ_Client_8f4980 status=cleaned name=sub_1408f4980 subsys=client_entities
int SQ_Client_8f4980(CSQVMCli* sqvm)
{
    sq_pushbool(sqvm, g_pCvarCli_8f4980->m_nValue != 0);
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f49d0 symbol=SQ_Client_8f49d0 status=cleaned name=sub_1408f49d0 subsys=client_entities
int SQ_Client_8f49d0(CSQVMCli* sqvm)
{
    sq_pushbool(sqvm, g_pCvarCli_8f49d0->m_nValue != 0);
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f4ad0 symbol=SQ_Client_8f4ad0 status=cleaned name=sub_1408f4ad0 subsys=client_entities
int SQ_Client_8f4ad0(CSQVMCli* sqvm)
{
    SQ_Helper_90baa0();
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f4b10 symbol=SQ_Client_8f4b10 status=cleaned name=sub_1408f4b10 subsys=client_entities
int SQ_Client_8f4b10(CSQVMCli* sqvm)
{
    SQ_Helper_8b2800(sqvm->m_pStack[1].m_pString->m_szText);
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f4c20 symbol=SQ_Client_8f4c20 status=cleaned name=sub_1408f4c20 subsys=client_entities
int SQ_Client_8f4c20(CSQVMCli* sqvm)
{
    CSQStackSlotCli slot = sqvm->m_pStack[1];
    void* pEnt = sq_getentity(sqvm, &slot, g_EntityTypeDescCli);
    sq_pushbool(sqvm, SQ_Helper_8d4cf0(pEnt));
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f4c90 symbol=SQ_Client_8f4c90 status=cleaned name=sub_1408f4c90 subsys=client_entities
int SQ_Client_8f4c90(CSQVMCli* sqvm)
{
    SQ_Helper_8d4c20(sqvm->m_pStack[1].m_pString->m_szText);
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f4ce0 symbol=SQ_Client_8f4ce0 status=cleaned name=sub_1408f4ce0 subsys=client_entities
int SQ_Client_8f4ce0(CSQVMCli* sqvm)
{
    CSQStackSlotCli* stack = sqvm->m_pStack;
    SQ_Helper_8d4b40(stack[1].m_pString->m_szText, stack[2].m_nInt != 0);
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f4d30 symbol=SQ_Client_8f4d30 status=cleaned name=sub_1408f4d30 subsys=client_entities
int SQ_Client_8f4d30(CSQVMCli* sqvm)
{
    CSQStackSlotCli* stack = sqvm->m_pStack;
    float val = SQ_SlotToFloat(&stack[2]);
    SQ_Helper_8d4a60(stack[1].m_pString->m_szText, val);
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f4da0 symbol=SQ_Client_8f4da0 status=cleaned name=sub_1408f4da0 subsys=client_entities
int SQ_Client_8f4da0(CSQVMCli* sqvm)
{
    CSQStackSlotCli* stack = sqvm->m_pStack;
    int val = SQ_SlotToInt(&stack[2]);
    SQ_Helper_8d4990(stack[1].m_pString->m_szText, val);
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f4e00 symbol=SQ_Client_8f4e00 status=cleaned name=sub_1408f4e00 subsys=client_entities
int SQ_Client_8f4e00(CSQVMCli* sqvm)
{
    CSQStackSlotCli* stack = sqvm->m_pStack;
    SQ_Helper_8d48b0(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText);
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f4e60 symbol=SQ_Client_8f4e60 status=cleaned name=sub_1408f4e60 subsys=client_entities
int SQ_Client_8f4e60(CSQVMCli* sqvm)
{
    sq_pushbool(sqvm, SQ_Helper_8d4810(sqvm->m_pStack[1].m_pString->m_szText));
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f5000 symbol=SQ_Client_8f5000 status=cleaned name=sub_1408f5000 subsys=client_entities
int SQ_Client_8f5000(CSQVMCli* sqvm)
{
    const char* s = SQ_Helper_8d4630(sqvm->m_pStack[1].m_pString->m_szText);
    sq_pushstring(sqvm, s, -1);
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f5110 symbol=SQ_Client_8f5110 status=cleaned name=sub_1408f5110 subsys=client_entities
int SQ_Client_8f5110(CSQVMCli* sqvm)
{
    CSQStackSlotCli* stack = sqvm->m_pStack;
    int b = SQ_SlotToInt(&stack[2]);
    int a = SQ_SlotToInt(&stack[1]);
    SQ_Helper_c617e0(a, b);
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f5180 symbol=SQ_Client_8f5180 status=cleaned name=sub_1408f5180 subsys=client_entities
int SQ_Client_8f5180(CSQVMCli* sqvm)
{
    sq_pushbool(sqvm, g_bGameFlag_8f5180);
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f52d0 symbol=SQ_Client_8f52d0 status=cleaned name=sub_1408f52d0 subsys=client_entities
int SQ_Client_8f52d0(CSQVMCli* sqvm)
{
    CSQStackSlotCli* stack = sqvm->m_pStack;
    sq_pushbool(sqvm, SQ_Helper_8d44b0(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText));
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f5330 symbol=SQ_Client_8f5330 status=cleaned name=sub_1408f5330 subsys=client_entities
int SQ_Client_8f5330(CSQVMCli* sqvm)
{
    CSQStackSlotCli* stack = sqvm->m_pStack;
    int idx = SQ_SlotToInt(&stack[2]);
    const char* s = SQ_Helper_8d43e0(stack[1].m_pString->m_szText, idx);
    sq_pushstring(sqvm, s, -1);
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f55c0 symbol=SQ_Client_8f55c0 status=cleaned name=sub_1408f55c0 subsys=client_entities
int SQ_Client_8f55c0(CSQVMCli* sqvm)
{
    sq_pushbool(sqvm, SQ_Helper_8d4170(sqvm->m_pStack[1].m_pString->m_szText));
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f56f0 symbol=SQ_Client_8f56f0 status=cleaned name=sub_1408f56f0 subsys=client_entities
int SQ_Client_8f56f0(CSQVMCli* sqvm)
{
    SQ_Helper_47ed80(g_GlobalStringBuf_8f56f0, sqvm->m_pStack[1].m_pString->m_szText);
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f5cb0 symbol=SQ_Client_8f5cb0 status=cleaned name=sub_1408f5cb0 subsys=client_entities
int SQ_Client_8f5cb0(CSQVMCli* sqvm)
{
    CSQStackSlotCli* stack = sqvm->m_pStack;
    const char* outStr;
    const char** pStr = SQ_Helper_8b3a50(&outStr, stack[1].m_pString->m_szText, stack[2].m_pString->m_szText);
    sq_pushasset(sqvm, *pStr, -1);
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f62f0 symbol=SQ_Client_8f62f0 status=cleaned name=sub_1408f62f0 subsys=client_entities
int SQ_Client_8f62f0(CSQVMCli* sqvm)
{
    int idx = SQ_SlotToInt(&sqvm->m_pStack[1]);
    const char* outStr;
    const char** pStr = SQ_Helper_8b3880(&outStr, idx);
    sq_pushasset(sqvm, *pStr, -1);
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f6f20 symbol=SQ_Client_8f6f20 status=cleaned name=sub_1408f6f20 subsys=client_entities
int SQ_Client_8f6f20(CSQVMCli* sqvm)
{
    if (g_bTimerStartedCli)
    {
        SQ_Error_8ddb70("Timer already started.");
    }
    else
    {
        u64 t = __rdtsc();
        g_bTimerStartedCli = 1;
        g_uTimerStartTicksCli = t;
    }
    return SQ_CheckErrCli(sqvm, 0);
}

// @decomp va=0x1408f6f90 symbol=SQ_Client_8f6f90 status=cleaned name=sub_1408f6f90 subsys=client_entities
int SQ_Client_8f6f90(CSQVMCli* sqvm)
{
    CSQStackSlotCli* s = sqvm->m_pStack;
    int overlap =
        (s[4].m_flVecX >= s[1].m_flVecX) &&
        (s[2].m_flVecX >= s[3].m_flVecX) &&
        (s[4].m_VecYZ.y >= s[1].m_VecYZ.y) &&
        (s[2].m_VecYZ.y >= s[3].m_VecYZ.y) &&
        (s[4].m_VecYZ.z >= s[1].m_VecYZ.z) &&
        (s[2].m_VecYZ.z >= s[3].m_VecYZ.z);
    sq_pushbool(sqvm, overlap);
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f7b80 symbol=SQ_Client_8f7b80 status=cleaned name=sub_1408f7b80 subsys=client_entities
int SQ_Client_8f7b80(CSQVMCli* sqvm)
{
    sq_pushbool(sqvm, SQ_Helper_8d4f40());
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f7bd0 symbol=SQ_Client_8f7bd0 status=cleaned name=sub_1408f7bd0 subsys=client_entities
int SQ_Client_8f7bd0(CSQVMCli* sqvm)
{
    sq_pushbool(sqvm, SQ_Helper_8d4ec0());
    return SQ_CheckErrCli(sqvm, 1);
}

// @decomp va=0x1408f7c20 symbol=SQ_Client_8f7c20 status=cleaned name=sub_1408f7c20 subsys=client_entities
int SQ_Client_8f7c20(CSQVMCli* sqvm)
{
    sq_pushbool(sqvm, SQ_Helper_8d4e40());
    return SQ_CheckErrCli(sqvm, 1);
}

} // extern "C"
