// Source Engine: Animation/entity data table cell accessor and 64-bit mask array helper.
#include "tier0/platform.h"

struct DataTableCol_AN
{
    u8 pad_00[0x08];
    s32 m_nType;            // +0x08
    s32 m_nOffset;          // +0x0c
};
static_assert(sizeof(DataTableCol_AN) == 0x10, "DataTableCol_AN size");

struct DataTable_AN
{
    u32 m_nNumCols;         // +0x00
    u32 m_nNumRows;         // +0x04
    DataTableCol_AN* m_pCols; // +0x08
    u8* m_pData;            // +0x10
    u8 pad_18[0x08];
    s32 m_nRowStride;       // +0x20
};

struct SQObjectRefObj_AN
{
    void* vtbl;
    u32 m_nRefCount;
};

struct SQObjectRefVTable_AN
{
    void* pad_00;
    void (*Release)(SQObjectRefObj_AN*);
};

struct SQObject_AN
{
    u32 m_Type;
    u32 m_Pad;
    union
    {
        s32 m_Integer;
        f32 m_Float;
        SQObjectRefObj_AN* m_pRef;
        u64 m_Raw;
    };
};
static_assert(sizeof(SQObject_AN) == 0x10, "SQObject_AN size");

struct HSQUIRRELVM_DT_AN
{
    u8 pad_00[0x58];
    SQObject_AN* m_pStackBase;
};

struct HSQUIRRELVM_Arr_AN
{
    u8 pad_00[0x78];
    u32 m_nTop;             // +0x78
    u8 pad_7c[0x88 - 0x7c];
    SQObject_AN* m_pStack;  // +0x88
};

struct MaskSource_AN
{
    u8 pad_00[0x9e8];
    u64 m_Mask;             // +0x9e8
};

extern "C" const char* g_DataTableTypeNames_14131B080[];
extern "C" DataTable_AN* DataTable_FromStack_1407F1B40(HSQUIRRELVM_DT_AN* vm);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void SQ_NewArray_141062040(HSQUIRRELVM_Arr_AN* vm, s32 initialCap);
extern "C" void SQ_ArrayAppend_1410621F0(HSQUIRRELVM_Arr_AN* vm, s32 idx);

static FORCEINLINE u32 GetSQInt_AN(const SQObject_AN& obj)
{
    return static_cast<u32>((obj.m_Type == 0x05000002u) ? obj.m_Integer : static_cast<s32>(obj.m_Float));
}

// Validates row, column, and column type before returning a pointer into the data table row buffer.
// @decomp va=0x1407f1dd0 symbol=DataTable_GetCellPtr_1407F1DD0 status=cleaned name=sub_1407f1dd0 subsys=animation
extern "C" DECOMP_NOINLINE u8* DataTable_GetCellPtr_1407F1DD0(HSQUIRRELVM_DT_AN* vm, s32 expectedType, s32 altType)
{
    DataTable_AN* dt = DataTable_FromStack_1407F1B40(vm);
    if (!dt)
        return nullptr;
    u32 row = GetSQInt_AN(vm->m_pStackBase[2]);
    u32 col = GetSQInt_AN(vm->m_pStackBase[3]);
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
    DataTableCol_AN& colDef = dt->m_pCols[col];
    if (colDef.m_nType != expectedType && colDef.m_nType != altType)
    {
        Warning_1408DDB70("Column index %d is type \"%s\"; can't return requested type \"%s\"",
            col, g_DataTableTypeNames_14131B080[colDef.m_nType], g_DataTableTypeNames_14131B080[expectedType]);
        return nullptr;
    }
    return dt->m_pData + static_cast<u32>(dt->m_nRowStride * row) + colDef.m_nOffset;
}

// Pushes the indices of all set bits in a 64-bit entity mask into a new Squirrel array.
// @decomp va=0x1407dc770 symbol=MaskSource_PushBitsArray_1407DC770 status=cleaned name=sub_1407dc770 subsys=animation
extern "C" DECOMP_NOINLINE s32 MaskSource_PushBitsArray_1407DC770(MaskSource_AN* self, HSQUIRRELVM_Arr_AN* vm)
{
    SQ_NewArray_141062040(vm, 0);
    for (u32 i = 0; i < 64; ++i)
    {
        if ((self->m_Mask & (1ull << i)) != 0)
        {
            SQObject_AN obj;
            obj.m_Type = 0x05000002u;
            obj.m_Pad = 0;
            obj.m_Raw = 0;
            obj.m_Integer = static_cast<s32>(i);

            u32 top = vm->m_nTop;
            vm->m_nTop = top + 1;
            SQObject_AN* dst = &vm->m_pStack[top];
            if (dst->m_Type & 0x08000000u)
            {
                SQObjectRefObj_AN* oldRef = dst->m_pRef;
                *dst = obj;
                if (--oldRef->m_nRefCount == 0)
                    reinterpret_cast<SQObjectRefVTable_AN*>(oldRef->vtbl)->Release(oldRef);
            }
            else
            {
                *dst = obj;
            }
            SQ_ArrayAppend_1410621F0(vm, -2);
        }
    }
    return 1;
}
