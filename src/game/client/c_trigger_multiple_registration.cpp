// @decomp-flags /Ob1 /d2SSAOptimizerCFG- /GA
// @decomp-remove-flags /GT
#include "client_class_bindings.h"

struct SQVM_CEG;
struct SQVM_CES;
namespace ScriptNumeric { struct VM; }

namespace ClientClassBindings
{
extern "C" bool g_reg_16A2AB924;
extern "C" ScriptClassDesc g_ClientDesc_1422D5120;
extern "C" ScriptClassDesc g_base_141F30CF0;
extern "C" s32 SQ_ClientEnt_bool0_70c640(SQVM_CEG*);
extern "C" s32 SQ_TestInstance_14070C5C0(ScriptNumeric::VM*);
extern "C" s32 SQ_ClientEnt_vm_call_709de0(SQVM_CES*);

} // namespace ClientClassBindings
using namespace ClientClassBindings;

// @decomp va=0x1406d9b10 symbol=Register_C_TriggerMultipleClientSide status=cleaned name=Register_C_TriggerMultipleClientSide subsys=client_entities
extern "C" DECOMP_NOINLINE void Register_C_TriggerMultipleClientSide()
{
    if (g_reg_16A2AB924)
        return;
    g_reg_16A2AB924 = true;
    g_ClientDesc_1422D5120.m_pszDescription = "TriggerMultipleClientSide";
    g_ClientDesc_1422D5120.m_pszScriptName = "C_TriggerMultipleClientSide";
    g_ClientDesc_1422D5120.m_pszClassName = "C_TriggerMultipleClientSide";
    g_ClientDesc_1422D5120.m_pBaseClass = &g_base_141F30CF0;
    g_ClientDesc_1422D5120.m_pNext = nullptr;

    {
        const s32 index = g_ClientDesc_1422D5120.m_Functions.AddToTail<false>();
        ScriptFuncBinding& binding = g_ClientDesc_1422D5120.m_Functions.m_pMemory[index];
        binding.m_pszDescription = "Tests if the trigger is being touched by any entity that can trigger it.";
        binding.m_pszScriptName = "IsTouched";
        binding.m_pszFunction = "Script_IsTouched";
        binding.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_bool0_70c640);
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 6;
    }
    {
        const s32 index = g_ClientDesc_1422D5120.m_Functions.AddToTail<true>();
        ScriptFuncBinding& binding = g_ClientDesc_1422D5120.m_Functions.m_pMemory[index];
        binding.m_pszDescription = "Tests if the trigger contains a given entity.";
        auto& paramTypes = binding.m_pParamTypes;
        paramTypes = nullptr;
        binding.m_pszScriptName = "IsTouching";
        binding.m_pszFunction = "Script_IsTouching";
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 6;
        binding.m_ParamVec.ReserveParameters(1);
        binding.m_ParamVec.AddParameter(0xd);
        binding.m_pAdapter = reinterpret_cast<void*>(&SQ_TestInstance_14070C5C0);
    }
    {
        const s32 index = g_ClientDesc_1422D5120.m_ManualFunctions.AddToTail<true>();
        ScriptFuncBinding& binding = g_ClientDesc_1422D5120.m_ManualFunctions.m_pMemory[index];
        binding.m_pszDescription = "Get array of touching entities";
        binding.m_pszReturnType = "array< entity >";
        binding.m_pszArgTypes = "";
        binding.m_pszScriptName = "GetTouchingEntities";
        binding.m_pszFunction = "Script_GetTouchingEntities";
        binding.m_b28 = 0;
        binding.m_nFlags = 0;
        binding.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_vm_call_709de0);
    }
}
