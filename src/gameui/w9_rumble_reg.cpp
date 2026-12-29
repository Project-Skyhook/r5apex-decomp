// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Rumble_RegisterScriptFunctions script function registrations
// ---------------------------------------------------------------------------

namespace RumbleScriptReg
{

struct ParamVec
{
    u32* m_pMemory;        // +0x00
    s64  m_nCapacity;      // +0x08
    s64  m_nCountAndGrow;  // +0x10
    s32  m_nSize;          // +0x18
    s32  m_nPad1c;         // +0x1c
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

} // namespace RumbleScriptReg

using namespace RumbleScriptReg;

extern "C"
{
    extern void* g_pClientScriptVM;
    void ScriptVM_RegisterBinding(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void ScriptAdapter_1409b4e60();
    void ScriptAdapter_1409b4ea0();
    void ScriptAdapter_1409b4ee0();
    void ScriptAdapter_1409b4f20();
    void ScriptAdapter_1409b4f60();
    void ScriptAdapter_1409b4fa0();
    void ScriptAdapter_1409b4fe0();
    void ScriptAdapter_1409b5020();
    void ScriptAdapter_1409b5060();
}

// @decomp va=0x1409a61e0 symbol=Rumble_RegisterScriptFunctions status=cleaned name=Rumble_RegisterScriptFunctions subsys=hud_and_rui
extern "C" void Rumble_RegisterScriptFunctions()
{
    void* vm = g_pClientScriptVM;
    {
        static ScriptFuncBinding s_b_0;
        s_b_0.m_b28 = 0;
        s_b_0.m_pszScriptName = "Rumble_CreateGraphAll";
        s_b_0.m_pszDescription = "";
        s_b_0.m_pszFunction = "Rumble_Script_CreateGraphAll";
        s_b_0.m_pszReturnType = "void";
        s_b_0.m_nFlags = 0;
        s_b_0.m_pszArgTypes = "string graphName, array<vector> leftMotor, array<vector> rightMotor";
        s_b_0.m_pAdapter = (void*)&ScriptAdapter_1409b4e60;
        ScriptVM_RegisterBinding(vm, &s_b_0, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_1;
        s_b_1.m_pszDescription = "";
        s_b_1.m_pszScriptName = "Rumble_CreatePlayParamsAll";
        s_b_1.m_pszReturnType = "void";
        s_b_1.m_pszFunction = "Rumble_Script_CreatePlayParamsAll";
        s_b_1.m_pszArgTypes = "string rumbleName, table params";
        s_b_1.m_b28 = 0;
        s_b_1.m_nFlags = 0;
        s_b_1.m_pAdapter = (void*)&ScriptAdapter_1409b4ea0;
        ScriptVM_RegisterBinding(vm, &s_b_1, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_2;
        s_b_2.m_pszDescription = "";
        s_b_2.m_pszScriptName = "Rumble_CreateGraphPS4";
        s_b_2.m_pszReturnType = "void";
        s_b_2.m_pszFunction = "Rumble_Script_CreateGraphPS4";
        s_b_2.m_pszArgTypes = "string graphName, array<vector> leftMotor, array<vector> rightMotor";
        s_b_2.m_b28 = 0;
        s_b_2.m_nFlags = 0;
        s_b_2.m_pAdapter = (void*)&ScriptAdapter_1409b4ee0;
        ScriptVM_RegisterBinding(vm, &s_b_2, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_3;
        s_b_3.m_pszDescription = "";
        s_b_3.m_pszScriptName = "Rumble_CreatePlayParamsPS4";
        s_b_3.m_pszReturnType = "void";
        s_b_3.m_pszFunction = "Rumble_Script_CreatePlayParamsPS4";
        s_b_3.m_pszArgTypes = "string rumbleName, table params";
        s_b_3.m_b28 = 0;
        s_b_3.m_nFlags = 0;
        s_b_3.m_pAdapter = (void*)&ScriptAdapter_1409b4f20;
        ScriptVM_RegisterBinding(vm, &s_b_3, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_4;
        s_b_4.m_pszDescription = "";
        s_b_4.m_pszScriptName = "Rumble_CreateGraph360";
        s_b_4.m_pszReturnType = "void";
        s_b_4.m_pszFunction = "Rumble_Script_CreateGraph360";
        s_b_4.m_pszArgTypes = "string graphName, array<vector> leftMotor, array<vector> rightMotor";
        s_b_4.m_b28 = 0;
        s_b_4.m_nFlags = 0;
        s_b_4.m_pAdapter = (void*)&ScriptAdapter_1409b4f60;
        ScriptVM_RegisterBinding(vm, &s_b_4, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_5;
        s_b_5.m_pszDescription = "";
        s_b_5.m_pszScriptName = "Rumble_CreatePlayParams360";
        s_b_5.m_pszReturnType = "void";
        s_b_5.m_pszFunction = "Rumble_Script_CreatePlayParams360";
        s_b_5.m_pszArgTypes = "string rumbleName, table params";
        s_b_5.m_b28 = 0;
        s_b_5.m_nFlags = 0;
        s_b_5.m_pAdapter = (void*)&ScriptAdapter_1409b4fa0;
        ScriptVM_RegisterBinding(vm, &s_b_5, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_6;
        s_b_6.m_pszDescription = "";
        s_b_6.m_pszArgTypes = "string graphName, array<vector> leftMotor, array<vector> rightMotor, array<vector> leftTriggerMotor, array<vector> rightTriggerMotor";
        s_b_6.m_pszReturnType = "void";
        s_b_6.m_pszScriptName = "Rumble_CreateGraphXB1";
        s_b_6.m_b28 = 0;
        s_b_6.m_pszFunction = "Rumble_Script_CreateGraphXB1";
        s_b_6.m_nFlags = 0;
        s_b_6.m_pAdapter = (void*)&ScriptAdapter_1409b4fe0;
        ScriptVM_RegisterBinding(vm, &s_b_6, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_7;
        s_b_7.m_pszDescription = "";
        s_b_7.m_pszScriptName = "Rumble_CreatePlayParamsXB1";
        s_b_7.m_pszReturnType = "void";
        s_b_7.m_pszFunction = "Rumble_Script_CreatePlayParamsXB1";
        s_b_7.m_pszArgTypes = "string rumbleName, table params";
        s_b_7.m_b28 = 0;
        s_b_7.m_nFlags = 0;
        s_b_7.m_pAdapter = (void*)&ScriptAdapter_1409b5020;
        ScriptVM_RegisterBinding(vm, &s_b_7, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_8;
        s_b_8.m_pszDescription = "Play rumble with the given named rumble params and overrides";
        s_b_8.m_ParamVec.m_nSize = 0;
        s_b_8.m_nParamCount = 0;
        s_b_8.m_pParamTypes = ".st";
        s_b_8.m_bIsStatic = 0;
        s_b_8.m_pszArgTypes = "( name, paramsOverrides )";
        s_b_8.m_pszReturnType = "void";
        s_b_8.m_pszScriptName = "Rumble_Play";
        s_b_8.m_nReturnType = 33;
        s_b_8.m_pszFunction = "Rumble_Script_Play";
        s_b_8.m_nFlags = 0;
        s_b_8.m_pAdapter = (void*)&ScriptAdapter_1409b5060;
        ScriptVM_RegisterBinding(vm, &s_b_8, 0, true, false);
    }
}
