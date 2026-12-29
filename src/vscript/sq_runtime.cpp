// Squirrel VM Runtime & Support Routines
// Source Engine vscript runtime layer

#include "tier0/platform.h"

// @decomp va=0x1410aee90 symbol=LSXEvent_HasFlag180_S4 status=cleaned name=LSXEvent::vfunc_5 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXEvent_HasFlag180_S4(const u8* pThis)
{
    return (*(const volatile u8*)(pThis + 0x180)) != 0;
}

// @decomp va=0x1410aeea0 symbol=LSXRequest_HasFlag2A0_S4 status=cleaned name=LSXRequest::vfunc_5 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasFlag2A0_S4(const u8* pThis)
{
    return (*(const volatile u8*)(pThis + 0x2A0)) != 0;
}

// @decomp va=0x1410aeeb0 symbol=LSXRequest_HasFlag290_S4 status=cleaned name=LSXRequest::vfunc_5 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasFlag290_S4(const u8* pThis)
{
    return (*(const volatile u8*)(pThis + 0x290)) != 0;
}

// @decomp va=0x1410aeec0 symbol=LSXRequest_HasFlag200_S4 status=cleaned name=LSXRequest::vfunc_5 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasFlag200_S4(const u8* pThis)
{
    return (*(const volatile u8*)(pThis + 0x200)) != 0;
}

// @decomp va=0x1410aeed0 symbol=LSXRequest_HasFlag1C0_S4 status=cleaned name=LSXRequest::vfunc_5 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasFlag1C0_S4(const u8* pThis)
{
    return (*(const volatile u8*)(pThis + 0x1C0)) != 0;
}

// @decomp va=0x1410aeee0 symbol=LSXRequest_HasFlag1C8_S4 status=cleaned name=LSXRequest_HasFlag1C8 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasFlag1C8_S4(const u8* pThis)
{
    return (*(const volatile u8*)(pThis + 0x1C8)) != 0;
}

// @decomp va=0x1410aeef0 symbol=LSXRequest_HasFlag1B0_S4 status=cleaned name=LSXRequest::vfunc_5 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool LSXRequest_HasFlag1B0_S4(const u8* pThis)
{
    return (*(const volatile u8*)(pThis + 0x1B0)) != 0;
}


// ============================================================================
// Wave 4 Batch 5: Squirrel VM PRNG & Table Resize Helpers
// ============================================================================

struct SQNodeEntry68_S5
{
    u64 m_q00;
    u64 m_q08;
    u64 m_q10;
    u64 m_q18;
    u64 m_q20;
    u64 m_q28;
    u64 m_q30;
    u64 m_q38;
    u64 m_q40;
};

struct SQNodeTable_S5
{
    u8 m_Pad00[0x48];
    void* m_pNodes48;             // +0x48
    u8 m_Pad50[0x70];
    s32 m_nCapC0;                 // +0xC0
    u32 m_nPadC4;
    u8 m_VecC8[0x08];             // +0xC8
    void* m_pVecDataD0;           // +0xD0
};

extern "C"
{
    extern void SQ_ResizeNodeVec_S5(void* pVec, s32 nNewCap, const SQNodeEntry68_S5* pDefault);
}

// @decomp va=0x141098ce0 symbol=SQ_GrowNodeTable_S5 status=cleaned name=SQ_GrowNodeTable_S5 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_GrowNodeTable_S5(SQNodeTable_S5* pTable)
{
    s32 nNewCap = pTable->m_nCapC0 * 2;
    SQNodeEntry68_S5 def;
    def.m_q10 = 0x1000001ULL;
    def.m_q00 = 0;
    def.m_q08 = 0;
    def.m_q30 = 0;
    def.m_q38 = 0;
    def.m_q40 = 0;
    def.m_q18 = 0;
    def.m_q20 = 0x1000001ULL;
    def.m_q28 = 0;
    *(volatile u32*)((u8*)&def + 0x44) = 0;
    SQ_ResizeNodeVec_S5(pTable->m_VecC8, nNewCap, &def);
    pTable->m_nCapC0 = nNewCap;
    pTable->m_pNodes48 = pTable->m_pVecDataD0;
}


// ============================================================================
// Wave 4 Batch 6: Squirrel VM AST Allocator & Error Dispatch Helpers
// ============================================================================

#include <stdarg.h>

struct SQAstArena_S6
{
    u8 m_Pad0000[0x4008];
    void* m_pCurFile4008;         // +0x4008
    u8 m_Pad4010[0x258];
    u8* m_pCur4268;               // +0x4268
    u8* m_pEnd4270;               // +0x4270
};

struct SQAstLineInfo_S6
{
    u8 m_Pad00[0x18];
    u32 m_nLine18;                // +0x18
    u32 m_nCol1C;                 // +0x1C
};

struct SQAstCompiler_S6
{
    u8 m_Pad0000[0x4510];
    SQAstArena_S6* m_pArena4510;  // +0x4510
    u8 m_Pad4518[0x20];
    s32 m_nTotalBytes4538;        // +0x4538
    u32 m_nPad453C;
    SQAstLineInfo_S6* m_pLine4540;// +0x4540
    u8 m_Pad4548[0x08];
    void (*m_pfnError4550)(void* pCtx, const char* pszFmt, va_list ap); // +0x4550
    void* m_pErrorCtx4558;        // +0x4558
};

struct SQParserErr_S6
{
    u8 m_Pad00[0x88];
    void (*m_pfnError88)(void* pCtx, const char* pszFmt, va_list ap); // +0x88
    void* m_pErrorCtx90;          // +0x90
};

struct SQSrcLoc_S6
{
    u8 m_Pad00[0x10];
    u32 m_nLine10;                // +0x10
    u32 m_nCol14;                 // +0x14
};

extern "C"
{
    extern void SQ_CompilerError_S6(SQAstCompiler_S6* pComp, const char* pszFmt, ...);
}

