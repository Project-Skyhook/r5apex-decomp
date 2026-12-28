// Source Engine Tier1: ConVar / ConCommand, CVarQuery, CUtlConversion, CExpressionEvaluator, and KeyValues

#include "tier0/platform.h"

// ============================================================================
// External engine interfaces & globals
// ============================================================================

struct ConCommandBase;

struct IConCommandBaseAccessor
{
    virtual bool RegisterConCommandBase(ConCommandBase* pVar) = 0;
};

struct ICvar
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void RegisterConCommand(ConCommandBase* pCommandBase) = 0; // +0x48
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void InstallGlobalChangeCallback(void* callback) = 0; // +0xa8
    virtual void RemoveGlobalChangeCallback(void* callback) = 0;  // +0xb0
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void InstallCVarQuery(void* pQuery) = 0;              // +0xf0
};

typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);

struct IBaseFileSystem
{
    virtual int Read(void* pOutput, size_t size, void* file) = 0;
    virtual int Write(const void* pInput, size_t size, void* file) = 0;
};

struct CUtlBuffer;
struct KeyValues;

extern "C" {
extern ICvar*                   g_pCVar;
extern IConCommandBaseAccessor* s_pAccessor;
extern int                      s_nDLLIdentifier;
extern void                     CvarQuery_GlobalChangeCallback();
extern void                     SizedDelete(void* ptr, size_t size);
extern KeyValues*               KeyValues_FindKey(KeyValues* self, const char* keyName, bool bCreate);
extern void                     KeyValues_SetStringValue(KeyValues* self, const char* value);
extern void                     UtlBuffer_Put(CUtlBuffer* self, const void* pMem, size_t size);
}

// ============================================================================
// ConCommandBase & ConCommand
// ============================================================================

struct ConCommandBase
{
    void**          m_vtable;            // +0x00
    ConCommandBase* m_pNext;             // +0x08
    bool            m_bRegistered;       // +0x10
    u8              m_pad11[7];          // +0x11
    const char*     m_pszName;           // +0x18
    const char*     m_pszHelpString;     // +0x20
    const char*     m_pszUsageString;    // +0x28
    char*           m_pszOverrideSchema; // +0x30
    int             m_nFlags;            // +0x38
    u32             m_pad3C;             // +0x3C
};

struct ConCommand : ConCommandBase
{
    void* m_fnExtraCallback;                // +0x40
    void* m_pExtraUserData;                 // +0x48
    void* m_fnCommandCallback;              // +0x50
    void* m_fnCompletionCallback;           // +0x58
    u8    m_bHasCompletionCallback : 1;     // +0x60 bit 0
    u8    m_bUsingNewCommandCallback : 1;   // +0x60 bit 1
    u8    m_bUsingCommandCallbackInterface : 1; // +0x60 bit 2
};

// @decomp va=0x14046f4b0 symbol=ConCommandBase_RemoveFlags status=cleaned name=ConCommandBase::RemoveFlags subsys=engine_core
extern "C" DECOMP_NOINLINE void ConCommandBase_RemoveFlags(ConCommandBase* self, int flags)
{
    self->m_nFlags &= ~flags;
}

// @decomp va=0x14046f3e0 symbol=ConCommandBase_GetDLLIdentifier status=cleaned name=ConCommandBase::GetDLLIdentifier subsys=engine_core
extern "C" DECOMP_NOINLINE int ConCommandBase_GetDLLIdentifier(const ConCommandBase* /*self*/)
{
    return s_nDLLIdentifier;
}

// @decomp va=0x14046f490 symbol=ConCommandBase_IsFlagSet status=cleaned name=ConCommandBase::IsFlagSet subsys=engine_core
extern "C" DECOMP_NOINLINE bool ConCommandBase_IsFlagSet(const ConCommandBase* self, int flag)
{
    return (self->m_nFlags & flag) != 0;
}

// @decomp va=0x14046fa70 symbol=ConCommand_CanAutoComplete status=cleaned name=ConCommand::CanAutoComplete subsys=engine_core
extern "C" DECOMP_NOINLINE bool ConCommand_CanAutoComplete(const ConCommand* self)
{
    return self->m_bHasCompletionCallback;
}

// @decomp va=0x14046f470 symbol=ConCommandBase_Init status=cleaned name=ConCommandBase::Init subsys=engine_core
extern "C" DECOMP_NOINLINE void ConCommandBase_Init(ConCommandBase* self)
{
    if (s_pAccessor)
    {
        s_pAccessor->RegisterConCommandBase(self);
    }
}

// @decomp va=0x14046f280 symbol=CDefaultAccessor_RegisterConCommandBase status=cleaned name=CDefaultAccessor::RegisterConCommandBase subsys=engine_core
extern "C" DECOMP_NOINLINE bool CDefaultAccessor_RegisterConCommandBase(void* /*self*/, ConCommandBase* pVar)
{
    g_pCVar->RegisterConCommand(pVar);
    return true;
}

// ============================================================================
// CCvarQuery
// ============================================================================

struct CCvarQuery
{
    void** m_vtable;       // +0x00
    bool   m_bInitialized; // +0x08
};

// @decomp va=0x140211960 symbol=CCvarQuery_Connect status=cleaned name=CCvarQuery::Connect subsys=engine_core
extern "C" DECOMP_NOINLINE bool CCvarQuery_Connect(CCvarQuery* self, CreateInterfaceFn factory)
{
    ICvar* pCvar = (ICvar*)factory("VEngineCvar007", NULL);
    if (!pCvar)
        return false;

    pCvar->InstallCVarQuery(self);
    return true;
}

// @decomp va=0x1402119a0 symbol=CCvarQuery_Init status=cleaned name=CCvarQuery::Init subsys=engine_core
extern "C" DECOMP_NOINLINE int CCvarQuery_Init(CCvarQuery* self)
{
    if (!self->m_bInitialized)
    {
        self->m_bInitialized = true;
        g_pCVar->InstallGlobalChangeCallback((void*)&CvarQuery_GlobalChangeCallback);
    }
    return 1;
}

// @decomp va=0x1402119d0 symbol=CCvarQuery_Shutdown status=cleaned name=CCvarQuery::Shutdown subsys=engine_core
extern "C" DECOMP_NOINLINE void CCvarQuery_Shutdown(CCvarQuery* self)
{
    g_pCVar->RemoveGlobalChangeCallback((void*)&CvarQuery_GlobalChangeCallback);
    self->m_bInitialized = false;
}

// ============================================================================
// CUtlNoEscConversion / CUtlCStringConversion
// ============================================================================

struct CUtlCStringConversion
{
    u8   m_pad[0x1120];
    char m_pConversion[256]; // +0x1120
};

// @decomp va=0x14047d9d0 symbol=CUtlNoEscConversion_FindConversion status=cleaned name=CUtlNoEscConversion::FindConversion subsys=engine_core
extern "C" DECOMP_NOINLINE char CUtlNoEscConversion_FindConversion(void* /*self*/, const char* /*pString*/, size_t* pLength)
{
    *pLength = 0;
    return 0;
}

// @decomp va=0x14047d9e0 symbol=CUtlCStringConversion_FindConversion status=cleaned name=CUtlCStringConversion::FindConversion subsys=engine_core
extern "C" DECOMP_NOINLINE char CUtlCStringConversion_FindConversion(const CUtlCStringConversion* self, const char* pString, size_t* pLength)
{
    char c = self->m_pConversion[(s8)pString[0]];
    *pLength = (c != 0) ? 1 : 0;
    return c;
}

// ============================================================================
// CExpressionEvaluator::FreeTree
// ============================================================================

struct ExprNode
{
    ExprNode* left;
    ExprNode* right;
    int       kind;
    int       data;
};

// @decomp va=0x140471e20 symbol=CExpressionEvaluator_FreeTree status=cleaned name=CExpressionEvaluator::FreeTree subsys=engine_core
extern "C" DECOMP_NOINLINE void CExpressionEvaluator_FreeTree(void* self, ExprNode*& pNode)
{
    if (!pNode)
        return;

    CExpressionEvaluator_FreeTree(self, pNode->left);
    CExpressionEvaluator_FreeTree(self, pNode->right);
    SizedDelete(pNode, sizeof(ExprNode));
    pNode = NULL;
}

// ============================================================================
// KeyValues
// ============================================================================

// @decomp va=0x140473b50 symbol=KeyValues_InternalWrite status=cleaned name=KeyValues::InternalWrite subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_InternalWrite(
    KeyValues* /*self*/,
    IBaseFileSystem* filesystem,
    void* f,
    CUtlBuffer* pBuf,
    const void* pData,
    size_t len)
{
    if (filesystem)
    {
        filesystem->Write(pData, len, f);
    }

    if (pBuf)
    {
        UtlBuffer_Put(pBuf, pData, len);
    }
}

// @decomp va=0x1404750c0 symbol=KeyValues_SetString status=cleaned name=KeyValues::SetString subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_SetString(KeyValues* self, const char* keyName, const char* value)
{
    KeyValues* dat = KeyValues_FindKey(self, keyName, true);
    if (dat)
    {
        KeyValues_SetStringValue(dat, value);
    }
}
