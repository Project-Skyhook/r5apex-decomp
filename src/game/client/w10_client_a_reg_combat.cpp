#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Script_RegisterClientCombatCharacterClassFuncs
// ---------------------------------------------------------------------------

namespace W10CombatReg
{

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
    u8          m_ParamVec[0x20];  // +0x40
    void*       m_pAdapter;        // +0x60
};

struct ScriptFuncVec
{
    ScriptFuncBinding* m_pMemory;  // +0x00
    u8                 m_pad[0x18];
    s32 AddToTail();
};

struct ScriptClassDesc
{
    const char*      m_pszScriptName;   // +0x00
    const char*      m_pszClassName;    // +0x08
    const char*      m_pszDescription;  // +0x10
    ScriptClassDesc* m_pBaseClass;      // +0x18
    ScriptFuncVec    m_Functions;       // +0x20
    ScriptFuncVec    m_ManualFunctions; // +0x40
    u8               m_pad60[0x10];     // +0x60
    void*            m_pNext;           // +0x70
};

struct MemFnPtr
{
    void* m_pFn;
    s64   m_nAdj;
    s32   m_nVtblOffset;
    s32   m_nPad;
};

} // namespace W10CombatReg

using namespace W10CombatReg;

extern "C"
{
    extern bool g_w10cc_registered;
    extern ScriptClassDesc g_w10cc_class;
    extern ScriptClassDesc g_w10cc_base_class;
    s32 w10cc_add_to_tail(ScriptFuncVec* vec);
    void w10cc_deduce_140698220(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_deduce_140698290(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_deduce_140698d50(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_deduce_1406993d0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_deduce_1406995a0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_deduce_140699850(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_deduce_140699960(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_deduce_140699a50(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_deduce_140699af0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_deduce_140699bb0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_deduce_140699c20(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void w10cc_mem_140229230();
    void w10cc_mem_1404ae3dc();
    void w10cc_mem_1406bd854();
    void w10cc_mem_1407ce9b0();
    void w10cc_mem_1407cf250();
    void w10cc_mem_1407cf480();
    void w10cc_mem_1407cf4b0();
    void w10cc_mem_1407cf640();
    void w10cc_mem_1407cf790();
    void w10cc_mem_1407cf8d0();
    void w10cc_mem_1407d0380();
    void w10cc_mem_1407d0510();
    void w10cc_mem_1407d1350();
    void w10cc_mem_1407d1a50();
    void w10cc_mem_1407d1b70();
    void w10cc_mem_1407d1d60();
    void w10cc_mem_1407d1eb0();
    void w10cc_mem_1407d4710();
    void w10cc_mem_1407d4740();
    void w10cc_mem_1407d4770();
    void w10cc_mem_1407d47c0();
    void w10cc_mem_1407d47f0();
    void w10cc_mem_1407d4810();
    void w10cc_mem_1407d4850();
    void w10cc_mem_1407d4880();
    void w10cc_1406998c0();
    void w10cc_140699910();
    void w10cc_140699a00();
    void w10cc_140699b60();
    void w10cc_1406ace10();
    void w10cc_1406ace80();
    void w10cc_1406acef0();
    void w10cc_1406acfa0();
    void w10cc_1406ad010();
    void w10cc_1406ad0c0();
    void w10cc_1406ad130();
    void w10cc_1406ad1e0();
    void w10cc_1406ad250();
    void w10cc_1406ad300();
    void w10cc_1406ad380();
    void w10cc_1406ad3f0();
    void w10cc_1406ad460();
    void w10cc_1406ad510();
    void w10cc_1406ad5e0();
    void w10cc_1406ad640();
    void w10cc_1406ad6f0();
    void w10cc_1406ad7a0();
    void w10cc_1406ad7f0();
    void w10cc_1406ad840();
    void w10cc_1406ad890();
    void w10cc_1406ad920();
    void w10cc_1406ad980();
    void w10cc_1406ad9e0();
    void w10cc_1406ada40();
    void w10cc_1406adaa0();
    void w10cc_1406adb20();
    void w10cc_1406adba0();
    void w10cc_1406adc50();
    void w10cc_1406add10();
    void w10cc_1406addf0();
    void w10cc_1406aded0();
    void w10cc_1406adf20();
    void w10cc_1406adf70();
    void w10cc_1406adfc0();
    void w10cc_1406ae010();
    void w10cc_1406ae060();
    void w10cc_1406ae0b0();
    void w10cc_1406ae100();
    void w10cc_1406ae150();
    void w10cc_1406ae1a0();
    void w10cc_1406ae1f0();
    void w10cc_1406ae250();
    void w10cc_1406ae2b0();
    void w10cc_1406ae310();
    void w10cc_1406ae370();
    void w10cc_1406ae3d0();
    void w10cc_1406ae430();
    void w10cc_1406ae490();
    void w10cc_1406ae4f0();
    void w10cc_1406ae550();
    void w10cc_1406ae5b0();
    void w10cc_1406ae610();
    void w10cc_1406ae670();
    void w10cc_1406ae6d0();
    void w10cc_1406ae750();
    void w10cc_1406ae7c0();
    void w10cc_1406ae840();
    void w10cc_1406ae8f0();
    void w10cc_1406ae970();
    void w10cc_1406ae9f0();
    void w10cc_1406aea80();
    void w10cc_1406aeb00();
    void w10cc_1406aeb80();
    void w10cc_1406aec00();
    void w10cc_1406aec80();
    void w10cc_1406aece0();
    void w10cc_1406aed40();
}

static __forceinline ScriptFuncBinding& w10cc_alloc(ScriptFuncVec& vec)
{
    return vec.m_pMemory[w10cc_add_to_tail(&vec)];
}

// @decomp va=0x140605de0 symbol=Script_RegisterClientCombatCharacterClassFuncs status=matched name=Script_RegisterClientCombatCharacterClassFuncs subsys=client_entities
extern "C" void Script_RegisterClientCombatCharacterClassFuncs()
{
    if (g_w10cc_registered)
        return;

    g_w10cc_registered = true;
    g_w10cc_class.m_pszDescription = "Base Combat Characters (client-side)";
    g_w10cc_class.m_pszScriptName = "C_BaseCombatCharacter";
    g_w10cc_class.m_pszClassName = "C_BaseCombatCharacter";
    g_w10cc_class.m_pBaseClass = &g_w10cc_base_class;
    g_w10cc_class.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "GetActiveWeapon";
        b.m_pszFunction = "Script_GetActiveWeapon";
        b.m_pszDescription = "Returns the active weapon.";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407cf250;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406aed40;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_ManualFunctions);
        b.m_pszDescription = "Returns all active weapons. Array indices will not match active weapon slot values and the array will have no null elements.";
        b.m_pszScriptName = "GetAllActiveWeapons";
        b.m_pszFunction = "Script_GetAllActiveWeapons";
        b.m_pAdapter = (void*)&w10cc_1406998c0;
        b.m_pszReturnType = "array< entity >";
        b.m_pszArgTypes = "";
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns the anti titan weapon.";
        b.m_pszScriptName = "GetAntiTitanWeapon";
        b.m_pszFunction = "Script_GetAntiTitanWeapon";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&w10cc_1406aece0;
        b.m_nReturnType = 13;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "GetSidearmWeapon";
        b.m_pszFunction = "Script_GetSidearmWeapon";
        b.m_pAdapter = (void*)&w10cc_1406aec80;
        b.m_pszDescription = "Returns the active weapon.";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns the last primary weapon used";
        b.m_pszScriptName = "GetLatestPrimaryWeapon";
        b.m_pszFunction = "Script_GetLatestPrimaryWeapon";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407cf480;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406aec00;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "GetLatestPrimaryWeaponForIndexZeroOrOne";
        b.m_pszFunction = "Script_GetLatestPrimaryWeaponForIndexZeroOrOne";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407cf4b0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406aeb80;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_ManualFunctions);
        b.m_pszDescription = "Get array of the main weapons.";
        b.m_pszScriptName = "GetMainWeapons";
        b.m_pszFunction = "Script_Weapon_GetMainArray";
        b.m_pAdapter = (void*)&w10cc_140699910;
        b.m_pszReturnType = "array< entity >";
        b.m_pszArgTypes = "";
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Get the offhand weapon in the specified slot.";
        b.m_pszScriptName = "GetOffhandWeapon";
        b.m_pszFunction = "Script_Weapon_GetOffhand";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d0510;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406aeb00;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Get the normal weapon in the specified slot.";
        b.m_pszScriptName = "GetNormalWeapon";
        b.m_pszFunction = "Script_Weapon_GetNormal";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d0380;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406aea80;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Set the selected offhand weapon.";
        b.m_pszScriptName = "SetSelectedOffhand";
        b.m_pszFunction = "Script_Weapon_SetSelectedOffhand";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407cf8d0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699960(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ae9f0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_ManualFunctions);
        b.m_pszDescription = "Get array of the offhand weapons.";
        b.m_pszScriptName = "GetOffhandWeapons";
        b.m_pszFunction = "Script_Weapon_GetOffhandArray";
        b.m_pAdapter = (void*)&w10cc_140699a00;
        b.m_pszReturnType = "array< entity >";
        b.m_pszArgTypes = "";
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns the selected weapon.";
        b.m_pszScriptName = "GetSelectedWeapon";
        b.m_pszFunction = "Script_GetSelectedWeapon";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407cf790;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ae970;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns true if the weapon slot is disabled";
        b.m_pszScriptName = "IsWeaponSlotDisabled";
        b.m_pszFunction = "Script_Weapon_IsSlotDisabled";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d1350;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140698220(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ae8f0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns the weapon disable flags that are active";
        b.m_pszScriptName = "GetWeaponDisableFlags";
        b.m_pszFunction = "Script_Weapon_GetDisableFlags";
        b.m_pAdapter = (void*)&w10cc_1406ae840;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns true if player is using an offhand weapon in the active slot.";
        b.m_pszScriptName = "IsUsingOffhandWeapon";
        b.m_pszFunction = "Script_Weapon_IsUsingOffhand";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407cf640;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140698220(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ae7c0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Clear the player's offhand ability";
        b.m_pszScriptName = "ClearOffhand";
        b.m_pszFunction = "Script_Weapon_ClearOffhand";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_140229230;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ae750;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns true if the player is switching weapons in the specified slot.";
        b.m_pszScriptName = "IsSwitching";
        b.m_pszFunction = "Script_Weapon_IsSwitching";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407ce9b0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140698220(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ae6d0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns whether in the middle of any context action (like melee or leeching)";
        b.m_pszScriptName = "ContextAction_IsActive";
        b.m_pszFunction = "ContextAction_IsActive";
        b.m_pAdapter = (void*)&w10cc_1406ae670;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns whether in the middle of a busy context action";
        b.m_pszScriptName = "ContextAction_IsBusy";
        b.m_pszFunction = "ContextAction_IsBusy";
        b.m_pAdapter = (void*)&w10cc_1406ae610;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns whether in the middle of a leeching context action";
        b.m_pszScriptName = "ContextAction_IsLeeching";
        b.m_pszFunction = "ContextAction_IsLeeching";
        b.m_pAdapter = (void*)&w10cc_1406ae5b0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns true if the entity is in the middle of a melee execution context action";
        b.m_pszScriptName = "ContextAction_IsMeleeExecution";
        b.m_pszFunction = "ContextAction_IsMeleeExecution";
        b.m_pAdapter = (void*)&w10cc_1406ae550;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns true if the entity is an attacker in the middle of a melee execution context action";
        b.m_pszScriptName = "ContextAction_IsMeleeExecutionAttacker";
        b.m_pszFunction = "ContextAction_IsMeleeExecutionAttacker";
        b.m_pAdapter = (void*)&w10cc_1406ae4f0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pParamTypes = nullptr;
        b.m_pszDescription = "Returns true if the entity is a target in the middle of a melee execution context action";
        b.m_pszScriptName = "ContextAction_IsMeleeExecutionTarget";
        b.m_pszFunction = "ContextAction_IsMeleeExecutionTarget";
        b.m_pAdapter = (void*)&w10cc_1406ae490;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns whether entity is in the middle of a battery requisition context action";
        b.m_pszScriptName = "ContextAction_IsRequisitionBattery";
        b.m_pszFunction = "ContextAction_IsRequisitionBattery";
        b.m_pAdapter = (void*)&w10cc_1406ae430;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a rodeo context action";
        b.m_pszScriptName = "ContextAction_IsRodeo";
        b.m_pszFunction = "ContextAction_IsRodeo";
        b.m_pAdapter = (void*)&w10cc_1406ae3d0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a vehicle context action";
        b.m_pszScriptName = "ContextAction_IsInVehicle";
        b.m_pszFunction = "ContextAction_IsInVehicle";
        b.m_pAdapter = (void*)&w10cc_1406ae370;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a zipline context action";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszScriptName = "ContextAction_IsZipline";
        b.m_pszFunction = "ContextAction_IsZipline";
        b.m_pAdapter = (void*)&w10cc_1406ae310;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a fastball context action";
        b.m_pszScriptName = "ContextAction_IsFastball";
        b.m_pszFunction = "ContextAction_IsFastball";
        b.m_pAdapter = (void*)&w10cc_1406ae2b0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a revive context action";
        b.m_pszScriptName = "ContextAction_IsReviving";
        b.m_pszFunction = "ContextAction_IsReviving";
        b.m_pAdapter = (void*)&w10cc_1406ae250;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a being-revived context action";
        b.m_pszScriptName = "ContextAction_IsBeingRevived";
        b.m_pszFunction = "ContextAction_IsBeingRevived";
        b.m_pAdapter = (void*)&w10cc_1406ae1f0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Marks the entity as in the middle of a busy context action (so other things don't interrupt them)";
        b.m_pszScriptName = "ContextAction_SetBusy";
        b.m_pszFunction = "ContextAction_SetBusy";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&w10cc_1406ae1a0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Marks the entity as no longer doing some kind of context action";
        b.m_pszScriptName = "ContextAction_ClearBusy";
        b.m_pszFunction = "ContextAction_ClearBusy";
        b.m_pAdapter = (void*)&w10cc_1406ae150;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Marks the entity as inside a vehicle";
        b.m_pszScriptName = "ContextAction_SetInVehicle";
        b.m_pszFunction = "ContextAction_SetInVehicle";
        b.m_pAdapter = (void*)&w10cc_1406ae100;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Marks the entity as no longer inside a vehicle";
        b.m_pszScriptName = "ContextAction_ClearInVehicle";
        b.m_pszFunction = "ContextAction_ClearInVehicle";
        b.m_pAdapter = (void*)&w10cc_1406ae0b0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Marks the entity is executing a fastball";
        b.m_pszScriptName = "ContextAction_SetFastball";
        b.m_pszFunction = "ContextAction_SetFastball";
        b.m_pAdapter = (void*)&w10cc_1406ae060;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Marks the entity as no longer executing a fastball";
        b.m_pszScriptName = "ContextAction_ClearFastball";
        b.m_pszFunction = "ContextAction_ClearFastball";
        b.m_pAdapter = (void*)&w10cc_1406ae010;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Marks the entity as executing a revive";
        b.m_pszScriptName = "ContextAction_SetReviving";
        b.m_pszFunction = "ContextAction_SetReviving";
        b.m_pAdapter = (void*)&w10cc_1406adfc0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Marks the entity as no longer executing a revive";
        b.m_pszScriptName = "ContextAction_ClearReviving";
        b.m_pszFunction = "ContextAction_ClearReviving";
        b.m_pAdapter = (void*)&w10cc_1406adf70;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Marks the entity as being revived";
        b.m_pszScriptName = "ContextAction_SetBeingRevived";
        b.m_pszFunction = "ContextAction_SetBeingRevived";
        b.m_pAdapter = (void*)&w10cc_1406adf20;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Marks the entity as no longer being revived";
        b.m_pszScriptName = "ContextAction_ClearBeingRevived";
        b.m_pszFunction = "ContextAction_ClearBeingRevived";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&w10cc_1406aded0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns position that has been offset relative to the view";
        b.m_pszScriptName = "OffsetPositionFromView";
        b.m_pszFunction = "OffsetPositionFromView_Script";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d1a50;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699a50(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406addf0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns angles that has been offset relative to the view";
        b.m_pszScriptName = "OffsetFromViewAngles";
        b.m_pszFunction = "OffsetFromViewAngles_Script";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d1b70;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699af0(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406add10;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Get the amount of currently loaded ammo in the active weapon.";
        b.m_pszScriptName = "GetActiveWeaponPrimaryAmmoLoaded";
        b.m_pszFunction = "Script_GetActiveWeaponPrimaryAmmoLoaded";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d1d60;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140698d50(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406adc50;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Get deferred trace fraction from eye to local player eye";
        b.m_pszScriptName = "TraceToLocalPlayerSimple";
        b.m_pszFunction = "Script_TraceToLocalPlayerSimple";
        b.m_pAdapter = (void*)&w10cc_1406adba0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_ManualFunctions);
        b.m_pszDescription = "Get deferred trace result from eye to local player eye, return NULL if deferred trace is not available";
        b.m_pszReturnType = "TraceResults ornull";
        b.m_pszScriptName = "TraceToLocalPlayer";
        b.m_pszFunction = "Script_TraceToLocalPlayer";
        b.m_pAdapter = (void*)&w10cc_140699b60;
        b.m_pszArgTypes = "";
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Let script tell code a melee attack has started (for the attacker)";
        b.m_pszScriptName = "PlayerMelee_ExecutionStartAttacker";
        b.m_pszFunction = "PlayerMelee_ExecutionStartAttacker";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1406bd854;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699bb0(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406adb20;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Let script tell code a melee attack has started (for the target/victim)";
        b.m_pszScriptName = "PlayerMelee_ExecutionStartTarget";
        b.m_pszFunction = "PlayerMelee_ExecutionStartTarget";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1404ae3dc;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140699c20(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406adaa0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Let script tell code a melee attack has ended (for the attacker)";
        b.m_pszScriptName = "PlayerMelee_ExecutionEndAttacker";
        b.m_pszFunction = "PlayerMelee_ExecutionEndAttacker";
        b.m_pAdapter = (void*)&w10cc_1406ada40;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Let script tell code a melee attack has ended (for the target/victim)";
        b.m_pszScriptName = "PlayerMelee_ExecutionEndTarget";
        b.m_pszFunction = "PlayerMelee_ExecutionEndTarget";
        b.m_pAdapter = (void*)&w10cc_1406ad9e0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Gets the titanSoul for this entity";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetTitanSoul";
        b.m_pszFunction = "Script_GetTitanSoul";
        b.m_pAdapter = (void*)&w10cc_1406ad980;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "IsPhaseShiftedOrPending";
        b.m_pszFunction = "Script_IsPhaseShiftedOrPending";
        b.m_pAdapter = (void*)&w10cc_1406ad920;
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "PhaseShiftBegin";
        b.m_pszFunction = "Script_PhaseShiftBegin";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d1eb0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_1406995a0(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ad890;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "EnablePhaseShiftFlags";
        b.m_pszFunction = "Script_EnablePhaseShiftFlags";
        b.m_pAdapter = (void*)&w10cc_1406ad840;
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "";
        b.m_pszScriptName = "DisablePhaseShiftFlags";
        b.m_pszFunction = "Script_DisablePhaseShiftFlags";
        b.m_pAdapter = (void*)&w10cc_1406ad7f0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "PhaseShiftCancel";
        b.m_pszFunction = "Script_PhaseShiftCancel";
        b.m_pAdapter = (void*)&w10cc_1406ad7a0;
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Time left in phase shift.";
        b.m_pszScriptName = "PhaseShiftTimeRemaining";
        b.m_pszFunction = "Script_PhaseShiftTimeRemaining";
        b.m_pAdapter = (void*)&w10cc_1406ad6f0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "PhaseShiftTimePassed";
        b.m_pszFunction = "PhaseShiftTimePassed";
        b.m_pAdapter = (void*)&w10cc_1406ad640;
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Gets the entity you are about to phase shift into";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetEntityAtPhaseShiftExitPosition";
        b.m_pszFunction = "Script_GetEntityAtPhaseShiftExitPosition";
        b.m_pAdapter = (void*)&w10cc_1406ad5e0;
        b.m_nReturnType = 13;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Gets the view vector of a player or NPC. Prefer GetViewVector or GetNPCViewVector when you know whether you're working with a player or NPC.";
        b.m_pszScriptName = "GetPlayerOrNPCViewVector";
        b.m_pszFunction = "ScriptGetPlayerOrNPCViewVector";
        b.m_pAdapter = (void*)&w10cc_1406ad510;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "Returns the last time the entity fired a bullet weapon.";
        b.m_pszScriptName = "GetLastFiredTime";
        b.m_pszFunction = "GetLastFiredTime";
        b.m_pAdapter = (void*)&w10cc_1406ad460;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "AddSharedEnergy";
        b.m_pszFunction = "Script_AddSharedEnergy";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d4740;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ad3f0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "TakeSharedEnergy";
        b.m_pszFunction = "Script_TakeSharedEnergy";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d4770;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ad380;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "CanUseSharedEnergy";
        b.m_pszFunction = "Script_CanUseSharedEnergy";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d4710;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140698220(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ad300;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "GetSharedEnergyCount";
        b.m_pszFunction = "Script_GetSharedEnergyCount";
        b.m_pAdapter = (void*)&w10cc_1406ad250;
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetSharedEnergyTotal";
        b.m_pszFunction = "Script_SetSharedEnergyTotal";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d47c0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ad1e0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "GetSharedEnergyTotal";
        b.m_pszFunction = "Script_GetSharedEnergyTotal";
        b.m_pAdapter = (void*)&w10cc_1406ad130;
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "SetSharedEnergyRegenRate";
        b.m_pszFunction = "Script_SetSharedEnergyRegenRate";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d47f0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ad0c0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszScriptName = "GetSharedEnergyRegenRate";
        b.m_pszFunction = "Script_GetSharedEnergyRegenRate";
        b.m_pAdapter = (void*)&w10cc_1406ad010;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "SetSharedEnergyRegenDelay";
        b.m_pszFunction = "Script_SetSharedEnergyRegenDelay";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d4810;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406acfa0;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszScriptName = "GetSharedEnergyRegenDelay";
        b.m_pszFunction = "Script_GetSharedEnergyRegenDelay";
        b.m_pAdapter = (void*)&w10cc_1406acef0;
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszArgTypes = "float duration";
        b.m_pszScriptName = "SetSharedEnergyPenaltyDuration";
        b.m_pszFunction = "Script_SetSharedEnergyPenaltyDuration";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d4850;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ace80;
    }
    {
        ScriptFuncBinding& b = w10cc_alloc(g_w10cc_class.m_Functions);
        b.m_pszArgTypes = "int threshold";
        b.m_pszScriptName = "SetSharedEnergyLockoutThreshold";
        b.m_pszFunction = "Script_SetSharedEnergyLockoutThreshold";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&w10cc_mem_1407d4880;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        w10cc_deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&w10cc_1406ace10;
    }
}
