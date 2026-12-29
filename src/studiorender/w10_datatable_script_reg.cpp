// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace W10DataTableReg
{

struct ParamVec
{
    u32* m_pMemory;
    s64  m_nCapacity;
    s64  m_nCountAndGrow;
    s32  m_nSize;
    s32  m_nPad1c;
    ~ParamVec();
};

struct ScriptFuncBinding
{
    const char* m_pszScriptName;   // +0x00
    const char* m_pszFunction;     // +0x08
    const char* m_pszDescription;  // +0x10
    const char* m_pszReturnType;   // +0x18
    const char* m_pszArgTypes;     // +0x20
    u8          m_b28;             // +0x28
    u8          m_bIsStatic;       // +0x29
    u8          pad_2a[2];
    s32         m_nFlags;          // +0x2c
    const char* m_pParamTypes;     // +0x30
    s32         m_nParamCount;     // +0x38
    s32         m_nReturnType;     // +0x3c
    ParamVec    m_ParamVec;        // +0x40
    void*       m_pAdapter;        // +0x60
    ~ScriptFuncBinding();
};

} // namespace W10DataTableReg
using namespace W10DataTableReg;

extern "C"
{
    void w10dt_reg_guts(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void w10dt_ad_140841ff0();
    void w10dt_ad_140842030();
    void w10dt_ad_140842070();
    void w10dt_ad_1408420d0();
    void w10dt_ad_140842130();
    void w10dt_ad_1408421a0();
    void w10dt_ad_140842200();
    void w10dt_ad_140842260();
    void w10dt_ad_1408422c0();
    void w10dt_ad_140842320();
    void w10dt_ad_140842420();
    void w10dt_ad_140842530();
    void w10dt_ad_140842640();
    void w10dt_ad_140842750();
    void w10dt_ad_140842870();
    void w10dt_ad_140842980();
    void w10dt_ad_140842a90();
    void w10dt_ad_140842bb0();
    void w10dt_ad_140842c80();
}

// Registers the 19 shared DataTable query helpers (GetDataTable*, GetDataTableRow*) with the script VM.
// @decomp va=0x1407f1f80 symbol=RegisterDataTableScriptFunctions status=cleaned name=RegisterDataTableScriptFunctions subsys=animation
extern "C" void RegisterDataTableScriptFunctions(void* vm)
{
    {
        static ScriptFuncBinding s_dt_0;
        s_dt_0.m_b28 = 0;
        s_dt_0.m_pszDescription = "Gets the given datatable asset";
        s_dt_0.m_pszReturnType = "var";
        s_dt_0.m_nFlags = 0;
        s_dt_0.m_pszArgTypes = "asset datatablepath";
        s_dt_0.m_pszScriptName = "GetDataTable";
        s_dt_0.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatable )";
        s_dt_0.m_pAdapter = (void*)&w10dt_ad_140841ff0;
        w10dt_reg_guts(vm, &s_dt_0, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_1;
        s_dt_1.m_b28 = 0;
        s_dt_1.m_pszDescription = "Finds the column in the datatable with the given name. -1 if none";
        s_dt_1.m_pszReturnType = "int";
        s_dt_1.m_pszArgTypes = "var datatable, string columnName";
        s_dt_1.m_nFlags = 0;
        s_dt_1.m_pszScriptName = "GetDataTableColumnByName";
        s_dt_1.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableColumnByName )";
        s_dt_1.m_pAdapter = (void*)&w10dt_ad_140842030;
        w10dt_reg_guts(vm, &s_dt_1, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_2;
        s_dt_2.m_pszReturnType = "int";
        s_dt_2.m_pszDescription = "Returns the number of rows in the datatable.";
        s_dt_2.m_b28 = 0;
        s_dt_2.m_pszArgTypes = "var datatable";
        s_dt_2.m_nFlags = 0;
        s_dt_2.m_pszScriptName = "GetDatatableRowCount";
        s_dt_2.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowCount )";
        s_dt_2.m_pAdapter = (void*)&w10dt_ad_140842070;
        w10dt_reg_guts(vm, &s_dt_2, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_3;
        s_dt_3.m_b28 = 0;
        s_dt_3.m_pszDescription = "Gets a bool from the given row/column of a datatable";
        s_dt_3.m_pszArgTypes = "var datatable, int row, int column";
        s_dt_3.m_pszReturnType = "bool";
        s_dt_3.m_nFlags = 0;
        s_dt_3.m_pszScriptName = "GetDataTableBool";
        s_dt_3.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableBool )";
        s_dt_3.m_pAdapter = (void*)&w10dt_ad_1408420d0;
        w10dt_reg_guts(vm, &s_dt_3, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_4;
        s_dt_4.m_pszReturnType = "int";
        s_dt_4.m_pszDescription = "Gets an int from the given row/column of a datatable";
        s_dt_4.m_pszArgTypes = "var datatable, int row, int column";
        s_dt_4.m_pszScriptName = "GetDataTableInt";
        s_dt_4.m_b28 = 0;
        s_dt_4.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableInt )";
        s_dt_4.m_nFlags = 0;
        s_dt_4.m_pAdapter = (void*)&w10dt_ad_140842130;
        w10dt_reg_guts(vm, &s_dt_4, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_5;
        s_dt_5.m_pszArgTypes = "var datatable, int row, int column";
        s_dt_5.m_pszDescription = "Gets a float from the given row/column of a datatable";
        s_dt_5.m_b28 = 0;
        s_dt_5.m_pszReturnType = "float";
        s_dt_5.m_nFlags = 0;
        s_dt_5.m_pszScriptName = "GetDataTableFloat";
        s_dt_5.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableFloat )";
        s_dt_5.m_pAdapter = (void*)&w10dt_ad_1408421a0;
        w10dt_reg_guts(vm, &s_dt_5, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_6;
        s_dt_6.m_pszArgTypes = "var datatable, int row, int column";
        s_dt_6.m_pszDescription = "Gets a vector from the given row/column of a datatable";
        s_dt_6.m_b28 = 0;
        s_dt_6.m_pszReturnType = "vector";
        s_dt_6.m_nFlags = 0;
        s_dt_6.m_pszScriptName = "GetDataTableVector";
        s_dt_6.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableVector )";
        s_dt_6.m_pAdapter = (void*)&w10dt_ad_140842200;
        w10dt_reg_guts(vm, &s_dt_6, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_7;
        s_dt_7.m_pszArgTypes = "var datatable, int row, int column";
        s_dt_7.m_pszDescription = "Gets a string from the given row/column of a datatable";
        s_dt_7.m_b28 = 0;
        s_dt_7.m_pszReturnType = "string";
        s_dt_7.m_nFlags = 0;
        s_dt_7.m_pszScriptName = "GetDataTableString";
        s_dt_7.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableString )";
        s_dt_7.m_pAdapter = (void*)&w10dt_ad_140842260;
        w10dt_reg_guts(vm, &s_dt_7, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_8;
        s_dt_8.m_pszArgTypes = "var datatable, int row, int column";
        s_dt_8.m_pszDescription = "Gets an asset from the given row/column of a datatable";
        s_dt_8.m_b28 = 0;
        s_dt_8.m_pszReturnType = "asset";
        s_dt_8.m_nFlags = 0;
        s_dt_8.m_pszScriptName = "GetDataTableAsset";
        s_dt_8.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableAsset )";
        s_dt_8.m_pAdapter = (void*)&w10dt_ad_1408422c0;
        w10dt_reg_guts(vm, &s_dt_8, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_9;
        s_dt_9.m_pszReturnType = "int";
        s_dt_9.m_pszDescription = "Finds and returns the first row of the datatable for which the bool in the given column matches the given value. -1 if none";
        s_dt_9.m_b28 = 0;
        s_dt_9.m_pszArgTypes = "var datatable, int column, bool value";
        s_dt_9.m_nFlags = 0;
        s_dt_9.m_pszScriptName = "GetDataTableRowMatchingBoolValue";
        s_dt_9.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingBoolValue )";
        s_dt_9.m_pAdapter = (void*)&w10dt_ad_140842320;
        w10dt_reg_guts(vm, &s_dt_9, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_10;
        s_dt_10.m_pszReturnType = "int";
        s_dt_10.m_pszDescription = "Finds and returns the first row of the datatable for which the int in the given column matches the given value. -1 if none";
        s_dt_10.m_pszArgTypes = "var datatable, int column, int value";
        s_dt_10.m_pszScriptName = "GetDataTableRowMatchingIntValue";
        s_dt_10.m_b28 = 0;
        s_dt_10.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingIntValue )";
        s_dt_10.m_nFlags = 0;
        s_dt_10.m_pAdapter = (void*)&w10dt_ad_140842420;
        w10dt_reg_guts(vm, &s_dt_10, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_11;
        s_dt_11.m_pszReturnType = "int";
        s_dt_11.m_pszDescription = "Finds and returns the first row of the datatable for which the int in the given column is less than or equal to the given value. -1 if none";
        s_dt_11.m_pszArgTypes = "var datatable, int column, int value";
        s_dt_11.m_pszScriptName = "GetDataTableRowLessThanOrEqualToIntValue";
        s_dt_11.m_b28 = 0;
        s_dt_11.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowLessThanOrEqualToIntValue )";
        s_dt_11.m_nFlags = 0;
        s_dt_11.m_pAdapter = (void*)&w10dt_ad_140842530;
        w10dt_reg_guts(vm, &s_dt_11, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_12;
        s_dt_12.m_pszReturnType = "int";
        s_dt_12.m_pszDescription = "Finds and returns the first row of the datatable for which the int in the given column is greater than or equal to the given value. -1 if none";
        s_dt_12.m_pszArgTypes = "var datatable, int column, int value";
        s_dt_12.m_pszScriptName = "GetDataTableRowGreaterThanOrEqualToIntValue";
        s_dt_12.m_b28 = 0;
        s_dt_12.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowGreaterThanOrEqualToIntValue )";
        s_dt_12.m_nFlags = 0;
        s_dt_12.m_pAdapter = (void*)&w10dt_ad_140842640;
        w10dt_reg_guts(vm, &s_dt_12, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_13;
        s_dt_13.m_pszReturnType = "int";
        s_dt_13.m_pszDescription = "Finds and returns the first row of the datatable for which the float in the given column matches the given value. -1 if none";
        s_dt_13.m_pszArgTypes = "var datatable, int column, float value";
        s_dt_13.m_pszScriptName = "GetDataTableRowMatchingFloatValue";
        s_dt_13.m_b28 = 0;
        s_dt_13.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingFloatValue )";
        s_dt_13.m_nFlags = 0;
        s_dt_13.m_pAdapter = (void*)&w10dt_ad_140842750;
        w10dt_reg_guts(vm, &s_dt_13, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_14;
        s_dt_14.m_pszReturnType = "int";
        s_dt_14.m_pszDescription = "Finds and returns the first row of the datatable for which the float in the given column is less than or equal to the given value. -1 if none";
        s_dt_14.m_pszArgTypes = "var datatable, int column, float value";
        s_dt_14.m_pszScriptName = "GetDataTableRowLessThanOrEqualToFloatValue";
        s_dt_14.m_b28 = 0;
        s_dt_14.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowLessThanOrEqualToFloatValue )";
        s_dt_14.m_nFlags = 0;
        s_dt_14.m_pAdapter = (void*)&w10dt_ad_140842870;
        w10dt_reg_guts(vm, &s_dt_14, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_15;
        s_dt_15.m_pszReturnType = "int";
        s_dt_15.m_pszDescription = "Finds and returns the first row of the datatable for which the float in the given column is greater than or equal to the given value. -1 if none";
        s_dt_15.m_pszArgTypes = "var datatable, int column, float value";
        s_dt_15.m_pszScriptName = "GetDataTableRowGreaterThanOrEqualToFloatValue";
        s_dt_15.m_b28 = 0;
        s_dt_15.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowGreaterThanOrEqualToFloatValue )";
        s_dt_15.m_nFlags = 0;
        s_dt_15.m_pAdapter = (void*)&w10dt_ad_140842980;
        w10dt_reg_guts(vm, &s_dt_15, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_16;
        s_dt_16.m_pszReturnType = "int";
        s_dt_16.m_pszDescription = "Finds and returns the first row of the datatable for which the vector in the given column matches the given value. -1 if none";
        s_dt_16.m_b28 = 0;
        s_dt_16.m_pszArgTypes = "var datatable, int column, vector value";
        s_dt_16.m_nFlags = 0;
        s_dt_16.m_pszScriptName = "GetDataTableRowMatchingVectorValue";
        s_dt_16.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingVectorValue )";
        s_dt_16.m_pAdapter = (void*)&w10dt_ad_140842a90;
        w10dt_reg_guts(vm, &s_dt_16, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_17;
        s_dt_17.m_pszReturnType = "int";
        s_dt_17.m_pszDescription = "Finds and returns the first row of the datatable for which the string in the given column matches the given value. -1 if none";
        s_dt_17.m_b28 = 0;
        s_dt_17.m_pszArgTypes = "var datatable, int column, string value";
        s_dt_17.m_nFlags = 0;
        s_dt_17.m_pszScriptName = "GetDataTableRowMatchingStringValue";
        s_dt_17.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingStringValue )";
        s_dt_17.m_pAdapter = (void*)&w10dt_ad_140842bb0;
        w10dt_reg_guts(vm, &s_dt_17, 0, true, false);
    }
    {
        static ScriptFuncBinding s_dt_18;
        s_dt_18.m_pszReturnType = "int";
        s_dt_18.m_pszDescription = "Finds and returns the first row of the datatable for which the asset in the given column matches the given value. -1 if none";
        s_dt_18.m_b28 = 0;
        s_dt_18.m_pszArgTypes = "var datatable, int column, asset value";
        s_dt_18.m_nFlags = 0;
        s_dt_18.m_pszScriptName = "GetDataTableRowMatchingAssetValue";
        s_dt_18.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingAssetValue )";
        s_dt_18.m_pAdapter = (void*)&w10dt_ad_140842c80;
        w10dt_reg_guts(vm, &s_dt_18, 0, true, false);
    }
}
