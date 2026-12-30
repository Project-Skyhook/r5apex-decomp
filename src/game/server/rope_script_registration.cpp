// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "vscript/server_script_binding.h"

using namespace ServerScriptBinding;

extern "C" bool g_Registered_16A34F7A8;
extern "C" ScriptClassDesc g_Class_1427BC600;
extern "C" ScriptClassDesc g_Base_1423A29D0;
extern "C" ScriptClassDesc g_Next_1423A31D8;
extern "C" s32 SQ_EntityInt_140E68400(void*);
extern "C" s32 SQ_Server_SetNetUIntB50(void*);
extern "C" s32 SQ_SetNetworkFlag_140E68560(void*);
extern "C" s32 SQ_SetNetworkFlag_140E68600(void*);
extern "C" s32 SQ_ClearFlag_140E686A0(void*);
extern "C" s32 SQ_SetFlag_140E68750(void*);
extern "C" s32 SQ_SetNetworkFlag_140E68800(void*);
extern "C" s32 SQ_SetNetworkFlag_140E688A0(void*);
extern "C" s32 SQ_ServerEnt_int1_0x140e68940(void*);
extern "C" s32 SQ_ServerEnt_int1_0x140e689b0(void*);
extern "C" s32 SQ_SetNetworkInteger_140E68A20(void*);
extern "C" s32 SQ_ServerEnt_flt1_0x140e68ac0(void*);
extern "C" s32 SQ_ServerEnt_flt1_0x140e68b30(void*);
extern "C" s32 SQ_ServerEnt_flt1_0x140e68ba0(void*);
extern "C" s32 SQ_SetNetworkInteger_140E68C10(void*);
extern "C" s32 SQ_SetNetworkFlag_140E68CB0(void*);
extern "C" s32 SQ_NetUpdateFlag_140e68d50(void*);
extern "C" s32 SQ_NetUpdateFlag_140e68de0(void*);
extern "C" s32 SQ_EntFloat5_0x140e68e70(void*);

// @decomp va=0x140e01680 size=6566 symbol=RegisterRopeScriptClass status=cleaned name=CRopeKeyframe::RegisterScriptClass subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterRopeScriptClass()
{
    if (g_Registered_16A34F7A8)
        return;
    g_Registered_16A34F7A8 = true;
    ScriptClassDesc& desc = g_Class_1427BC600;
    desc.m_pszDescription = "Rope";
    desc.m_pszScriptName = "CRopeKeyframe";
    desc.m_pszClassName = "CRopeKeyframe";
    desc.m_pBaseClass = &g_Base_1423A29D0;
    desc.m_pNext = &g_Next_1423A31D8;
    u64 hash = 0;
    for (const char* p = "CRopeKeyframe"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    SQ_InsertHashPair(hash, reinterpret_cast<u64>(&desc));


    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, true>()];
        b.m_pszDescription = "Makes the rope wiggle, straightening as it reaches a max length or max time, to simulate fast motion. maxlen, magnitude, speed, duration, fadeDuration. Wiggle fades as length reaches maxlen and within fadeDuration seconds of duration. Magnitude scales with rope length.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "RopeWiggle";
        b.m_pszFunction = "RopeWiggle";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 5);
        b.m_ParamVec.AddParameter(1);
        b.m_ParamVec.AddParameter(1);
        b.m_ParamVec.AddParameter(1);
        b.m_ParamVec.AddParameter(1);
        b.m_ParamVec.AddParameter(1);
        b.m_pAdapter = (void*)&SQ_EntFloat5_0x140e68e70;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.AppendByOffset<true>();
        b.m_pszDescription = "Allows the zipline to be used";
        b.m_pszScriptName = "RopeZipline_Enable";
        b.m_pszFunction = "RopeZipline_Enable";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&SQ_NetUpdateFlag_140e68de0;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.AppendByOffset<true>();
        b.m_pszDescription = "Disallow using the zipline";
        b.m_pszScriptName = "RopeZipline_Disable";
        b.m_pszFunction = "RopeZipline_Disable";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&SQ_NetUpdateFlag_140e68d50;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.AppendArgument<true>();
        b.m_pszDescription = "Enables/Disable automatic resting state for ropes. Can be used to disable resting for entities that will constantly move.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetCanEnterRestingState";
        b.m_pszFunction = "Script_SetCanEnterRestingState";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(6);
        b.m_pAdapter = (void*)&SQ_SetNetworkFlag_140E68CB0;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Sets the falloff length for the directional constraint for endpoint attachments.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetDirectionConstraintFalloff";
        b.m_pszFunction = "Script_SetDirectionConstraintFalloff";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(5);
        b.m_pAdapter = (void*)&SQ_SetNetworkInteger_140E68C10;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Sets the directional constraint strength for endpoint attachments. [0, 1] Higher values will keep the rope endpoints aligned with the start/end attachments.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetDirectionConstraintStrength";
        b.m_pszFunction = "Script_SetDirectionConstraintStrength";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(1);
        b.m_pAdapter = (void*)&SQ_ServerEnt_flt1_0x140e68ba0;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Sets the dampening factor applied to rope node velocities during physics simulation. [0,1] Lower values will make the rope seem more floaty/weightless.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetPhysicsDampening";
        b.m_pszFunction = "Script_SetPhysicsDampening";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(1);
        b.m_pAdapter = (void*)&SQ_ServerEnt_flt1_0x140e68b30;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Sets the tension of the rope. (default is 3)";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetTension";
        b.m_pszFunction = "Script_SetTension";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(1);
        b.m_pAdapter = (void*)&SQ_ServerEnt_flt1_0x140e68ac0;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, false>()];
        b.m_pszDescription = "Sets the amount of slack the rope is given.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetSlack";
        b.m_pszFunction = "Script_SetSlack";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(5);
        b.m_pAdapter = (void*)&SQ_SetNetworkInteger_140E68A20;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Sets the subdivision slice count, around its' circumference, for the rope mesh. This will increase the roundness of the rope when not using a billboarded material. (default is 4) ";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetSubdivisionSliceCount";
        b.m_pszFunction = "Script_SetSubdivisionSliceCount";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(5);
        b.m_pAdapter = (void*)&SQ_ServerEnt_int1_0x140e689b0;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Sets the subdivision stack count, along the length of the rope. This will increase the smoothness along the rope segments. (default is6 ) ";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetSubdivisionStackCount";
        b.m_pszFunction = "Script_SetSubdivisionStackCount";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(5);
        b.m_pAdapter = (void*)&SQ_ServerEnt_int1_0x140e68940;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Activates/Deactivates directional constraints for the start point based on the attachment. This will make the rope start point align with the attachment.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_ActivateStartDirectionConstraints";
        b.m_pszFunction = "ActivateStartDirectionConstraints";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(6);
        b.m_pAdapter = (void*)&SQ_SetNetworkFlag_140E688A0;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Activates/Deactivates directional constraints for the end point based on the attachment. This will make the rope end point align with the attachment.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_ActivateEndDirectionConstraints";
        b.m_pszFunction = "ActivateEndDirectionConstraints";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(6);
        b.m_pAdapter = (void*)&SQ_SetNetworkFlag_140E68800;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Attaches the rope to the set attachment. 0: Start point 1: End point";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_AttachPoint";
        b.m_pszFunction = "AttachPoint";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(5);
        b.m_pAdapter = (void*)&SQ_SetFlag_140E68750;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Detaches the rope to the set attachment. 0: Start point 1: End point";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_DetachPoint";
        b.m_pszFunction = "DetachPoint";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(5);
        b.m_pAdapter = (void*)&SQ_ClearFlag_140E686A0;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Enables/Disables collision on the rope. Only collides with the world and static props.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetCollisionEnabled";
        b.m_pszFunction = "SetCollisionEnabled";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(6);
        b.m_pAdapter = (void*)&SQ_SetNetworkFlag_140E68600;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Enables/Disables rope gravity.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetGravityEnabled";
        b.m_pszFunction = "SetGravityEnabled";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(6);
        b.m_pAdapter = (void*)&SQ_SetNetworkFlag_140E68560;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Sets the length of the rope.";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "Rope_SetLength";
        b.m_pszFunction = "SetLength";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(1);
        b.m_pAdapter = (void*)&SQ_Server_SetNetUIntB50;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Gets the length of the rope.";
        b.m_pszScriptName = "Rope_GetLength";
        b.m_pszFunction = "GetLength";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&SQ_EntityInt_140E68400;
    }
}
