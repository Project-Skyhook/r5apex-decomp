// Scripted Audio / VScript Compiler & Object Model Helpers
// Source Engine codecs/miles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <cstdarg>

struct SQString
{
    u8 _pad00[0x40];
    char m_szVal[1];             // +0x40
};

struct SQObject
{
    u32 m_nType;                 // +0x00
    u32 m_nPad;                  // +0x04
    union
    {
        void* pPtr;
        s32 nInt;
        f32 flFloat;
        SQString* pString;
        struct SQTable* pTable;
        struct SQArray* pArray;
    } m_Val;                     // +0x08
};

struct SQTokenPos
{
    u8 _pad00[0x10];
    s32 m_nLine;                 // +0x10
    s32 m_nColumn;               // +0x14
};

struct SQTokenIdent
{
    SQObject m_Obj;              // +0x00
    s32 m_nLine;                 // +0x10
    s32 m_nColumn;               // +0x14
};

struct SQTypeDesc
{
    s32 m_nKind;                 // +0x00
    u32 _pad04;                  // +0x04
    u32 m_nMask;                 // +0x08
};

struct SQInstruction
{
    s32 m_nOp;                   // +0x00
    s32 m_nArg1;                 // +0x04
    s32 m_nArg0;                 // +0x08
    u16 m_nArg2;                 // +0x0c
    u16 m_nArg3;                 // +0x0e
};

struct SQJumpList
{
    s32 m_nCount;                // +0x00
    s32 m_nIndices[1];           // +0x04
};

struct SQExpNode
{
    s32 m_nOp;                   // +0x00
    u32 m_nPackedPos;            // +0x04 (low 22 bits line, high 10 bits col)
    s32 m_nChildCount;           // +0x08
    u32 _pad0c;                  // +0x0c
    SQTypeDesc* m_pType;         // +0x10
    SQObject m_Obj;              // +0x18
    s32 m_nSubOp;                // +0x28
    u32 _pad2c;                  // +0x2c
    SQExpNode* m_pChildren[1];   // +0x30
};

struct SQFuncState
{
    u8 _pad00[0x4330];
    s32 m_nLastLine;             // +0x4330
    u8 _pad4334[0xcc];
    SQInstruction* m_pInstructions; // +0x4400
    s32 m_nInstructionCount;     // +0x4408
    u8 _pad440c[0x1c];
    s32 m_nLastJumpTarget;       // +0x4428
    u8 _pad442c[0xdc];
    bool m_bOptimizeTarget;      // +0x4508
};

struct SQSharedState
{
    u8 _pad00[0x4008];
    void* m_pRootTable;          // +0x4008
};

struct SQVM
{
    u8 _pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
};

struct SQCompiler
{
    bool m_bConstContext;        // +0x00
    u8 _pad01[0x03];
    s32 m_nToken;                // +0x04
    SQFuncState* m_pFuncState;   // +0x08
    u8 _pad10[0x10];
    u8 m_Lexer[0x10];            // +0x20
    s32 m_nPrevTokenLine;        // +0x30
    u32 _pad34;                  // +0x34
    s32 m_nLine;                 // +0x38
    s32 m_nColumn;               // +0x3c
    u8 _pad40[0x08];
    const char* m_pszTokenStr;   // +0x48
    u8 _pad50[0x220];
    const char* m_pszLastError;  // +0x270
    u8 _pad278[0x08];
    u8 m_JmpBuf[0x110];          // +0x280
    SQVM* m_pVM;                 // +0x390
};

struct SQClassMember
{
    u8 m_Data[0x20];
};

struct SQClass
{
    u8 _pad00[0x40];
    void* m_pMembers;            // +0x40
    SQClass* m_pBase;            // +0x48
    u8 _pad50[0x08];
    SQClassMember* m_pMethods;   // +0x58
    u8 _pad60[0x10];
    SQClassMember* m_pDefaultValues; // +0x70
    u8 _pad78[0x50];
    bool m_bLocked;              // +0xc8
};

struct SQInstance
{
    u8 _pad00[0x48];
    SQClass* m_pClass;           // +0x48
};

extern "C" char g_szSQCompilerErrBuf[512];
extern "C" u8 g_SQConstExprContext[32];

extern "C" __declspec(noreturn) void SQCompiler_ErrorV_Ext(SQCompiler* self, const char* pszFmt, va_list ap);
extern "C" __declspec(noreturn) void SQCompiler_Error_Ext(SQCompiler* self, const char* pszFmt, ...);
extern "C" __declspec(noreturn) void SQCompiler_ErrorAtNode_Ext(SQCompiler* self, const SQExpNode* pNode, const char* pszFmt, ...);
extern "C" __declspec(noreturn) void CRT_longjmp(void* pJmpBuf, s32 nVal);
extern "C" s32 C_vsprintf(char* pDest, const char* pszFmt, va_list ap);
extern "C" s32 SQLexer_Lex(void* pLexer);
extern "C" const char* SQCompiler_GetTokenName(SQCompiler* self, char* pBuf);
extern "C" void* SQCompiler_ParseStructBody(SQCompiler* self, s32 nFlags, bool bUnnamed, bool bLocal);
extern "C" void* SQCompiler_FinishStructDecl(SQCompiler* self, void* pStruct, bool bUnnamed, bool bLocal);
extern "C" void* SQCompiler_ParseStruct(SQCompiler* self, bool bNamed, bool bLocal, bool bFlag);
extern "C" SQObject* SQFuncState_CreateString(SQFuncState* pFuncState, SQObject* pOut, const char* pszStr, s32 nLen);
extern "C" void SQFuncState_AddLineInfo(SQFuncState* pFS, s32 nLine);
extern "C" void SQFuncState_EmitLineInfo(SQFuncState* pFS, s32 nLine);
extern "C" void SQFuncState_AddInstruction(SQFuncState* pFS, const SQInstruction* pInstr);
extern "C" void* SQFuncState_InternType(void* pCtx, const SQTypeDesc* pDesc);
extern "C" void SQCompiler_ParseStatementWithTable(SQCompiler* self, void* pRootTable);
extern "C" SQExpNode* SQCompiler_ParseExpression(SQCompiler* self);
extern "C" SQExpNode* SQCompiler_SimplifyConstExpr(SQCompiler* self, SQExpNode* pNode, void* pCtx);
extern "C" SQExpNode* SQCompiler_FindNonConstNode_Ext(SQCompiler* self, SQExpNode* pNode);
extern "C" void SQCompiler_HandlePreprocToken(SQCompiler* self);
extern "C" bool SQTable_Get_Class(void* pTable, const SQObject* pKey, SQObject* pOut);
extern "C" void SQObject_Assign(SQObject* pDest, const SQClassMember* pSrc);

// @decomp va=0x141068a60 symbol=SQTypeDesc_IsNumeric status=cleaned name=SQTypeDesc::IsNumeric subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool SQTypeDesc_IsNumeric(const SQTypeDesc* self)
{
    if (self->m_nKind != 0)
    {
        return false;
    }
    return ((self->m_nMask >> 26) & 1U) != 0;
}

// @decomp va=0x141078c70 symbol=SQCompiler_UpdateLineInfo status=cleaned name=SQCompiler::UpdateLineInfo subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_UpdateLineInfo(SQCompiler* self, s32 nLine)
{
    SQFuncState* pFS = self->m_pFuncState;
    if (pFS->m_nLastLine != nLine)
    {
        SQFuncState_AddLineInfo(pFS, nLine);
    }
}

// @decomp va=0x141068e40 symbol=SQExpNode_InitNull status=cleaned name=SQExpNode::InitNull subsys=audio_and_miles
extern "C" DECOMP_NOINLINE SQExpNode* SQExpNode_InitNull(SQExpNode* self)
{
    self->m_Obj.m_nType = 0x1000001U;
    self->m_Obj.m_nPad = 0;
    self->m_Obj.m_Val.pPtr = nullptr;
    return self;
}

// @decomp va=0x14107e840 symbol=SQCompiler_SetLineFromNode status=cleaned name=SQCompiler::SetLineFromNode subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_SetLineFromNode(SQCompiler* self, const SQExpNode* pNode)
{
    SQFuncState_EmitLineInfo(self->m_pFuncState, (s32)(pNode->m_nPackedPos & 0x3fffffU));
}

// @decomp va=0x141068fb0 symbol=SQCompiler_Error status=cleaned name=SQCompiler::Error subsys=audio_and_miles
extern "C" DECOMP_NOINLINE __declspec(noreturn) void SQCompiler_Error(
    SQCompiler* self, const char* pszFmt, ...)
{
    va_list ap;
    va_start(ap, pszFmt);
    SQCompiler_ErrorV_Ext(self, pszFmt, ap);
}

// @decomp va=0x141068a80 symbol=SQFuncState_CreateScalarType status=cleaned name=SQFuncState::CreateScalarType subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* SQFuncState_CreateScalarType(void* pCtx, u32 nMask)
{
    SQTypeDesc desc;
    desc.m_nKind = 0;
    desc.m_nMask = nMask;
    return SQFuncState_InternType(pCtx, &desc);
}

// @decomp va=0x141068b00 symbol=SQInstruction_Init status=cleaned name=SQInstruction::Init subsys=audio_and_miles
extern "C" DECOMP_NOINLINE SQInstruction* SQInstruction_Init(
    SQInstruction* self, s32 nOp, s32 nArg0, s32 nArg1, u16 nArg2, u16 nArg3)
{
    self->m_nArg2 = nArg2;
    self->m_nArg3 = nArg3;
    self->m_nOp = nOp;
    self->m_nArg0 = nArg0;
    self->m_nArg1 = nArg1;
    return self;
}

// @decomp va=0x141067710 symbol=SQClass_LockHierarchy status=cleaned name=SQClass::LockHierarchy subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQClass_LockHierarchy(SQClass* self)
{
    self->m_bLocked = true;
    for (SQClass* pBase = self->m_pBase; pBase != nullptr; pBase = pBase->m_pBase)
    {
        pBase->m_bLocked = true;
    }
}

// @decomp va=0x141068860 symbol=SQInstance_InstanceOf status=cleaned name=SQInstance::InstanceOf subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool SQInstance_InstanceOf(SQInstance* self, SQClass* pTarget)
{
    for (SQClass* pClass = self->m_pClass; pClass != nullptr; pClass = pClass->m_pBase)
    {
        if (pClass == pTarget)
        {
            return true;
        }
    }
    return false;
}

// @decomp va=0x141069010 symbol=SQCompiler_ErrorAtPos status=cleaned name=SQCompiler::Error subsys=audio_and_miles
extern "C" DECOMP_NOINLINE __declspec(noreturn) void SQCompiler_ErrorAtPos(
    SQCompiler* self, const SQTokenPos* pPos, const char* pszFmt, ...)
{
    va_list ap;
    va_start(ap, pszFmt);
    self->m_nLine = pPos->m_nLine;
    self->m_nColumn = pPos->m_nColumn;
    SQCompiler_ErrorV_Ext(self, pszFmt, ap);
}

// @decomp va=0x141068fd0 symbol=SQCompiler_ErrorAtNode status=cleaned name=SQCompiler::Error subsys=audio_and_miles
extern "C" DECOMP_NOINLINE __declspec(noreturn) void SQCompiler_ErrorAtNode(
    SQCompiler* self, const SQExpNode* pNode, const char* pszFmt, ...)
{
    va_list ap;
    va_start(ap, pszFmt);
    self->m_nLine = (s32)(pNode->m_nPackedPos & 0x3fffffU);
    self->m_nColumn = (s32)(pNode->m_nPackedPos >> 22);
    SQCompiler_ErrorV_Ext(self, pszFmt, ap);
}

// @decomp va=0x141074b30 symbol=SQCompiler_ParseRootStatement status=cleaned name=SQCompiler::ParseRootStatement subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_ParseRootStatement(SQCompiler* self)
{
    self->m_nToken = SQLexer_Lex(self->m_Lexer);
    SQCompiler_ParseStatementWithTable(self, self->m_pVM->m_pSharedState->m_pRootTable);
}

// @decomp va=0x141079990 symbol=SQCompiler_IsValidAssignTarget status=cleaned name=SQCompiler::IsValidAssignTarget subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool SQCompiler_IsValidAssignTarget(
    SQCompiler* self, const SQExpNode* pNode, const SQExpNode* pChild)
{
    s32 nOp = pNode->m_nOp;
    if (nOp >= 3)
    {
        if (nOp > 4)
        {
            if (nOp == 0x18 || (u32)(nOp - 0x1b) <= 2U)
            {
                return pChild == pNode->m_pChildren[0];
            }
            return false;
        }
        return pNode->m_nSubOp == 0x25 || pNode->m_nSubOp == 0x28;
    }
    return false;
}

// @decomp va=0x141079a90 symbol=SQCompiler_UnwrapCastExpr status=cleaned name=SQCompiler::UnwrapCastExpr subsys=audio_and_miles
extern "C" DECOMP_NOINLINE SQExpNode* SQCompiler_UnwrapCastExpr(
    SQCompiler* self, SQExpNode* pParent, SQExpNode* pNode)
{
    while (pNode->m_nOp != 0x13)
    {
        if (pNode->m_nOp != 0x14)
        {
            goto failed;
        }
        pParent = pNode;
        pNode = pNode->m_pChildren[0];
    }
    if (pNode->m_pType->m_nKind == 3)
    {
    failed:
        return nullptr;
    }
    pParent->m_pChildren[0] = pNode->m_pChildren[0];
    return pNode;
}

// @decomp va=0x141068cb0 symbol=SQFuncState_EmitInstruction status=cleaned name=SQFuncState::EmitInstruction subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQFuncState_EmitInstruction(
    SQFuncState* self, s32 nOp, s32 nArg0, s32 nArg1, u16 nArg2, u16 nArg3)
{
    SQInstruction instr;
    instr.m_nArg2 = nArg2;
    instr.m_nArg3 = nArg3;
    instr.m_nOp = nOp;
    instr.m_nArg0 = nArg0;
    instr.m_nArg1 = nArg1;
    SQFuncState_AddInstruction(self, &instr);
}

// @decomp va=0x141068f60 symbol=SQCompiler_ErrorV status=cleaned name=SQCompiler::ErrorV subsys=audio_and_miles
extern "C" DECOMP_NOINLINE __declspec(noreturn) void SQCompiler_ErrorV(
    SQCompiler* self, const char* pszFmt, va_list ap)
{
    C_vsprintf(g_szSQCompilerErrBuf, pszFmt, ap);
    self->m_pszLastError = g_szSQCompilerErrBuf;
    CRT_longjmp(self->m_JmpBuf, 1);
}

// @decomp va=0x141069310 symbol=SQCompiler_SkipIdentifier status=cleaned name=SQCompiler::SkipIdentifier subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_SkipIdentifier(SQCompiler* self)
{
    if (self->m_nToken != 0x102 && self->m_nToken != 0x136)
    {
        char szBuf[128];
        SQCompiler_Error_Ext(self, "expected identifier, found %s", SQCompiler_GetTokenName(self, szBuf));
    }
    self->m_nToken = SQLexer_Lex(self->m_Lexer);
}

// @decomp va=0x14106ec30 symbol=SQCompiler_HandleStructToken status=cleaned name=SQCompiler::HandleStructToken subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* SQCompiler_HandleStructToken(SQCompiler* self, bool bLocal)
{
    self->m_nToken = SQLexer_Lex(self->m_Lexer);
    if (self->m_nToken == '{')
    {
        void* pStruct = SQCompiler_ParseStructBody(self, 0, true, bLocal);
        if (self->m_nToken == 0x11d)
        {
            SQCompiler_Error_Ext(self, "Cannot use unnamed structs as function return types");
        }
        return SQCompiler_FinishStructDecl(self, pStruct, true, bLocal);
    }
    return SQCompiler_ParseStruct(self, true, false, bLocal);
}

// @decomp va=0x141069280 symbol=SQCompiler_ExpectIdentifier status=cleaned name=SQCompiler::ExpectIdentifier subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_ExpectIdentifier(
    SQCompiler* self, SQTokenIdent* pOut)
{
    if (self->m_nToken != 0x102 && self->m_nToken != 0x136)
    {
        char szBuf[128];
        SQCompiler_Error_Ext(self, "expected identifier, found %s", SQCompiler_GetTokenName(self, szBuf));
    }
    SQObject strObj;
    pOut->m_Obj = *SQFuncState_CreateString(self->m_pFuncState, &strObj, self->m_pszTokenStr, -1);
    pOut->m_nLine = self->m_nLine;
    pOut->m_nColumn = self->m_nColumn;
    self->m_nToken = SQLexer_Lex(self->m_Lexer);
}
