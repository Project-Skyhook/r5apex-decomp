// Squirrel bindings for DataTable cell access and column queries.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct SQObjDT
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        s64 m_iVal;
        f32 m_fVal;
        const char* m_pszVal;
        struct
        {
            u8 _pad[0x40];
            char m_szData[1];
        }* m_pString;
    };
};

struct SQSharedStateDT
{
    u8 _pad00[0x4428];
    void* m_pErrorContext;
    s32 m_nAllocBucket;
    u32 _pad4434;
    s32 m_nErrorFlag;
};

struct HSQUIRRELVM_DT
{
    u8 _pad00[0x58];
    SQObjDT* m_pStackBase;
    SQSharedStateDT* m_pSharedState;
};

struct DataTableColDT
{
    u8 _pad00[0x08];
    s32 m_nType;   // +0x08
    s32 m_nOffset; // +0x0c
};

struct DataTableDT
{
    u32 m_nColumnCount;       // +0x00
    s32 m_nRowCount;          // +0x04
    DataTableColDT* m_pCols;  // +0x08
    u8* m_pRowData;           // +0x10
    u8 _pad18[0x08];
    s32 m_nRowStride;         // +0x20
};

extern "C" {
extern const char* g_pszDataTableColTypeNames[]; // 0x14131b080

void* DataTable_GetCellPtr_140b75810(HSQUIRRELVM_DT* v, s32 expectedType, s32 altType);
DataTableDT* DataTable_GetFromSQ_1407f1b40(HSQUIRRELVM_DT* v);
s32 DataTable_FindStringRow_140841f60(DataTableDT* pTable, s32 colIdx, const char* pszVal);
void ScriptError_1408ddb70(const char* pszFmt, ...);
void SQ_ThrowVMError_141055b50(void* pErrCtx, HSQUIRRELVM_DT* v);
void sq_pushbool_141061cd0(HSQUIRRELVM_DT* v, u32 bVal);
void sq_pushinteger_141061c70(HSQUIRRELVM_DT* v, s32 nVal);
void sq_pushfloat_141061da0(HSQUIRRELVM_DT* v, f32 flVal);
void sq_pushvector_141061d30(HSQUIRRELVM_DT* v, const void* pVec);
void sq_pushstring_141061a50(HSQUIRRELVM_DT* v, const char* pszStr, s32 nLen);
void sq_pushasset_141061b50(HSQUIRRELVM_DT* v, const char* pszStr, s32 nLen);
}

static FORCEINLINE s32 FinishDT(HSQUIRRELVM_DT* v, s32 nRet)
{
    SQSharedStateDT* pSS = v->m_pSharedState;
    if (pSS->m_nErrorFlag == 0)
        return nRet;
    SQ_ThrowVMError_141055b50(pSS->m_pErrorContext, v);
    return -1;
}

static FORCEINLINE s32 ReadIntArg(const SQObjDT* pArg)
{
    return (pArg->m_nType == 0x5000002) ? static_cast<s32>(pArg->m_iVal) : static_cast<s32>(pArg->m_fVal);
}

static FORCEINLINE f32 ReadFloatArg(const SQObjDT* pArg)
{
    return (pArg->m_nType == 0x5000004) ? pArg->m_fVal : static_cast<f32>(static_cast<s32>(pArg->m_iVal));
}

static FORCEINLINE DataTableDT* GetCheckedTableAndCol(HSQUIRRELVM_DT* v, u32* pOutCol, SQObjDT** pOutArgs)
{
    DataTableDT* pTable = DataTable_GetFromSQ_1407f1b40(v);
    if (!pTable)
        return nullptr;
    SQObjDT* args = v->m_pStackBase;
    u32 col = static_cast<u32>(ReadIntArg(&args[2]));
    if (col >= pTable->m_nColumnCount)
    {
        ScriptError_1408ddb70("Column index %d is past the end of the data table (%d columns)", col, pTable->m_nColumnCount);
        return nullptr;
    }
    *pOutCol = col;
    *pOutArgs = args;
    return pTable;
}

static FORCEINLINE s32 SearchBoolCol(DataTableDT* pTable, DataTableColDT* pCols, s32 col, bool needle)
{
    const u8* pCur = pTable->m_pRowData + pCols[col].m_nOffset;
    s32 rowCount = pTable->m_nRowCount;
    for (s32 i = 0; i < rowCount; ++i)
    {
        if (*reinterpret_cast<const bool*>(pCur) == needle)
            return i;
        pCur += pTable->m_nRowStride;
    }
    return -1;
}

template <typename Pred>
static FORCEINLINE s32 SearchIntCol(DataTableDT* pTable, DataTableColDT* pCols, s32 col, Pred pred)
{
    const u8* pCur = pTable->m_pRowData + pCols[col].m_nOffset;
    s32 rowCount = pTable->m_nRowCount;
    for (s32 i = 0; i < rowCount; ++i)
    {
        if (pred(*reinterpret_cast<const s32*>(pCur)))
            return i;
        pCur += pTable->m_nRowStride;
    }
    return -1;
}

template <typename Pred>
static FORCEINLINE s32 SearchFloatCol(DataTableDT* pTable, DataTableColDT* pCols, s32 col, Pred pred)
{
    const u8* pCur = pTable->m_pRowData + pCols[col].m_nOffset;
    s32 rowCount = pTable->m_nRowCount;
    for (s32 i = 0; i < rowCount; ++i)
    {
        if (pred(*reinterpret_cast<const f32*>(pCur)))
            return i;
        pCur += pTable->m_nRowStride;
    }
    return -1;
}

// @decomp va=0x140842320 symbol=SQ_ClientDataTable_FindRowBool status=cleaned name=SQ_ClientDataTable_FindRowBool subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowBool(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 0 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_pszDataTableColTypeNames[colType], g_pszDataTableColTypeNames[0]);
            nRet = -1;
        }
        else
        {
            bool needle = (static_cast<s32>(v->m_pStackBase[3].m_iVal) != 0);
            sq_pushinteger_141061c70(v, SearchBoolCol(pTable, pCols, col, needle));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842420 symbol=SQ_ClientDataTable_FindRowIntEq status=cleaned name=SQ_ClientDataTable_FindRowIntEq subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowIntEq(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 1 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_pszDataTableColTypeNames[colType], g_pszDataTableColTypeNames[1]);
            nRet = -1;
        }
        else
        {
            s32 needle = ReadIntArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchIntCol(pTable, pCols, col, [needle](s32 x) { return x == needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842530 symbol=SQ_ClientDataTable_FindRowIntLE status=cleaned name=SQ_ClientDataTable_FindRowIntLE subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowIntLE(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 1 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_pszDataTableColTypeNames[colType], g_pszDataTableColTypeNames[1]);
            nRet = -1;
        }
        else
        {
            s32 needle = ReadIntArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchIntCol(pTable, pCols, col, [needle](s32 x) { return x <= needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842640 symbol=SQ_ClientDataTable_FindRowIntGE status=cleaned name=SQ_ClientDataTable_FindRowIntGE subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowIntGE(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 1 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_pszDataTableColTypeNames[colType], g_pszDataTableColTypeNames[1]);
            nRet = -1;
        }
        else
        {
            s32 needle = ReadIntArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchIntCol(pTable, pCols, col, [needle](s32 x) { return x >= needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842750 symbol=SQ_ClientDataTable_FindRowFloatEq status=cleaned name=SQ_ClientDataTable_FindRowFloatEq subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowFloatEq(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 2 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_pszDataTableColTypeNames[colType], g_pszDataTableColTypeNames[2]);
            nRet = -1;
        }
        else
        {
            f32 needle = ReadFloatArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchFloatCol(pTable, pCols, col, [needle](f32 x) { return x == needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842870 symbol=SQ_ClientDataTable_FindRowFloatLE status=cleaned name=SQ_ClientDataTable_FindRowFloatLE subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowFloatLE(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 2 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_pszDataTableColTypeNames[colType], g_pszDataTableColTypeNames[2]);
            nRet = -1;
        }
        else
        {
            f32 needle = ReadFloatArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchFloatCol(pTable, pCols, col, [needle](f32 x) { return x <= needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842980 symbol=SQ_ClientDataTable_FindRowFloatGE status=cleaned name=SQ_ClientDataTable_FindRowFloatGE subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowFloatGE(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 2 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_pszDataTableColTypeNames[colType], g_pszDataTableColTypeNames[2]);
            nRet = -1;
        }
        else
        {
            f32 needle = ReadFloatArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchFloatCol(pTable, pCols, col, [needle](f32 x) { return x >= needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

static FORCEINLINE s32 SearchVecCol(DataTableDT* pTable, DataTableColDT* pCols, s32 col, const f32* pTarget)
{
    const u8* pCur = pTable->m_pRowData + pCols[col].m_nOffset;
    s32 rowCount = pTable->m_nRowCount;
    for (s32 i = 0; i < rowCount; ++i)
    {
        const f32* pVec = *reinterpret_cast<const f32* const*>(pCur);
        if (pVec[0] == pTarget[0] && pVec[1] == pTarget[1] && pVec[2] == pTarget[2])
            return i;
        pCur += pTable->m_nRowStride;
    }
    return -1;
}

// @decomp va=0x140842a90 symbol=SQ_ClientDataTable_FindRowVectorEq status=cleaned name=SQ_ClientDataTable_FindRowVectorEq subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowVectorEq(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 3 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_pszDataTableColTypeNames[colType], g_pszDataTableColTypeNames[3]);
            nRet = -1;
        }
        else
        {
            sq_pushinteger_141061c70(v, SearchVecCol(pTable, pCols, col, reinterpret_cast<const f32*>(&args[3].m_nPad)));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842bb0 symbol=SQ_ClientDataTable_FindRowString status=cleaned name=SQ_ClientDataTable_FindRowString subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowString(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        s32 colType = pTable->m_pCols[col].m_nType;
        if (colType != 4 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_pszDataTableColTypeNames[colType], g_pszDataTableColTypeNames[4]);
            nRet = -1;
        }
        else
        {
            sq_pushinteger_141061c70(v, DataTable_FindStringRow_140841f60(pTable, col, args[3].m_pString->m_szData));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842c80 symbol=SQ_ClientDataTable_FindRowAsset status=cleaned name=SQ_ClientDataTable_FindRowAsset subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowAsset(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        s32 colType = pTable->m_pCols[col].m_nType;
        if (colType != 5 && colType != 6)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_pszDataTableColTypeNames[colType], g_pszDataTableColTypeNames[5]);
            nRet = -1;
        }
        else
        {
            sq_pushinteger_141061c70(v, DataTable_FindStringRow_140841f60(pTable, col, args[3].m_pString->m_szData));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}
