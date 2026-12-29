// Data table cell pointer accessor with Squirrel stack index validation.
#include "tier0/platform.h"

struct DataTableCol
{
    u8 pad_00[0x08];
    s32 m_nType;            // +0x08
    s32 m_nOffset;          // +0x0c
};
static_assert(sizeof(DataTableCol) == 0x10, "DataTableCol size");

struct DataTable
{
    u32 m_nNumCols;         // +0x00
    u32 m_nNumRows;         // +0x04
    DataTableCol* m_pCols;  // +0x08
    u8* m_pData;            // +0x10
    u8 pad_18[0x08];
    s32 m_nRowStride;       // +0x20
};

struct SQObject
{
    u32 m_Type;
    u32 m_Pad;
    union
    {
        s32 m_Integer;
        f32 m_Float;
        u64 m_Raw;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct HSQUIRRELVM_DT
{
    u8 pad_00[0x58];
    SQObject* m_pStackBase;
};

extern "C" const char* g_DataTableTypeNames_14131B080[];
extern "C" DataTable* DataTable_FromStack_140B75580(HSQUIRRELVM_DT* vm);
extern "C" void Warning_1408DDB70(const char* fmt, ...);

static FORCEINLINE u32 GetSQInt(const SQObject& obj)
{
    return static_cast<u32>((obj.m_Type == 0x05000002u) ? obj.m_Integer : static_cast<s32>(obj.m_Float));
}

// @decomp va=0x140b75810 symbol=DataTable_GetCellPtr_140B75810 status=cleaned name=DataTable_GetCellPtr subsys=particles
extern "C" DECOMP_NOINLINE u8* DataTable_GetCellPtr_140B75810(HSQUIRRELVM_DT* vm, s32 expectedType, s32 altType)
{
    DataTable* dt = DataTable_FromStack_140B75580(vm);
    if (!dt)
        return nullptr;
    u32 row = GetSQInt(vm->m_pStackBase[2]);
    u32 col = GetSQInt(vm->m_pStackBase[3]);
    if (row >= dt->m_nNumRows)
    {
        Warning_1408DDB70("Row index %d is past the end of the data table (%d rows)", row, dt->m_nNumRows);
        return nullptr;
    }
    if (col >= dt->m_nNumCols)
    {
        Warning_1408DDB70("Column index %d is past the end of the data table (%d columns)", col, dt->m_nNumCols);
        return nullptr;
    }
    DataTableCol& colDef = dt->m_pCols[col];
    if (colDef.m_nType != expectedType && colDef.m_nType != altType)
    {
        Warning_1408DDB70("Column index %d is type \"%s\"; can't return requested type \"%s\"",
            col, g_DataTableTypeNames_14131B080[colDef.m_nType], g_DataTableTypeNames_14131B080[expectedType]);
        return nullptr;
    }
    return dt->m_pData + static_cast<u32>(dt->m_nRowStride * row) + colDef.m_nOffset;
}
