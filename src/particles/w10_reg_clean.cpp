// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace W10RegClean
{

struct ParamVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;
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

    FORCEINLINE ScriptFuncBinding() : m_pszFunction(nullptr), m_pszDescription(nullptr),
        m_pszReturnType(nullptr), m_pszArgTypes(nullptr), m_b28(1), m_bIsStatic(0),
        m_nFlags(0), m_pParamTypes(nullptr), m_nParamCount(0), m_nReturnType(0x21)
    {
        m_ParamVec.m_pMemory = nullptr;
        m_ParamVec.m_nCapacity = 0;
        m_ParamVec.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
    }
    ~ScriptFuncBinding();
};

struct CSquirrelVM;

} // namespace W10RegClean

using namespace W10RegClean;

extern "C"
{
    void w10_reg_func(CSquirrelVM* vm, ScriptFuncBinding* b, u32 r8, bool bServerOnly, bool bFlag);
    void w10_ad_140841ff0();
    void w10_ad_140847750();
    void w10_ad_140bc29f0();
    void w10_ad_140bc2a30();
    void w10_ad_140bc2a90();
    void w10_ad_140bc2af0();
    void w10_ad_140bc2b60();
    void w10_ad_140bc2bc0();
    void w10_ad_140bc2c20();
    void w10_ad_140bc2c80();
    void w10_ad_140bc2ce0();
    void w10_ad_140bc2de0();
    void w10_ad_140bc2ef0();
    void w10_ad_140bc3000();
    void w10_ad_140bc3110();
    void w10_ad_140bc3230();
    void w10_ad_140bc3340();
    void w10_ad_140bc3450();
    void w10_ad_140bc3570();
    void w10_ad_140bc3640();
    void w10_ad_140bc7400();
    void w10_ad_140bc74a0();
    void w10_ad_140bc7500();
}

// @decomp va=0x140bb9ed0 symbol=RegisterInstallStateScriptFunctions status=cleaned name=RegisterInstallStateScriptFunctions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterInstallStateScriptFunctions(CSquirrelVM* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 6;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Returns true if the full game is installed. You can't start mp or any sp map but sp_training and sp_crashsite if this is false.";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "IsGameFullyInstalled";
        s_bind_0.m_pszFunction = "IsGameFullyInstalled";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = "bool";
        s_bind_0.m_pszArgTypes = "";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pAdapter = (void*)&w10_ad_140bc7500;
        w10_reg_func(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Returns true if the game is partially installed. You can't start sp training if this is false.";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "IsGamePartiallyInstalled";
        s_bind_1.m_pszFunction = "IsGamePartiallyInstalled";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = "bool";
        s_bind_1.m_pszArgTypes = "";
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 6;
        s_bind_1.m_pAdapter = (void*)&w10_ad_140bc74a0;
        w10_reg_func(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Returns fraction 0.0 to 1.0 of downloading of full game progress.";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszReturnType = "float";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pszScriptName = "GetGameFullyInstalledProgress";
        s_bind_2.m_pszFunction = "GetGameFullyInstalledProgress";
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszArgTypes = "";
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 1;
        s_bind_2.m_pAdapter = (void*)&w10_ad_140bc7400;
        w10_reg_func(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "Returns whether there are assets loaded from before the game was fully installed--i.e., we need to restart or reload rpaks.";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "HasNonFullyInstalledAssetsLoaded";
        s_bind_3.m_pszFunction = "HasNonFullyInstalledAssetsLoaded";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = "bool";
        s_bind_3.m_pszArgTypes = "";
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 6;
        s_bind_3.m_pAdapter = (void*)&w10_ad_140847750;
        w10_reg_func(vm, &s_bind_3, 0, false, false);
    }
}

// @decomp va=0x140b75920 symbol=RegisterDataTableScriptFunctions status=cleaned name=RegisterDataTableScriptFunctions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterDataTableScriptFunctions(CSquirrelVM* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_b28 = 0;
        s_bind_0.m_pszDescription = "Gets the given datatable asset";
        s_bind_0.m_pszReturnType = "var";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pszArgTypes = "asset datatablepath";
        s_bind_0.m_pszScriptName = "GetDataTable";
        s_bind_0.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatable )";
        s_bind_0.m_pAdapter = (void*)&w10_ad_140841ff0;
        w10_reg_func(vm, &s_bind_0, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_b28 = 0;
        s_bind_1.m_pszDescription = "Finds the column in the datatable with the given name. -1 if none";
        s_bind_1.m_pszReturnType = "int";
        s_bind_1.m_pszArgTypes = "var datatable, string columnName";
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_pszScriptName = "GetDataTableColumnByName";
        s_bind_1.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableColumnByName )";
        s_bind_1.m_pAdapter = (void*)&w10_ad_140bc29f0;
        w10_reg_func(vm, &s_bind_1, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_pszReturnType = "int";
        s_bind_2.m_pszDescription = "Returns the number of rows in the datatable.";
        s_bind_2.m_b28 = 0;
        s_bind_2.m_pszArgTypes = "var datatable";
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_pszScriptName = "GetDatatableRowCount";
        s_bind_2.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowCount )";
        s_bind_2.m_pAdapter = (void*)&w10_ad_140bc2a30;
        w10_reg_func(vm, &s_bind_2, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_b28 = 0;
        s_bind_3.m_pszDescription = "Gets a bool from the given row/column of a datatable";
        s_bind_3.m_pszArgTypes = "var datatable, int row, int column";
        s_bind_3.m_pszReturnType = "bool";
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_pszScriptName = "GetDataTableBool";
        s_bind_3.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableBool )";
        s_bind_3.m_pAdapter = (void*)&w10_ad_140bc2a90;
        w10_reg_func(vm, &s_bind_3, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_pszReturnType = "int";
        s_bind_4.m_pszDescription = "Gets an int from the given row/column of a datatable";
        s_bind_4.m_pszArgTypes = "var datatable, int row, int column";
        s_bind_4.m_pszScriptName = "GetDataTableInt";
        s_bind_4.m_b28 = 0;
        s_bind_4.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableInt )";
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_pAdapter = (void*)&w10_ad_140bc2af0;
        w10_reg_func(vm, &s_bind_4, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_pszArgTypes = "var datatable, int row, int column";
        s_bind_5.m_pszDescription = "Gets a float from the given row/column of a datatable";
        s_bind_5.m_b28 = 0;
        s_bind_5.m_pszReturnType = "float";
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_pszScriptName = "GetDataTableFloat";
        s_bind_5.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableFloat )";
        s_bind_5.m_pAdapter = (void*)&w10_ad_140bc2b60;
        w10_reg_func(vm, &s_bind_5, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_pszArgTypes = "var datatable, int row, int column";
        s_bind_6.m_pszDescription = "Gets a vector from the given row/column of a datatable";
        s_bind_6.m_b28 = 0;
        s_bind_6.m_pszReturnType = "vector";
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_pszScriptName = "GetDataTableVector";
        s_bind_6.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableVector )";
        s_bind_6.m_pAdapter = (void*)&w10_ad_140bc2bc0;
        w10_reg_func(vm, &s_bind_6, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_pszArgTypes = "var datatable, int row, int column";
        s_bind_7.m_pszDescription = "Gets a string from the given row/column of a datatable";
        s_bind_7.m_b28 = 0;
        s_bind_7.m_pszReturnType = "string";
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_pszScriptName = "GetDataTableString";
        s_bind_7.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableString )";
        s_bind_7.m_pAdapter = (void*)&w10_ad_140bc2c20;
        w10_reg_func(vm, &s_bind_7, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_pszArgTypes = "var datatable, int row, int column";
        s_bind_8.m_pszDescription = "Gets an asset from the given row/column of a datatable";
        s_bind_8.m_b28 = 0;
        s_bind_8.m_pszReturnType = "asset";
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_pszScriptName = "GetDataTableAsset";
        s_bind_8.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableAsset )";
        s_bind_8.m_pAdapter = (void*)&w10_ad_140bc2c80;
        w10_reg_func(vm, &s_bind_8, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_pszReturnType = "int";
        s_bind_9.m_pszDescription = "Finds and returns the first row of the datatable for which the bool in the given column matches the given value. -1 if none";
        s_bind_9.m_b28 = 0;
        s_bind_9.m_pszArgTypes = "var datatable, int column, bool value";
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_pszScriptName = "GetDataTableRowMatchingBoolValue";
        s_bind_9.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingBoolValue )";
        s_bind_9.m_pAdapter = (void*)&w10_ad_140bc2ce0;
        w10_reg_func(vm, &s_bind_9, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_pszReturnType = "int";
        s_bind_10.m_pszDescription = "Finds and returns the first row of the datatable for which the int in the given column matches the given value. -1 if none";
        s_bind_10.m_pszArgTypes = "var datatable, int column, int value";
        s_bind_10.m_pszScriptName = "GetDataTableRowMatchingIntValue";
        s_bind_10.m_b28 = 0;
        s_bind_10.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingIntValue )";
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_pAdapter = (void*)&w10_ad_140bc2de0;
        w10_reg_func(vm, &s_bind_10, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_11;
        s_bind_11.m_pszReturnType = "int";
        s_bind_11.m_pszDescription = "Finds and returns the first row of the datatable for which the int in the given column is less than or equal to the given value. -1 if none";
        s_bind_11.m_pszArgTypes = "var datatable, int column, int value";
        s_bind_11.m_pszScriptName = "GetDataTableRowLessThanOrEqualToIntValue";
        s_bind_11.m_b28 = 0;
        s_bind_11.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowLessThanOrEqualToIntValue )";
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_pAdapter = (void*)&w10_ad_140bc2ef0;
        w10_reg_func(vm, &s_bind_11, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_12;
        s_bind_12.m_pszReturnType = "int";
        s_bind_12.m_pszDescription = "Finds and returns the first row of the datatable for which the int in the given column is greater than or equal to the given value. -1 if none";
        s_bind_12.m_pszArgTypes = "var datatable, int column, int value";
        s_bind_12.m_pszScriptName = "GetDataTableRowGreaterThanOrEqualToIntValue";
        s_bind_12.m_b28 = 0;
        s_bind_12.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowGreaterThanOrEqualToIntValue )";
        s_bind_12.m_nFlags = 0;
        s_bind_12.m_pAdapter = (void*)&w10_ad_140bc3000;
        w10_reg_func(vm, &s_bind_12, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_13;
        s_bind_13.m_pszReturnType = "int";
        s_bind_13.m_pszDescription = "Finds and returns the first row of the datatable for which the float in the given column matches the given value. -1 if none";
        s_bind_13.m_pszArgTypes = "var datatable, int column, float value";
        s_bind_13.m_pszScriptName = "GetDataTableRowMatchingFloatValue";
        s_bind_13.m_b28 = 0;
        s_bind_13.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingFloatValue )";
        s_bind_13.m_nFlags = 0;
        s_bind_13.m_pAdapter = (void*)&w10_ad_140bc3110;
        w10_reg_func(vm, &s_bind_13, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_14;
        s_bind_14.m_pszReturnType = "int";
        s_bind_14.m_pszDescription = "Finds and returns the first row of the datatable for which the float in the given column is less than or equal to the given value. -1 if none";
        s_bind_14.m_pszArgTypes = "var datatable, int column, float value";
        s_bind_14.m_pszScriptName = "GetDataTableRowLessThanOrEqualToFloatValue";
        s_bind_14.m_b28 = 0;
        s_bind_14.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowLessThanOrEqualToFloatValue )";
        s_bind_14.m_nFlags = 0;
        s_bind_14.m_pAdapter = (void*)&w10_ad_140bc3230;
        w10_reg_func(vm, &s_bind_14, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_15;
        s_bind_15.m_pszReturnType = "int";
        s_bind_15.m_pszDescription = "Finds and returns the first row of the datatable for which the float in the given column is greater than or equal to the given value. -1 if none";
        s_bind_15.m_pszArgTypes = "var datatable, int column, float value";
        s_bind_15.m_pszScriptName = "GetDataTableRowGreaterThanOrEqualToFloatValue";
        s_bind_15.m_b28 = 0;
        s_bind_15.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowGreaterThanOrEqualToFloatValue )";
        s_bind_15.m_nFlags = 0;
        s_bind_15.m_pAdapter = (void*)&w10_ad_140bc3340;
        w10_reg_func(vm, &s_bind_15, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_16;
        s_bind_16.m_pszReturnType = "int";
        s_bind_16.m_pszDescription = "Finds and returns the first row of the datatable for which the vector in the given column matches the given value. -1 if none";
        s_bind_16.m_b28 = 0;
        s_bind_16.m_pszArgTypes = "var datatable, int column, vector value";
        s_bind_16.m_nFlags = 0;
        s_bind_16.m_pszScriptName = "GetDataTableRowMatchingVectorValue";
        s_bind_16.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingVectorValue )";
        s_bind_16.m_pAdapter = (void*)&w10_ad_140bc3450;
        w10_reg_func(vm, &s_bind_16, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_17;
        s_bind_17.m_pszReturnType = "int";
        s_bind_17.m_pszDescription = "Finds and returns the first row of the datatable for which the string in the given column matches the given value. -1 if none";
        s_bind_17.m_b28 = 0;
        s_bind_17.m_pszArgTypes = "var datatable, int column, string value";
        s_bind_17.m_nFlags = 0;
        s_bind_17.m_pszScriptName = "GetDataTableRowMatchingStringValue";
        s_bind_17.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingStringValue )";
        s_bind_17.m_pAdapter = (void*)&w10_ad_140bc3570;
        w10_reg_func(vm, &s_bind_17, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_18;
        s_bind_18.m_pszReturnType = "int";
        s_bind_18.m_pszDescription = "Finds and returns the first row of the datatable for which the asset in the given column matches the given value. -1 if none";
        s_bind_18.m_b28 = 0;
        s_bind_18.m_pszArgTypes = "var datatable, int column, asset value";
        s_bind_18.m_nFlags = 0;
        s_bind_18.m_pszScriptName = "GetDataTableRowMatchingAssetValue";
        s_bind_18.m_pszFunction = "SHARED_SCRIPT( Script_GetDatatableRowMatchingAssetValue )";
        s_bind_18.m_pAdapter = (void*)&w10_ad_140bc3640;
        w10_reg_func(vm, &s_bind_18, 0, true, false);
    }
}
