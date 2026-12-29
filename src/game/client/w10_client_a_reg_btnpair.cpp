// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace ButtonPairScriptReg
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
} // namespace ButtonPairScriptReg
using namespace ButtonPairScriptReg;

extern "C"
{
    void ScriptVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptVec_Grow(ParamVec* v, s64 delta);
    void Script_RegisterFunc(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void Adapter_ActivateOffhandWeaponByIndex();
    void Adapter_WeaponModCommand_Toggle();
    void Adapter_WeaponModCommand_Remove();
    void Adapter_WeaponModCommand_Add();
    void Adapter_PingCommandExecuteEnemySpotted();
    void Adapter_PingCommandExecuteUsePrompt();
    void Adapter_PingCommandExecuteQueued();
    void Adapter_PingCommandQueueTrace();
    void Adapter_LinkButtonPair();
}

static __forceinline void Script_AddParam(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        ScriptVec_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x140702d30 symbol=RegisterButtonPairScriptFunctions status=cleaned name=RegisterButtonPairScriptFunctions subsys=client_entities
extern "C" void RegisterButtonPairScriptFunctions(void* vm)
{
    {
        static ScriptFuncBinding s_binding_0;
        s_binding_0.m_ParamVec.m_nCountAndGrow = 1;
        s_binding_0.m_ParamVec.m_nSize = 0;
        s_binding_0.m_pszDescription = "Links a pair of buttons to an output";
        s_binding_0.m_pParamTypes = nullptr;
        s_binding_0.m_pszScriptName = "LinkButtonPair";
        s_binding_0.m_nParamCount = 0;
        s_binding_0.m_nReturnType = 0;
        s_binding_0.m_pszFunction = "Script_LinkButtonPair";
        s_binding_0.m_bIsStatic = 0;
        s_binding_0.m_pszReturnType = nullptr;
        s_binding_0.m_pszArgTypes = nullptr;
        s_binding_0.m_nFlags = 0;
        ScriptVec_EnsureCapacity(&s_binding_0.m_ParamVec, 3);
        Script_AddParam(s_binding_0.m_ParamVec, 0x5);
        Script_AddParam(s_binding_0.m_ParamVec, 0x5);
        Script_AddParam(s_binding_0.m_ParamVec, 0x5);
        s_binding_0.m_pAdapter = (void*)&Adapter_LinkButtonPair;
        Script_RegisterFunc(vm, &s_binding_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_1;
        s_binding_1.m_ParamVec.m_nSize = 0;
        s_binding_1.m_pszScriptName = "PingCommandQueueTrace";
        s_binding_1.m_pszDescription = "";
        s_binding_1.m_pszFunction = "Script_PingCommandQueueTrace";
        s_binding_1.m_pParamTypes = nullptr;
        s_binding_1.m_pAdapter = (void*)&Adapter_PingCommandQueueTrace;
        s_binding_1.m_nParamCount = 0;
        s_binding_1.m_nReturnType = 0;
        s_binding_1.m_bIsStatic = 0;
        s_binding_1.m_pszReturnType = "void";
        s_binding_1.m_pszArgTypes = "";
        s_binding_1.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_2;
        s_binding_2.m_pszDescription = "";
        s_binding_2.m_pszArgTypes = "int pingType, int userTicketId";
        s_binding_2.m_ParamVec.m_nSize = 0;
        s_binding_2.m_pszScriptName = "PingCommandExecuteQueued";
        s_binding_2.m_pParamTypes = nullptr;
        s_binding_2.m_pszFunction = "Script_PingCommandExecuteQueued";
        s_binding_2.m_nParamCount = 0;
        s_binding_2.m_nReturnType = 0;
        s_binding_2.m_bIsStatic = 0;
        s_binding_2.m_pszReturnType = "void";
        s_binding_2.m_nFlags = 0;
        s_binding_2.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_2.m_ParamVec, 2);
        Script_AddParam(s_binding_2.m_ParamVec, 0x5);
        Script_AddParam(s_binding_2.m_ParamVec, 0x5);
        s_binding_2.m_pAdapter = (void*)&Adapter_PingCommandExecuteQueued;
        Script_RegisterFunc(vm, &s_binding_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_3;
        s_binding_3.m_pszDescription = "";
        s_binding_3.m_pszArgTypes = "int pingType, vector pingOrigin, entity pingEnt, int userTicketId";
        s_binding_3.m_ParamVec.m_nSize = 0;
        s_binding_3.m_pszScriptName = "PingCommandExecuteUsePrompt";
        s_binding_3.m_pParamTypes = nullptr;
        s_binding_3.m_pszFunction = "Script_PingCommandExecuteUsePrompt";
        s_binding_3.m_nParamCount = 0;
        s_binding_3.m_nReturnType = 0;
        s_binding_3.m_bIsStatic = 0;
        s_binding_3.m_pszReturnType = "void";
        s_binding_3.m_nFlags = 0;
        s_binding_3.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_3.m_ParamVec, 4);
        Script_AddParam(s_binding_3.m_ParamVec, 0x5);
        Script_AddParam(s_binding_3.m_ParamVec, 0x3);
        Script_AddParam(s_binding_3.m_ParamVec, 0xd);
        Script_AddParam(s_binding_3.m_ParamVec, 0x5);
        s_binding_3.m_pAdapter = (void*)&Adapter_PingCommandExecuteUsePrompt;
        Script_RegisterFunc(vm, &s_binding_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_4;
        s_binding_4.m_pszDescription = "";
        s_binding_4.m_pszArgTypes = "entity ent, int userTicketId";
        s_binding_4.m_ParamVec.m_nSize = 0;
        s_binding_4.m_pszScriptName = "PingCommandExecuteEnemySpotted";
        s_binding_4.m_pParamTypes = nullptr;
        s_binding_4.m_pszFunction = "Script_PingCommandExecuteEnemySpotted";
        s_binding_4.m_nParamCount = 0;
        s_binding_4.m_nReturnType = 0;
        s_binding_4.m_bIsStatic = 0;
        s_binding_4.m_pszReturnType = "void";
        s_binding_4.m_nFlags = 0;
        s_binding_4.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_4.m_ParamVec, 2);
        Script_AddParam(s_binding_4.m_ParamVec, 0xd);
        Script_AddParam(s_binding_4.m_ParamVec, 0x5);
        s_binding_4.m_pAdapter = (void*)&Adapter_PingCommandExecuteEnemySpotted;
        Script_RegisterFunc(vm, &s_binding_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_5;
        s_binding_5.m_ParamVec.m_nSize = 0;
        s_binding_5.m_pszDescription = "Adds a mod to a weapon in the local player's inventory.";
        s_binding_5.m_pParamTypes = nullptr;
        s_binding_5.m_pszScriptName = "WeaponModCommand_Add";
        s_binding_5.m_nParamCount = 0;
        s_binding_5.m_nReturnType = 0;
        s_binding_5.m_pszFunction = "Script_WeaponModCommand_Add";
        s_binding_5.m_bIsStatic = 0;
        s_binding_5.m_pszReturnType = "void";
        s_binding_5.m_pszArgTypes = "entity weapon, string modName";
        s_binding_5.m_nFlags = 0;
        s_binding_5.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_5.m_ParamVec, 2);
        Script_AddParam(s_binding_5.m_ParamVec, 0xd);
        Script_AddParam(s_binding_5.m_ParamVec, 0x22);
        s_binding_5.m_pAdapter = (void*)&Adapter_WeaponModCommand_Add;
        Script_RegisterFunc(vm, &s_binding_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_6;
        s_binding_6.m_ParamVec.m_nSize = 0;
        s_binding_6.m_pszDescription = "Removes a mod from a weapon in the local player's inventory.";
        s_binding_6.m_pParamTypes = nullptr;
        s_binding_6.m_pszScriptName = "WeaponModCommand_Remove";
        s_binding_6.m_nParamCount = 0;
        s_binding_6.m_nReturnType = 0;
        s_binding_6.m_pszFunction = "Script_WeaponModCommand_Remove";
        s_binding_6.m_bIsStatic = 0;
        s_binding_6.m_pszReturnType = "void";
        s_binding_6.m_pszArgTypes = "entity weapon, string modName";
        s_binding_6.m_nFlags = 0;
        s_binding_6.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_6.m_ParamVec, 2);
        Script_AddParam(s_binding_6.m_ParamVec, 0xd);
        Script_AddParam(s_binding_6.m_ParamVec, 0x22);
        s_binding_6.m_pAdapter = (void*)&Adapter_WeaponModCommand_Remove;
        Script_RegisterFunc(vm, &s_binding_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_7;
        s_binding_7.m_ParamVec.m_nSize = 0;
        s_binding_7.m_pszDescription = "Toggles a mod on the active weapon.";
        s_binding_7.m_pParamTypes = nullptr;
        s_binding_7.m_pszArgTypes = "string modName";
        s_binding_7.m_nParamCount = 0;
        s_binding_7.m_nReturnType = 0;
        s_binding_7.m_pszScriptName = "WeaponModCommand_Toggle";
        s_binding_7.m_pszFunction = "Script_WeaponModCommand_Toggle";
        s_binding_7.m_bIsStatic = 0;
        s_binding_7.m_pszReturnType = "void";
        s_binding_7.m_nFlags = 0;
        s_binding_7.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_7.m_ParamVec, 1);
        Script_AddParam(s_binding_7.m_ParamVec, 0x22);
        s_binding_7.m_pAdapter = (void*)&Adapter_WeaponModCommand_Toggle;
        Script_RegisterFunc(vm, &s_binding_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_8;
        s_binding_8.m_ParamVec.m_nSize = 0;
        s_binding_8.m_pszDescription = "Activates the specified offhand weapon.";
        s_binding_8.m_pParamTypes = nullptr;
        s_binding_8.m_pszArgTypes = "int offhandIndex";
        s_binding_8.m_nParamCount = 0;
        s_binding_8.m_nReturnType = 0;
        s_binding_8.m_pszScriptName = "ActivateOffhandWeaponByIndex";
        s_binding_8.m_pszFunction = "Script_ActivateOffhandWeaponByIndex";
        s_binding_8.m_bIsStatic = 0;
        s_binding_8.m_pszReturnType = "void";
        s_binding_8.m_nFlags = 0;
        s_binding_8.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_8.m_ParamVec, 1);
        Script_AddParam(s_binding_8.m_ParamVec, 0x5);
        s_binding_8.m_pAdapter = (void*)&Adapter_ActivateOffhandWeaponByIndex;
        Script_RegisterFunc(vm, &s_binding_8, 0, false, false);
    }
}
