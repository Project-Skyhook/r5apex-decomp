// Source Engine Tier1: KeyValues, StrTools, GenericHash, CUtlBuffer,
// CUtlString, CUtlSymbol, ConVar & CvarQuery

#include "tier0/platform.h"

// ============================================================================
// Interfaces & Data Structures
// ============================================================================

struct ConVarData_t
{
    u8            m_pad00[0x28];
    const char*   m_pszUsageString;    // +0x28
    char*         m_pszOverrideSchema; // +0x30
    u8            m_pad38[0x10];
    ConVarData_t* m_pParent;           // +0x48
};

struct IKeyValuesSystem
{
    virtual void        Slot00() = 0;
    virtual void        Slot01() = 0;
    virtual void        FreeKeyValuesMemory(void* pMem) = 0;                                         // +0x10
    virtual void        Slot03() = 0;
    virtual const char* GetStringForSymbol(int symbol) = 0;                                          // +0x20
    virtual void        Slot05() = 0;
    virtual void        Slot06() = 0;
    virtual void        Slot07() = 0;
    virtual void        Slot08() = 0;
    virtual void        Slot09() = 0;
    virtual int         GetSymbolForStringCaseSensitive(int* pCaseInsensitive, const char* name, bool bCreate) = 0; // +0x50
};

struct KeyValues_t
{
    u32          m_iKeyName;                 // +0x00
    u32          m_pad04;                    // +0x04
    char*        m_sValue;                   // +0x08
    wchar_t*     m_wsValue;                  // +0x10
    union
    {
        int      m_iValue;                   // +0x18
        float    m_flValue;                  // +0x18
        void*    m_pValue;                   // +0x18
        u8       m_Color[4];                 // +0x18
    };
    u8           m_pad20[8];                 // +0x20
    s8           m_iDataType;                // +0x28
    u8           m_bHasEscapeSequences;      // +0x29
    u16          m_iKeyNameCaseSensitive2;   // +0x2A
    u32          m_pad2C;                    // +0x2C
    KeyValues_t* m_pPeer;                    // +0x30
    KeyValues_t* m_pSub;                     // +0x38
    KeyValues_t* m_pChain;                   // +0x40
};

struct CUtlBuffer_t
{
    u8*  m_pMemory;          // +0x00
    s64  m_nAllocationCount; // +0x08
    s64  m_nGrowSize;        // +0x10
    s64  m_Get;              // +0x18
    s64  m_Put;              // +0x20
    u8   m_Error;            // +0x28
    u8   m_Flags;            // +0x29
    u8   m_Reserved;         // +0x2A
    u8   m_pad2B;            // +0x2B
    int  m_nTab;             // +0x2C
    s64  m_nMaxPut;          // +0x30
    s64  m_nOffset;          // +0x38
};

struct CUtlString_t
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    s64 m_nActualLength;    // +0x18
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern void* g_ICvarQueryVtable;
extern u8    g_KeyValuesSystem[64];
extern void* g_pUtlSymbolTable;

extern void         SizedDelete(void* ptr, size_t size);
extern KeyValues_t* KeyValues_FindKey(KeyValues_t* self, const char* keyName, bool bCreate);
extern void         KeyValues_RemoveEverything(KeyValues_t* self);
extern KeyValues_t* KeyValues_MakeCopy(const KeyValues_t* self);
extern void         UtlSymbolTable_EnsureInit();
extern const char*  UtlSymbolTable_GetString(void* pTable, const u16* pSym);
extern void         Engine_strncpy(char* dst, const char* src, s64 maxLen);
extern void*        Engine_memcpy(void* dst, const void* src, s64 size);
extern void*        Engine_memmove(void* dst, const void* src, s64 size);
extern void         UtlMemory_Grow(void* self, s64 num);
extern void         UtlMemory_SetExternalBuffer(void* self, void* pMemory, s64 nSize);
extern bool         CUtlBuffer_CheckGet(CUtlBuffer_t* self, s64 nSize);
extern void         CUtlBuffer_AddNullTermination(CUtlBuffer_t* self, s64 nPut);
extern int          Engine_atoi(const char* s);
extern int          Engine_wtoi(const wchar_t* s);
}

// ============================================================================
// CCvarQuery & CEmptyConVar
// ============================================================================

// @decomp va=0x1401e3130 symbol=CDefaultCvarQuery_ScalarDtor status=cleaned name=CDefaultCvarQuery::`scalar deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* CDefaultCvarQuery_ScalarDtor(void** self, u32 flags)
{
    *self = &g_ICvarQueryVtable;
    if (flags & 1)
    {
        SizedDelete(self, 8);
    }
    return self;
}

// @decomp va=0x140211b80 symbol=CCvarQuery_VectorDtor status=cleaned name=CCvarQuery::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* CCvarQuery_VectorDtor(void** self, u32 flags)
{
    *self = &g_ICvarQueryVtable;
    if (flags & 1)
    {
        SizedDelete(self, 0x10);
    }
    return self;
}

// @decomp va=0x14046fec0 symbol=CEmptyConVar_GetUsageText status=cleaned name=CEmptyConVar::vfunc_8 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CEmptyConVar_GetUsageText(const ConVarData_t* self)
{
    ConVarData_t* pParent = self->m_pParent;
    if (pParent->m_pszOverrideSchema)
        return pParent->m_pszOverrideSchema;
    return pParent->m_pszUsageString;
}

// ============================================================================
// StrTools & GenericHash
// ============================================================================

// @decomp va=0x14047c3b0 symbol=V_wcslen status=cleaned name=V_wcslen subsys=engine_core
extern "C" DECOMP_NOINLINE size_t V_wcslen(const u16* pStr)
{
    size_t len = (size_t)-1;
    do
    {
        ++len;
    } while (pStr[len] != 0);
    return len;
}

// @decomp va=0x14047ca90 symbol=V_strncpy status=cleaned name=V_strncpy subsys=engine_core
extern "C" DECOMP_NOINLINE void V_strncpy(char* pDest, const char* pSrc, s64 maxLen)
{
    Engine_strncpy(pDest, pSrc, maxLen);
    if (maxLen > 0)
    {
        pDest[maxLen - 1] = '\0';
    }
}

// @decomp va=0x140472670 symbol=MurmurHash2 status=cleaned name=MurmurHash2 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 MurmurHash2(const void* key, s64 len, u32 seed)
{
    const u32 m = 0x5bd1e995;
    u32 h = seed ^ (u32)len;
    const u8* data = (const u8*)key;

    while (len >= 4)
    {
        u32 k = *(const u32*)data;
        k *= m;
        k ^= k >> 24;
        k *= m;

        h *= m;
        h ^= k;

        data += 4;
        len -= 4;
    }

    switch (len)
    {
    case 3:
        h ^= (u32)data[2] << 16;
    case 2:
        h ^= (u32)data[1] << 8;
    case 1:
        h ^= data[0];
        h *= m;
    }

    h ^= h >> 13;
    h *= m;
    h ^= h >> 15;
    return h;
}

// ============================================================================
// KeyValues
// ============================================================================

// @decomp va=0x140473320 symbol=KeyValues_GetName status=cleaned name=KeyValues::GetName subsys=engine_core
extern "C" DECOMP_NOINLINE const char* KeyValues_GetName(const KeyValues_t* self)
{
    if (self)
    {
        int sym = ((int)self->m_iKeyNameCaseSensitive2 << 8) | ((const u8*)self)[3];
        return ((IKeyValuesSystem*)g_KeyValuesSystem)->GetStringForSymbol(sym);
    }
    return "";
}

// @decomp va=0x140475310 symbol=KeyValues_SetName status=cleaned name=KeyValues::SetName subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_SetName(KeyValues_t* self, const char* setName)
{
    int hCaseSensitive = -1;
    int hCaseInsensitive = ((IKeyValuesSystem*)g_KeyValuesSystem)->GetSymbolForStringCaseSensitive(&hCaseSensitive, setName, true);
    self->m_iKeyName = (self->m_iKeyName & 0xFF000000) | (hCaseSensitive & 0x00FFFFFF);
    ((u8*)self)[3] = (u8)hCaseInsensitive;
    self->m_iKeyNameCaseSensitive2 = (u16)(hCaseInsensitive >> 8);
}

// @decomp va=0x140475210 symbol=KeyValues_SetInt status=cleaned name=KeyValues::SetInt subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_SetInt(KeyValues_t* self, const char* keyName, int value)
{
    KeyValues_t* pKey = KeyValues_FindKey(self, keyName, true);
    if (pKey)
    {
        pKey->m_iValue = value;
        pKey->m_iDataType = 2;
    }
}

// @decomp va=0x1404748f0 symbol=KeyValues_GetInt status=cleaned name=KeyValues::GetInt subsys=engine_core
extern "C" DECOMP_NOINLINE int KeyValues_GetInt(KeyValues_t* self, const char* keyName, int defaultValue)
{
    KeyValues_t* dat = KeyValues_FindKey(self, keyName, false);
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1:
            return Engine_atoi(dat->m_sValue);
        case 3:
            return (int)dat->m_flValue;
        case 5:
            return Engine_wtoi(dat->m_wsValue);
        case 7:
            return 0;
        default:
            return dat->m_iValue;
        }
    }
    return defaultValue;
}

// @decomp va=0x140474890 symbol=KeyValues_RemoveSubKey status=cleaned name=KeyValues::RemoveSubKey subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_RemoveSubKey(KeyValues_t* self, KeyValues_t* subKey)
{
    if (!subKey)
        return;
    if (self->m_pSub == subKey)
    {
        self->m_pSub = subKey->m_pPeer;
    }
    else
    {
        KeyValues_t* kv = self->m_pSub;
        while (kv->m_pPeer)
        {
            if (kv->m_pPeer == subKey)
            {
                kv->m_pPeer = subKey->m_pPeer;
                break;
            }
            kv = kv->m_pPeer;
        }
    }
    subKey->m_pPeer = NULL;
}

// @decomp va=0x140475700 symbol=KeyValues_CopySubkeys status=cleaned name=KeyValues::CopySubkeys subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_CopySubkeys(const KeyValues_t* self, KeyValues_t* pParent)
{
    KeyValues_t* pPrev = NULL;
    for (KeyValues_t* sub = self->m_pSub; sub != NULL; sub = sub->m_pPeer)
    {
        KeyValues_t* dat = KeyValues_MakeCopy(sub);
        if (pPrev)
        {
            pPrev->m_pPeer = dat;
        }
        else
        {
            pParent->m_pSub = dat;
        }
        dat->m_pPeer = NULL;
        pPrev = dat;
    }
}

// @decomp va=0x1404759d0 symbol=KeyValues_Clear status=cleaned name=KeyValues::Clear subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_Clear(KeyValues_t* self)
{
    KeyValues_t* pSub = self->m_pSub;
    if (pSub)
    {
        KeyValues_RemoveEverything(pSub);
        ((IKeyValuesSystem*)g_KeyValuesSystem)->FreeKeyValuesMemory(pSub);
    }
    self->m_pSub = NULL;
    self->m_iDataType = 0;
}

// @decomp va=0x140475a30 symbol=KeyValues_deleteThis status=cleaned name=KeyValues::deleteThis subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_deleteThis(KeyValues_t* self)
{
    if (self)
    {
        KeyValues_RemoveEverything(self);
        ((IKeyValuesSystem*)g_KeyValuesSystem)->FreeKeyValuesMemory(self);
    }
}

// ============================================================================
// CUtlBuffer, CUtlString & CUtlSymbol
// ============================================================================

// @decomp va=0x14047fa30 symbol=CUtlString_SetDirect status=cleaned name=CUtlString::SetDirect subsys=engine_core
extern "C" DECOMP_NOINLINE void CUtlString_SetDirect(CUtlString_t* self, const u8* pValue, s64 nChars)
{
    s64 nLen = pValue ? nChars : 0;
    self->m_nActualLength = nLen;
    if (nLen > self->m_nAllocationCount)
    {
        UtlMemory_Grow(self, nLen - self->m_nAllocationCount);
        if (nLen > self->m_nAllocationCount)
        {
            self->m_nActualLength = self->m_nAllocationCount;
        }
    }
    s64 nCopy = self->m_nActualLength;
    if (nCopy != 0)
    {
        u8* pDest = self->m_pMemory;
        if (pDest < pValue + nLen && pDest + nCopy > pValue)
        {
            Engine_memmove(pDest, pValue, nCopy);
        }
        else
        {
            Engine_memcpy(pDest, pValue, nCopy);
        }
    }
}

// @decomp va=0x14047fed0 symbol=CUtlSymbol_String status=cleaned name=CUtlSymbol::String subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CUtlSymbol_String(const u16* self)
{
    u16 sym = *self;
    UtlSymbolTable_EnsureInit();
    return UtlSymbolTable_GetString(g_pUtlSymbolTable, &sym);
}

// @decomp va=0x14047dc40 symbol=CUtlBuffer_Get status=cleaned name=CUtlBuffer::Get subsys=engine_core
extern "C" DECOMP_NOINLINE void CUtlBuffer_Get(CUtlBuffer_t* self, void* pMem, s64 size)
{
    if (size > 0)
    {
        if (CUtlBuffer_CheckGet(self, size))
        {
            Engine_memcpy(pMem, self->m_pMemory + (self->m_Get - self->m_nOffset), size);
            self->m_Get += size;
        }
    }
}

// @decomp va=0x14047dba0 symbol=CUtlBuffer_SetExternalBuffer status=cleaned name=CUtlBuffer::SetExternalBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE void CUtlBuffer_SetExternalBuffer(CUtlBuffer_t* self, void* pMemory, s64 nSize, s64 nInitialPut, u8 nFlags)
{
    UtlMemory_SetExternalBuffer(self, pMemory, nSize);
    self->m_Put = nInitialPut;
    self->m_Get = 0;
    self->m_nTab = 0;
    self->m_Error = 0;
    self->m_nOffset = 0;
    self->m_Flags = nFlags;
    self->m_nMaxPut = -1;
    CUtlBuffer_AddNullTermination(self, nInitialPut);
}
