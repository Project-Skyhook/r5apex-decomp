// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "vscript/server_script_binding.h"

using namespace ServerScriptBinding;

extern "C" bool g_Registered_16A31754C;
extern "C" ScriptClassDesc g_Class_14238DAA0;
extern "C" ScriptClassDesc g_Base_1423A29D0;
extern "C" ScriptClassDesc g_Next_1423A31D8;
extern "C" s32 SQ_EntityInt_140C8AF90(void*);
extern "C" s32 SQ_SetNetworkInteger_140C8B6F0(void*);
extern "C" s32 SQ_ServerQuery_int1_str_0x140c8b900(void*);
extern "C" s32 SQ_GetIndexedEntity_140C8B9A0(void*);
extern "C" s32 Script_ReadFloatArray_140C8BA60(void*);
extern "C" s32 Script_ReadIntArray_140C8BB50(void*);
extern "C" s32 Script_ReadFloatArray_140C8BC30(void*);
extern "C" s32 Script_ReadIntArray_140C8BD20(void*);
extern "C" s32 Script_ReadIntArray_140C8BE00(void*);
extern "C" s32 Script_ReadIntArray_140C8BEE0(void*);
extern "C" s32 Script_ReadIntArray_140C8BFC0(void*);
extern "C" s32 Script_ReadIntArray_140C8C0A0(void*);
extern "C" s32 SQ_SetTaskString_140C8C180(void*);
extern "C" s32 SQ_TypedSetIndexed_140C8C240(void*);
extern "C" s32 SQ_ServerEntMulti_int1_flt1_0x140c8c2d0(void*);
extern "C" s32 SQ_ServerEntMulti_int2_0x140c8c350(void*);
extern "C" s32 SQ_ServerEntMulti_int1_flt1_0x140c8c3d0(void*);
extern "C" s32 SQ_ServerEntMulti_int2_0x140c8c450(void*);
extern "C" s32 SQ_ServerEntMulti_int2_0x140c8c4d0(void*);
extern "C" s32 SQ_ServerEntMulti_int2_0x140c8c550(void*);
extern "C" s32 SQ_ServerEntMulti_int2_0x140c8c5d0(void*);
extern "C" s32 SQ_ServerEntMulti_int2_0x140c8c650(void*);
extern "C" s32 SQ_Server_StampCurTimeB10(void*);
extern "C" s32 SQ_ServerPlayer_void0_0x140c8c770(void*);
extern "C" s32 SQ_ServerProp_int_set_0x140c8c7c0(void*);

// @decomp va=0x140c04e10 symbol=RegisterPlayerTasklistScriptClass status=cleaned name=CPlayerTasklist::RegisterScriptClass subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterPlayerTasklistScriptClass()
{
    if (g_Registered_16A31754C)
        return;
    g_Registered_16A31754C = true;
    ScriptClassDesc& desc = g_Class_14238DAA0;
    desc.m_pszDescription = "Player Tasklist";
    desc.m_pszScriptName = "CPlayerTasklist";
    desc.m_pszClassName = "CPlayerTasklist";
    desc.m_pBaseClass = &g_Base_1423A29D0;
    desc.m_pNext = &g_Next_1423A31D8;
    u64 hash = 0;
    for (const char* p = "CPlayerTasklist"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    SQ_InsertHashPair(hash, reinterpret_cast<u64>(&desc));

    {
        ScriptFuncBinding& b = desc.m_Functions.Append<false>();
        b.m_pszArgTypes = "int teamNum";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetTasklistOnlyTransmitToSingleTeam";
        b.m_pszFunction = "SetTasklistOnlyTransmitToSingleTeam";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(5);
        b.m_pAdapter = (void*)&SQ_ServerProp_int_set_0x140c8c7c0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false>()];
        b.m_pszScriptName = "ClearAll";
        b.m_pszFunction = "ClearAll";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&SQ_ServerPlayer_void0_0x140c8c770;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false>()];
        b.m_pszScriptName = "SetNotifyTimeUpdate";
        b.m_pszFunction = "SetNotifyTimeUpdate";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&SQ_Server_StampCurTimeB10;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, false>()];
        b.m_pszArgTypes = "int intVal";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetTasklistCustomInt";
        b.m_pszFunction = "SetTasklistCustomInt";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_SetNetworkInteger_140C8B6F0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, false>()];
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "int index, int intVal";
        b.m_pszScriptName = "SetTasklistStatus";
        b.m_pszFunction = "SetTasklistStatus";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_ServerEntMulti_int2_0x140c8c650;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "int index, int intVal";
        b.m_pszScriptName = "SetTasklistType";
        b.m_pszFunction = "SetTasklistType";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_ServerEntMulti_int2_0x140c8c5d0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "int index, int intVal";
        b.m_pszScriptName = "SetTasklistCountGoal";
        b.m_pszFunction = "SetTasklistCountGoal";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_ServerEntMulti_int2_0x140c8c550;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.Append<false>();
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "int index, int intVal";
        b.m_pszScriptName = "SetTasklistCountNow";
        b.m_pszFunction = "SetTasklistCountNow";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddParameter(5);
        b.m_ParamVec.AddParameter(5);
        b.m_pAdapter = (void*)&SQ_ServerEntMulti_int2_0x140c8c4d0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendArgument<false>();
        b.m_pszArgTypes = "int index, int flags";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetTasklistFlags";
        b.m_pszFunction = "SetTasklistFlags";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_ServerEntMulti_int2_0x140c8c450;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszArgTypes = "int index, float gametimeVal";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetTasklistGameTime";
        b.m_pszFunction = "SetTasklistGameTime";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&SQ_ServerEntMulti_int1_flt1_0x140c8c3d0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "int index, int intVal";
        b.m_pszScriptName = "SetTasklistInt";
        b.m_pszFunction = "SetTasklistInt";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_ServerEntMulti_int2_0x140c8c350;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszArgTypes = "int index, float floatVal";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetTasklistFloat";
        b.m_pszFunction = "SetTasklistFloat";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&SQ_ServerEntMulti_int1_flt1_0x140c8c2d0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszArgTypes = "int index, entity ent";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetTasklistEntity";
        b.m_pszFunction = "SetTasklistEntity";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = (void*)&SQ_TypedSetIndexed_140C8C240;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszArgTypes = "int index, string stringVal";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetTasklistString";
        b.m_pszFunction = "SetTasklistString";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&SQ_SetTaskString_140C8C180;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszScriptName = "GetTasklistCustomInt";
        b.m_pszFunction = "GetTasklistCustomInt";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&SQ_EntityInt_140C8AF90;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetTasklistStatus";
        b.m_pszFunction = "GetTasklistStatus";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Script_ReadIntArray_140C8C0A0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetTasklistType";
        b.m_pszFunction = "GetTasklistType";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Script_ReadIntArray_140C8BFC0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetTasklistCountGoal";
        b.m_pszFunction = "GetTasklistCountGoal";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Script_ReadIntArray_140C8BEE0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetTasklistCountNow";
        b.m_pszFunction = "GetTasklistCountNow";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Script_ReadIntArray_140C8BE00;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetTasklistFlags";
        b.m_pszFunction = "GetTasklistFlags";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Script_ReadIntArray_140C8BD20;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszReturnType = "float";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetTasklistGameTime";
        b.m_pszFunction = "GetTasklistGameTime";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Script_ReadFloatArray_140C8BC30;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetTasklistInt";
        b.m_pszFunction = "GetTasklistInt";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Script_ReadIntArray_140C8BB50;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszReturnType = "float";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetTasklistFloat";
        b.m_pszFunction = "GetTasklistFloat";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Script_ReadFloatArray_140C8BA60;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszReturnType = "entity";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetTasklistEntity";
        b.m_pszFunction = "GetTasklistEntity";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_GetIndexedEntity_140C8B9A0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszReturnType = "string";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetTasklistString";
        b.m_pszFunction = "GetTasklistString";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_ServerQuery_int1_str_0x140c8b900;
    }
}
