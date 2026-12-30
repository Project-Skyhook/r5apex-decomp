#include "vscript/script_registration.h"

using CSQArgTypeVecSig = ScriptRegistration::ParamVec;
using CSQFuncSignature = ScriptRegistration::ScriptFuncBinding;

extern "C" {
void EnsureCapacity_140317430(CSQArgTypeVecSig* pVec, s64 nCount);
void UtlMem4_Grow(CSQArgTypeVecSig* pVec, s64 nDelta);
}

static FORCEINLINE void SQ_SigVec_Init(CSQFuncSignature* pSig, s32 nRetType, s32 nParamCount)
{
    pSig->m_nReturnType = nRetType;
    pSig->m_ParamVec.m_Memory.m_nGrowSize = 1;
    EnsureCapacity_140317430(&pSig->m_ParamVec, nParamCount);
}

static FORCEINLINE void SQ_SigVec_PushArg(CSQArgTypeVecSig* pVec, s32 nArgType)
{
    s32 nIdx = pVec->m_Size;
    s64 nDelta = (s64)(nIdx + 1) - pVec->m_Memory.m_nAllocationCount;
    s32 nSz = nIdx;
    if (nDelta > 0)
    {
        UtlMem4_Grow(pVec, nDelta);
        nSz = pVec->m_Size;
    }
    pVec->m_Size = ++nSz;
    pVec->m_Memory.m_pMemory[nIdx] = nArgType;
}

extern "C" {

// @decomp va=0x1406981b0 symbol=SQ_InitFuncSig_6981b0 status=cleaned name=sub_1406981b0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_6981b0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 5, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x140698220 symbol=SQ_InitFuncSig_698220 status=cleaned name=sub_140698220 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698220(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140698290 symbol=SQ_InitFuncSig_698290 status=cleaned name=sub_140698290 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698290(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140698300 symbol=SQ_InitFuncSig_698300 status=cleaned name=sub_140698300 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698300(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x1406983a0 symbol=SQ_InitFuncSig_6983a0 status=cleaned name=sub_1406983a0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_6983a0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140698c40 symbol=SQ_InitFuncSig_698c40 status=cleaned name=sub_140698c40 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698c40(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x140698ce0 symbol=SQ_InitFuncSig_698ce0 status=cleaned name=sub_140698ce0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698ce0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140698d50 symbol=SQ_InitFuncSig_698d50 status=cleaned name=sub_140698d50 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698d50(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 5, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140698dc0 symbol=SQ_InitFuncSig_698dc0 status=cleaned name=sub_140698dc0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698dc0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 34, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140698e30 symbol=SQ_InitFuncSig_698e30 status=cleaned name=sub_140698e30 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698e30(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x140698ea0 symbol=SQ_InitFuncSig_698ea0 status=cleaned name=sub_140698ea0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698ea0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x140698f10 symbol=SQ_InitFuncSig_698f10 status=cleaned name=sub_140698f10 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698f10(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140698fb0 symbol=SQ_InitFuncSig_698fb0 status=cleaned name=sub_140698fb0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_698fb0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x140699050 symbol=SQ_InitFuncSig_699050 status=cleaned name=sub_140699050 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699050(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 5, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1406990f0 symbol=SQ_InitFuncSig_6990f0 status=cleaned name=sub_1406990f0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_6990f0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 34, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140699190 symbol=SQ_InitFuncSig_699190 status=cleaned name=sub_140699190 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699190(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1406993d0 symbol=SQ_InitFuncSig_6993d0 status=cleaned name=sub_1406993d0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_6993d0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x140699440 symbol=SQ_InitFuncSig_699440 status=cleaned name=sub_140699440 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699440(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x140699500 symbol=SQ_InitFuncSig_699500 status=cleaned name=sub_140699500 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699500(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1406995a0 symbol=SQ_InitFuncSig_6995a0 status=cleaned name=sub_1406995a0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_6995a0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x140699640 symbol=SQ_InitFuncSig_699640 status=cleaned name=sub_140699640 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699640(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1406996e0 symbol=SQ_InitFuncSig_6996e0 status=cleaned name=sub_1406996e0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_6996e0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1406997e0 symbol=SQ_InitFuncSig_6997e0 status=cleaned name=sub_1406997e0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_6997e0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
}

// @decomp va=0x140699850 symbol=SQ_InitFuncSig_699850 status=cleaned name=sub_140699850 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699850(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140699960 symbol=SQ_InitFuncSig_699960 status=cleaned name=sub_140699960 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699960(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
}

// @decomp va=0x140699a50 symbol=SQ_InitFuncSig_699a50 status=cleaned name=sub_140699a50 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699a50(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x140699af0 symbol=SQ_InitFuncSig_699af0 status=cleaned name=sub_140699af0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699af0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x140699bb0 symbol=SQ_InitFuncSig_699bb0 status=cleaned name=sub_140699bb0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699bb0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x140699c20 symbol=SQ_InitFuncSig_699c20 status=cleaned name=sub_140699c20 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699c20(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
}

// @decomp va=0x140699c90 symbol=SQ_InitFuncSig_699c90 status=cleaned name=sub_140699c90 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699c90(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x140699da0 symbol=SQ_InitFuncSig_699da0 status=cleaned name=sub_140699da0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699da0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 36);
}

// @decomp va=0x140699e40 symbol=SQ_InitFuncSig_699e40 status=cleaned name=sub_140699e40 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699e40(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 34, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x140699eb0 symbol=SQ_InitFuncSig_699eb0 status=cleaned name=sub_140699eb0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699eb0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 36, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 36);
}

// @decomp va=0x140699f20 symbol=SQ_InitFuncSig_699f20 status=cleaned name=sub_140699f20 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699f20(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 42, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140699fe0 symbol=SQ_InitFuncSig_699fe0 status=cleaned name=sub_140699fe0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_699fe0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x14069a050 symbol=SQ_InitFuncSig_69a050 status=cleaned name=sub_14069a050 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69a050(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x14069a0c0 symbol=SQ_InitFuncSig_69a0c0 status=cleaned name=sub_14069a0c0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69a0c0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x14069a160 symbol=SQ_InitFuncSig_69a160 status=cleaned name=sub_14069a160 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69a160(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 7);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x14069a2e0 symbol=SQ_InitFuncSig_69a2e0 status=cleaned name=sub_14069a2e0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69a2e0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x14069a3b0 symbol=SQ_InitFuncSig_69a3b0 status=cleaned name=sub_14069a3b0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69a3b0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 10);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x14069a750 symbol=SQ_InitFuncSig_69a750 status=cleaned name=sub_14069a750 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69a750(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x14069b800 symbol=SQ_InitFuncSig_69b800 status=cleaned name=sub_14069b800 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69b800(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x14069b870 symbol=SQ_InitFuncSig_69b870 status=cleaned name=sub_14069b870 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69b870(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x14069b910 symbol=SQ_InitFuncSig_69b910 status=cleaned name=sub_14069b910 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69b910(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
}

// @decomp va=0x14069b980 symbol=SQ_InitFuncSig_69b980 status=cleaned name=sub_14069b980 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69b980(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
}

// @decomp va=0x14069b9f0 symbol=SQ_InitFuncSig_69b9f0 status=cleaned name=sub_14069b9f0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69b9f0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x14069bb60 symbol=SQ_InitFuncSig_69bb60 status=cleaned name=sub_14069bb60 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69bb60(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x14069bc00 symbol=SQ_InitFuncSig_69bc00 status=cleaned name=sub_14069bc00 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69bc00(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x14069bda0 symbol=SQ_InitFuncSig_69bda0 status=cleaned name=sub_14069bda0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69bda0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x14069be90 symbol=SQ_InitFuncSig_69be90 status=cleaned name=sub_14069be90 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69be90(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x14069bf00 symbol=SQ_InitFuncSig_69bf00 status=cleaned name=sub_14069bf00 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69bf00(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 41, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x14069bf70 symbol=SQ_InitFuncSig_69bf70 status=cleaned name=sub_14069bf70 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69bf70(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x14069c040 symbol=SQ_InitFuncSig_69c040 status=cleaned name=sub_14069c040 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69c040(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x14069c0e0 symbol=SQ_InitFuncSig_69c0e0 status=cleaned name=sub_14069c0e0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69c0e0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x14069c1f0 symbol=SQ_InitFuncSig_69c1f0 status=cleaned name=sub_14069c1f0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69c1f0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x14069c2c0 symbol=SQ_InitFuncSig_69c2c0 status=cleaned name=sub_14069c2c0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69c2c0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x14069c360 symbol=SQ_InitFuncSig_69c360 status=cleaned name=sub_14069c360 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_69c360(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x14070afd0 symbol=SQ_InitFuncSig_70afd0 status=cleaned name=sub_14070afd0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_70afd0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a20b0 symbol=SQ_InitFuncSig_7a20b0 status=cleaned name=sub_1407a20b0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a20b0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 10);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x1407a22c0 symbol=SQ_InitFuncSig_7a22c0 status=cleaned name=sub_1407a22c0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a22c0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 11);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x1407a2500 symbol=SQ_InitFuncSig_7a2500 status=cleaned name=sub_1407a2500 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a2500(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 8);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1407a26b0 symbol=SQ_InitFuncSig_7a26b0 status=cleaned name=sub_1407a26b0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a26b0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1407a2800 symbol=SQ_InitFuncSig_7a2800 status=cleaned name=sub_1407a2800 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a2800(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x1407a2900 symbol=SQ_InitFuncSig_7a2900 status=cleaned name=sub_1407a2900 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a2900(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a29d0 symbol=SQ_InitFuncSig_7a29d0 status=cleaned name=sub_1407a29d0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a29d0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a2a70 symbol=SQ_InitFuncSig_7a2a70 status=cleaned name=sub_1407a2a70 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a2a70(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1407a2b70 symbol=SQ_InitFuncSig_7a2b70 status=cleaned name=sub_1407a2b70 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a2b70(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1407a2c40 symbol=SQ_InitFuncSig_7a2c40 status=cleaned name=sub_1407a2c40 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a2c40(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x1407a2ce0 symbol=SQ_InitFuncSig_7a2ce0 status=cleaned name=sub_1407a2ce0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a2ce0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1407a2e00 symbol=SQ_InitFuncSig_7a2e00 status=cleaned name=sub_1407a2e00 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a2e00(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1407a2ed0 symbol=SQ_InitFuncSig_7a2ed0 status=cleaned name=sub_1407a2ed0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a2ed0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1407a30f0 symbol=SQ_InitFuncSig_7a30f0 status=cleaned name=sub_1407a30f0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a30f0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a3190 symbol=SQ_InitFuncSig_7a3190 status=cleaned name=sub_1407a3190 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a3190(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x1407a3290 symbol=SQ_InitFuncSig_7a3290 status=cleaned name=sub_1407a3290 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a3290(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x1407a3390 symbol=SQ_InitFuncSig_7a3390 status=cleaned name=sub_1407a3390 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a3390(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a34e0 symbol=SQ_InitFuncSig_7a34e0 status=cleaned name=sub_1407a34e0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a34e0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a35e0 symbol=SQ_InitFuncSig_7a35e0 status=cleaned name=sub_1407a35e0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a35e0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1407a3730 symbol=SQ_InitFuncSig_7a3730 status=cleaned name=sub_1407a3730 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a3730(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a3880 symbol=SQ_InitFuncSig_7a3880 status=cleaned name=sub_1407a3880 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a3880(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1407a39d0 symbol=SQ_InitFuncSig_7a39d0 status=cleaned name=sub_1407a39d0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a39d0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a3ad0 symbol=SQ_InitFuncSig_7a3ad0 status=cleaned name=sub_1407a3ad0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a3ad0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 5, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
}

// @decomp va=0x1407a3b40 symbol=SQ_InitFuncSig_7a3b40 status=cleaned name=sub_1407a3b40 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a3b40(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x1407a6840 symbol=SQ_InitFuncSig_7a6840 status=cleaned name=sub_1407a6840 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a6840(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1407a6960 symbol=SQ_InitFuncSig_7a6960 status=cleaned name=sub_1407a6960 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a6960(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1407a6a00 symbol=SQ_InitFuncSig_7a6a00 status=cleaned name=sub_1407a6a00 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a6a00(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 35, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a6aa0 symbol=SQ_InitFuncSig_7a6aa0 status=cleaned name=sub_1407a6aa0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a6aa0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 35, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a6b70 symbol=SQ_InitFuncSig_7a6b70 status=cleaned name=sub_1407a6b70 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a6b70(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
}

// @decomp va=0x1407a6be0 symbol=SQ_InitFuncSig_7a6be0 status=cleaned name=sub_1407a6be0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a6be0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x1407a6c80 symbol=SQ_InitFuncSig_7a6c80 status=cleaned name=sub_1407a6c80 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a6c80(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a6d20 symbol=SQ_InitFuncSig_7a6d20 status=cleaned name=sub_1407a6d20 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a6d20(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 36, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a7160 symbol=SQ_InitFuncSig_7a7160 status=cleaned name=sub_1407a7160 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a7160(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1407a7330 symbol=SQ_InitFuncSig_7a7330 status=cleaned name=sub_1407a7330 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a7330(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 35, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
}

// @decomp va=0x1407a75c0 symbol=SQ_InitFuncSig_7a75c0 status=cleaned name=sub_1407a75c0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a75c0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x1407a7e40 symbol=SQ_InitFuncSig_7a7e40 status=cleaned name=sub_1407a7e40 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_7a7e40(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 41);
}

// @decomp va=0x140842d50 symbol=SQ_InitFuncSig_842d50 status=cleaned name=sub_140842d50 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_842d50(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x140843220 symbol=SQ_InitFuncSig_843220 status=cleaned name=sub_140843220 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_843220(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 34, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1408432c0 symbol=SQ_InitFuncSig_8432c0 status=cleaned name=sub_1408432c0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8432c0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1408433e0 symbol=SQ_InitFuncSig_8433e0 status=cleaned name=sub_1408433e0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8433e0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
}

// @decomp va=0x140843450 symbol=SQ_InitFuncSig_843450 status=cleaned name=sub_140843450 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_843450(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
}

// @decomp va=0x1408434c0 symbol=SQ_InitFuncSig_8434c0 status=cleaned name=sub_1408434c0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8434c0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 5, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
}

// @decomp va=0x140843530 symbol=SQ_InitFuncSig_843530 status=cleaned name=sub_140843530 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_843530(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 34, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
}

// @decomp va=0x1408435a0 symbol=SQ_InitFuncSig_8435a0 status=cleaned name=sub_1408435a0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8435a0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x140843640 symbol=SQ_InitFuncSig_843640 status=cleaned name=sub_140843640 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_843640(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 42, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
}

// @decomp va=0x1408436b0 symbol=SQ_InitFuncSig_8436b0 status=cleaned name=sub_1408436b0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8436b0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1408eca00 symbol=SQ_InitFuncSig_8eca00 status=cleaned name=sub_1408eca00 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8eca00(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1408edda0 symbol=SQ_InitFuncSig_8edda0 status=cleaned name=sub_1408edda0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8edda0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408ede70 symbol=SQ_InitFuncSig_8ede70 status=cleaned name=sub_1408ede70 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8ede70(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x1408edf70 symbol=SQ_InitFuncSig_8edf70 status=cleaned name=sub_1408edf70 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8edf70(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 8);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408ee120 symbol=SQ_InitFuncSig_8ee120 status=cleaned name=sub_1408ee120 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8ee120(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 7);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408ee2a0 symbol=SQ_InitFuncSig_8ee2a0 status=cleaned name=sub_1408ee2a0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8ee2a0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 8);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408ee450 symbol=SQ_InitFuncSig_8ee450 status=cleaned name=sub_1408ee450 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8ee450(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408ee550 symbol=SQ_InitFuncSig_8ee550 status=cleaned name=sub_1408ee550 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8ee550(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1408ee730 symbol=SQ_InitFuncSig_8ee730 status=cleaned name=sub_1408ee730 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8ee730(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x1408ee7e0 symbol=SQ_InitFuncSig_8ee7e0 status=cleaned name=sub_1408ee7e0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8ee7e0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x1408ee900 symbol=SQ_InitFuncSig_8ee900 status=cleaned name=sub_1408ee900 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8ee900(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 7);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x1408eeb40 symbol=SQ_InitFuncSig_8eeb40 status=cleaned name=sub_1408eeb40 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8eeb40(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
}

// @decomp va=0x1408f0560 symbol=SQ_InitFuncSig_8f0560 status=cleaned name=sub_1408f0560 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f0560(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 13, 8);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
}

// @decomp va=0x1408f0710 symbol=SQ_InitFuncSig_8f0710 status=cleaned name=sub_1408f0710 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f0710(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 8);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1408f19a0 symbol=SQ_InitFuncSig_8f19a0 status=cleaned name=sub_1408f19a0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f19a0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 5, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408f1a70 symbol=SQ_InitFuncSig_8f1a70 status=cleaned name=sub_1408f1a70 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f1a70(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x1408f1b10 symbol=SQ_InitFuncSig_8f1b10 status=cleaned name=sub_1408f1b10 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f1b10(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x1408f1be0 symbol=SQ_InitFuncSig_8f1be0 status=cleaned name=sub_1408f1be0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f1be0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408f1cb0 symbol=SQ_InitFuncSig_8f1cb0 status=cleaned name=sub_1408f1cb0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f1cb0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x1408f1db0 symbol=SQ_InitFuncSig_8f1db0 status=cleaned name=sub_1408f1db0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f1db0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408f2260 symbol=SQ_InitFuncSig_8f2260 status=cleaned name=sub_1408f2260 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f2260(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408f2380 symbol=SQ_InitFuncSig_8f2380 status=cleaned name=sub_1408f2380 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f2380(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
}

// @decomp va=0x1408f24a0 symbol=SQ_InitFuncSig_8f24a0 status=cleaned name=sub_1408f24a0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f24a0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 36, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408f25c0 symbol=SQ_InitFuncSig_8f25c0 status=cleaned name=sub_1408f25c0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f25c0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 36, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408f26e0 symbol=SQ_InitFuncSig_8f26e0 status=cleaned name=sub_1408f26e0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f26e0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 1);
}

// @decomp va=0x1408f3420 symbol=SQ_InitFuncSig_8f3420 status=cleaned name=sub_1408f3420 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3420(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 41, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1408f3490 symbol=SQ_InitFuncSig_8f3490 status=cleaned name=sub_1408f3490 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3490(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 6, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 41);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f3530 symbol=SQ_InitFuncSig_8f3530 status=cleaned name=sub_1408f3530 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3530(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 5, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 41);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f35d0 symbol=SQ_InitFuncSig_8f35d0 status=cleaned name=sub_1408f35d0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f35d0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 1, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 41);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f3670 symbol=SQ_InitFuncSig_8f3670 status=cleaned name=sub_1408f3670 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3670(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 3, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 41);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f3710 symbol=SQ_InitFuncSig_8f3710 status=cleaned name=sub_1408f3710 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3710(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 34, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 41);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f37b0 symbol=SQ_InitFuncSig_8f37b0 status=cleaned name=sub_1408f37b0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f37b0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 41, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 41);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f3850 symbol=SQ_InitFuncSig_8f3850 status=cleaned name=sub_1408f3850 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3850(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 36, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f38f0 symbol=SQ_InitFuncSig_8f38f0 status=cleaned name=sub_1408f38f0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f38f0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 41, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f3990 symbol=SQ_InitFuncSig_8f3990 status=cleaned name=sub_1408f3990 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3990(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 36, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f3a60 symbol=SQ_InitFuncSig_8f3a60 status=cleaned name=sub_1408f3a60 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3a60(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 36, 1);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f3ad0 symbol=SQ_InitFuncSig_8f3ad0 status=cleaned name=sub_1408f3ad0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3ad0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 13);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
}

// @decomp va=0x1408f3ba0 symbol=SQ_InitFuncSig_8f3ba0 status=cleaned name=sub_1408f3ba0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3ba0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 41, 3);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f3c70 symbol=SQ_InitFuncSig_8f3c70 status=cleaned name=sub_1408f3c70 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3c70(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 5, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 35);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
}

// @decomp va=0x1408f3d10 symbol=SQ_InitFuncSig_8f3d10 status=cleaned name=sub_1408f3d10 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3d10(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 5, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

// @decomp va=0x1408f3db0 symbol=SQ_InitFuncSig_8f3db0 status=cleaned name=sub_1408f3db0 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f3db0(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 2);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 6);
}

// @decomp va=0x1408f4120 symbol=SQ_InitFuncSig_8f4120 status=cleaned name=sub_1408f4120 subsys=client_entities
DECOMP_NOINLINE void SQ_InitFuncSig_8f4120(CSQFuncSignature* pSig)
{
    SQ_SigVec_Init(pSig, 0, 4);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 5);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
    SQ_SigVec_PushArg(&pSig->m_ParamVec, 34);
}

} // extern "C"
