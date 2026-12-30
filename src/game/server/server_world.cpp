// Server-side world script binding registrations, dispatch stubs, and native entity wrappers.

#include "vscript/script_receiver.h"

struct CUtlVectorInt_SW
{
    s32* m_pElements;           // +0x00
    s64 m_nAllocationCount;     // +0x08
    s64 m_nGrowSize;            // +0x10
    s32 m_Size;                 // +0x18
};

struct ScriptFunctionBinding_SW
{
    u8 pad_00[0x3c];
    s32 m_nReturnType;          // +0x3c
    CUtlVectorInt_SW m_Params;  // +0x40
};

extern "C" u8 g_WorldBinding_165C562B0[];
extern "C" u8 g_WorldBinding_165DAD688[];
extern "C" u8 g_WorldBinding_165D2D0A0[];
extern "C" void CUtlVectorInt_EnsureCapacity_SW(CUtlVectorInt_SW* vec, s32 capacity);
extern "C" void CUtlVectorInt_Grow_SW(CUtlVectorInt_SW* vec, s64 delta);
extern "C" s32 SQScript_DispatchWorldCall_SW(ScriptBinding::VM* vm, void* desc);
extern "C" void Entity_ClampAndUpdateVecs_140D0A0D0(void* ent);
extern "C" void EnableHighlighting(void* ent);
extern "C" void DisableCollision_140D08350(void* ent);
extern "C" void ActivateCollision_140D07510(void* ent);
extern "C" void RemoveAttackableByAI_140D048A0(void* ent);
extern "C" void SetUsableValue_140D07B60(void* ent, s32 val);
extern "C" void SetIgnoreTriggerFlags_140D04610(void* ent, s32 val);
extern "C" void Entity_SetMoveType_140B5FE50(void* ent, s32 val);
extern "C" void SetMaxHealth_140D06400(void* ent, s32 val);
extern "C" void IntCall_140D06240(void* ent, s32 val);
extern "C" void SetAngleCosine_140D08690(void* ent, f32 val);
extern "C" void SetUsableFOV_140D08620(void* ent, f32 val);
extern "C" void SetUsableDistance_140D085C0(void* ent, f32 val);
extern "C" void EntDB1_SetAC8AndACC(void* ent, f32 val);
extern "C" void FloatCall_140B591E0(void* ent, f32 val);
extern "C" bool BoolQuery_140D2A21C(void* ent);
extern "C" bool BoolQuery_140D2A12C(void* ent);
extern "C" bool BoolQuery_1403CC4C0(void* ent);
extern "C" bool BoolQuery_140D2A1E0(void* ent);
extern "C" bool BoolQuery_1403CC428(void* ent);
extern "C" void* EntCV2_ReleaseSlotAC0(void* ent);
extern "C" void SQVM_PushEntObjNullGS(ScriptBinding::VM* vm, void* value);
extern "C" void* PtrQuery_140B5E5F0(void* ent);
extern "C" void* Func_140D02800(void* ent);
extern "C" void sq_pushvector_141061D30(ScriptBinding::VM* vm, void* value);
extern "C" void* PtrQuery_140B55BF0(void* ent);

static FORCEINLINE void ScriptBinding_AddParam_SW(CUtlVectorInt_SW* vec, s32 paramType)
{
    s32 idx = vec->m_Size;
    s64 needed = (s64)(idx + 1) - vec->m_nAllocationCount;
    s32 sz = idx;
    if (needed > 0)
    {
        CUtlVectorInt_Grow_SW(vec, needed);
        sz = vec->m_Size;
    }
    vec->m_Size = ++sz;
    vec->m_pElements[idx] = paramType;
}

static FORCEINLINE void ScriptBinding_Init_SW(ScriptFunctionBinding_SW* self, s32 retType, s32 paramCount)
{
    self->m_nReturnType = retType;
    *(s64*)((u8*)self + 0x50) = 1;
    CUtlVectorInt_EnsureCapacity_SW(&self->m_Params, paramCount);
}

// @decomp va=0x140c7ca30 symbol=ScriptBind_World_Init_0x140c7ca30 status=cleaned name=ScriptBind_World_Init_0x140c7ca30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7ca30(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 2);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
}

// @decomp va=0x140c7cad0 symbol=ScriptBind_World_Init_0x140c7cad0 status=cleaned name=ScriptBind_World_Init_0x140c7cad0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7cad0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140c7cba0 symbol=ScriptBind_World_Init_0x140c7cba0 status=cleaned name=ScriptBind_World_Init_0x140c7cba0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7cba0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140c7ccc0 symbol=ScriptBind_World_Init_0x140c7ccc0 status=cleaned name=ScriptBind_World_Init_0x140c7ccc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7ccc0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 4);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140c7ddf0 symbol=ScriptBind_World_Init_0x140c7ddf0 status=cleaned name=ScriptBind_World_Init_0x140c7ddf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7ddf0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 6);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
}

// @decomp va=0x140c7df40 symbol=ScriptBind_World_Init_0x140c7df40 status=cleaned name=ScriptBind_World_Init_0x140c7df40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7df40(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
}

// @decomp va=0x140c7e060 symbol=ScriptBind_World_Init_0x140c7e060 status=cleaned name=ScriptBind_World_Init_0x140c7e060 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7e060(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 6);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
}

// @decomp va=0x140c7e1b0 symbol=ScriptBind_World_Init_0x140c7e1b0 status=cleaned name=ScriptBind_World_Init_0x140c7e1b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7e1b0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
}

// @decomp va=0x140c7e2d0 symbol=ScriptBind_World_Init_0x140c7e2d0 status=cleaned name=ScriptBind_World_Init_0x140c7e2d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7e2d0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 13, 4);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
}

// @decomp va=0x140c7e3d0 symbol=ScriptBind_World_Init_0x140c7e3d0 status=cleaned name=ScriptBind_World_Init_0x140c7e3d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7e3d0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140c7e4f0 symbol=ScriptBind_World_Init_0x140c7e4f0 status=cleaned name=ScriptBind_World_Init_0x140c7e4f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7e4f0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 6);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140c7e640 symbol=ScriptBind_World_Init_0x140c7e640 status=cleaned name=ScriptBind_World_Init_0x140c7e640 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7e640(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 7);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140c7e7c0 symbol=ScriptBind_World_Init_0x140c7e7c0 status=cleaned name=ScriptBind_World_Init_0x140c7e7c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7e7c0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140c7e9f0 symbol=ScriptBind_World_Init_0x140c7e9f0 status=cleaned name=ScriptBind_World_Init_0x140c7e9f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c7e9f0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 1, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
}

// @decomp va=0x140c80440 symbol=ScriptBind_World_Init_0x140c80440 status=cleaned name=ScriptBind_World_Init_0x140c80440 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140c80440(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 6, 2);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
}

// @decomp va=0x140d10d00 symbol=ScriptBind_World_Init_0x140d10d00 status=cleaned name=ScriptBind_World_Init_0x140d10d00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d10d00(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 6);
    ScriptBinding_AddParam_SW(&self->m_Params, 6);
}

// @decomp va=0x140d10e20 symbol=ScriptBind_World_Init_0x140d10e20 status=cleaned name=ScriptBind_World_Init_0x140d10e20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d10e20(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 3, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140d10ef0 symbol=ScriptBind_World_Init_0x140d10ef0 status=cleaned name=ScriptBind_World_Init_0x140d10ef0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d10ef0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 2);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140d10f90 symbol=ScriptBind_World_Init_0x140d10f90 status=cleaned name=ScriptBind_World_Init_0x140d10f90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d10f90(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140d111a0 symbol=ScriptBind_World_Init_0x140d111a0 status=cleaned name=ScriptBind_World_Init_0x140d111a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d111a0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 6, 2);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 6);
}

// @decomp va=0x140d11240 symbol=ScriptBind_World_Init_0x140d11240 status=cleaned name=ScriptBind_World_Init_0x140d11240 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d11240(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
}

// @decomp va=0x140d114f0 symbol=ScriptBind_World_Init_0x140d114f0 status=cleaned name=ScriptBind_World_Init_0x140d114f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d114f0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 2);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
}

// @decomp va=0x140d11630 symbol=ScriptBind_World_Init_0x140d11630 status=cleaned name=ScriptBind_World_Init_0x140d11630 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d11630(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 5, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
}

// @decomp va=0x140d11870 symbol=ScriptBind_World_Init_0x140d11870 status=cleaned name=ScriptBind_World_Init_0x140d11870 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d11870(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 4);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 35);
}

// @decomp va=0x140d11ab0 symbol=ScriptBind_World_Init_0x140d11ab0 status=cleaned name=ScriptBind_World_Init_0x140d11ab0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d11ab0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 7);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 35);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
}

// @decomp va=0x140d11d70 symbol=ScriptBind_World_Init_0x140d11d70 status=cleaned name=ScriptBind_World_Init_0x140d11d70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140d11d70(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140e5bf40 symbol=ScriptBind_World_Init_0x140e5bf40 status=cleaned name=ScriptBind_World_Init_0x140e5bf40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5bf40(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 9);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140e5c1a0 symbol=ScriptBind_World_Init_0x140e5c1a0 status=cleaned name=ScriptBind_World_Init_0x140e5c1a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5c1a0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
}

// @decomp va=0x140e5c400 symbol=ScriptBind_World_Init_0x140e5c400 status=cleaned name=ScriptBind_World_Init_0x140e5c400 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5c400(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 13, 6);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 6);
}

// @decomp va=0x140e5c550 symbol=ScriptBind_World_Init_0x140e5c550 status=cleaned name=ScriptBind_World_Init_0x140e5c550 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5c550(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 13, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
}

// @decomp va=0x140e5c670 symbol=ScriptBind_World_Init_0x140e5c670 status=cleaned name=ScriptBind_World_Init_0x140e5c670 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5c670(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 13, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140e5c830 symbol=ScriptBind_World_Init_0x140e5c830 status=cleaned name=ScriptBind_World_Init_0x140e5c830 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5c830(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 2);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 6);
}

// @decomp va=0x140e5dfa0 symbol=ScriptBind_World_Init_0x140e5dfa0 status=cleaned name=ScriptBind_World_Init_0x140e5dfa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5dfa0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 3, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
}

// @decomp va=0x140e5e490 symbol=ScriptBind_World_Init_0x140e5e490 status=cleaned name=ScriptBind_World_Init_0x140e5e490 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5e490(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 13, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
}

// @decomp va=0x140e5e730 symbol=ScriptBind_World_Init_0x140e5e730 status=cleaned name=ScriptBind_World_Init_0x140e5e730 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5e730(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 4);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140e5e9b0 symbol=ScriptBind_World_Init_0x140e5e9b0 status=cleaned name=ScriptBind_World_Init_0x140e5e9b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5e9b0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140e5ead0 symbol=ScriptBind_World_Init_0x140e5ead0 status=cleaned name=ScriptBind_World_Init_0x140e5ead0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5ead0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 9);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
}

// @decomp va=0x140e5ef50 symbol=ScriptBind_World_Init_0x140e5ef50 status=cleaned name=ScriptBind_World_Init_0x140e5ef50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5ef50(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
}

// @decomp va=0x140e5f070 symbol=ScriptBind_World_Init_0x140e5f070 status=cleaned name=ScriptBind_World_Init_0x140e5f070 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5f070(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 9);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
}

// @decomp va=0x140e5f4c0 symbol=ScriptBind_World_Init_0x140e5f4c0 status=cleaned name=ScriptBind_World_Init_0x140e5f4c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5f4c0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140e5f5e0 symbol=ScriptBind_World_Init_0x140e5f5e0 status=cleaned name=ScriptBind_World_Init_0x140e5f5e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5f5e0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 9);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140e5fb30 symbol=ScriptBind_World_Init_0x140e5fb30 status=cleaned name=ScriptBind_World_Init_0x140e5fb30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5fb30(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
}

// @decomp va=0x140e5fc00 symbol=ScriptBind_World_Init_0x140e5fc00 status=cleaned name=ScriptBind_World_Init_0x140e5fc00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5fc00(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 5);
}

// @decomp va=0x140e5fda0 symbol=ScriptBind_World_Init_0x140e5fda0 status=cleaned name=ScriptBind_World_Init_0x140e5fda0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5fda0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
    ScriptBinding_AddParam_SW(&self->m_Params, 1);
}

// @decomp va=0x140e5ff00 symbol=ScriptBind_World_Init_0x140e5ff00 status=cleaned name=ScriptBind_World_Init_0x140e5ff00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5ff00(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
}

// @decomp va=0x140e5ffd0 symbol=ScriptBind_World_Init_0x140e5ffd0 status=cleaned name=ScriptBind_World_Init_0x140e5ffd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e5ffd0(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 6, 2);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
}

// @decomp va=0x140e60070 symbol=ScriptBind_World_Init_0x140e60070 status=cleaned name=ScriptBind_World_Init_0x140e60070 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e60070(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 3);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
}

// @decomp va=0x140e60140 symbol=ScriptBind_World_Init_0x140e60140 status=cleaned name=ScriptBind_World_Init_0x140e60140 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptBind_World_Init_0x140e60140(ScriptFunctionBinding_SW* self)
{
    ScriptBinding_Init_SW(self, 0, 5);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 13);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
    ScriptBinding_AddParam_SW(&self->m_Params, 34);
}

// @decomp va=0x140e5e830 symbol=SQ_World_DispatchStub_0x140e5e830 status=cleaned name=SQ_World_DispatchStub_0x140e5e830 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_World_DispatchStub_0x140e5e830(ScriptBinding::VM* vm)
{
    s32 ret = SQScript_DispatchWorldCall_SW(vm, g_WorldBinding_165C562B0);
    return ScriptBinding::Finish(vm, ret);
}

// @decomp va=0x140e5e870 symbol=SQ_World_DispatchStub_0x140e5e870 status=cleaned name=SQ_World_DispatchStub_0x140e5e870 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_World_DispatchStub_0x140e5e870(ScriptBinding::VM* vm)
{
    s32 ret = SQScript_DispatchWorldCall_SW(vm, g_WorldBinding_165DAD688);
    return ScriptBinding::Finish(vm, ret);
}

// @decomp va=0x140e5e8b0 symbol=SQ_World_DispatchStub_0x140e5e8b0 status=cleaned name=SQ_World_DispatchStub_0x140e5e8b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_World_DispatchStub_0x140e5e8b0(ScriptBinding::VM* vm)
{
    s32 ret = SQScript_DispatchWorldCall_SW(vm, g_WorldBinding_165D2D0A0);
    return ScriptBinding::Finish(vm, ret);
}

// @decomp va=0x140d136f0 symbol=SQ_ServerWorld_void0_0x140d136f0 status=cleaned name=SQ_ServerWorld_void0_0x140d136f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_void0_0x140d136f0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, Entity_ClampAndUpdateVecs_140D0A0D0);
}

// @decomp va=0x140d15d30 symbol=SQ_ServerWorld_void0_0x140d15d30 status=cleaned name=SQ_ServerWorld_void0_0x140d15d30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_void0_0x140d15d30(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, EnableHighlighting);
}

// @decomp va=0x140d179e0 symbol=SQ_ServerWorld_void0_0x140d179e0 status=cleaned name=SQ_ServerWorld_void0_0x140d179e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_void0_0x140d179e0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, DisableCollision_140D08350);
}

// @decomp va=0x140d17f70 symbol=SQ_ServerWorld_void0_0x140d17f70 status=cleaned name=SQ_ServerWorld_void0_0x140d17f70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_void0_0x140d17f70(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, ActivateCollision_140D07510);
}

// @decomp va=0x140d182d0 symbol=SQ_ServerWorld_void0_0x140d182d0 status=cleaned name=SQ_ServerWorld_void0_0x140d182d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_void0_0x140d182d0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, RemoveAttackableByAI_140D048A0);
}

// @decomp va=0x140d17e50 symbol=SQ_ServerWorld_int1_0x140d17e50 status=cleaned name=SQ_ServerWorld_int1_0x140d17e50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_int1_0x140d17e50(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, SetUsableValue_140D07B60);
}

// @decomp va=0x140d18940 symbol=SQ_ServerWorld_int1_0x140d18940 status=cleaned name=SQ_ServerWorld_int1_0x140d18940 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_int1_0x140d18940(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, SetIgnoreTriggerFlags_140D04610);
}

// @decomp va=0x140d19210 symbol=SQ_ServerWorld_int1_0x140d19210 status=cleaned name=SQ_ServerWorld_int1_0x140d19210 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_int1_0x140d19210(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, Entity_SetMoveType_140B5FE50);
}

// @decomp va=0x140d1d350 symbol=SQ_ServerWorld_int1_0x140d1d350 status=cleaned name=SQ_ServerWorld_int1_0x140d1d350 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_int1_0x140d1d350(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, SetMaxHealth_140D06400);
}

// @decomp va=0x140d1d3c0 symbol=SQ_ServerWorld_int1_0x140d1d3c0 status=cleaned name=SQ_ServerWorld_int1_0x140d1d3c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_int1_0x140d1d3c0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, IntCall_140D06240);
}

// @decomp va=0x140d17ae0 symbol=SQ_ServerWorld_flt1_0x140d17ae0 status=cleaned name=SQ_ServerWorld_flt1_0x140d17ae0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_flt1_0x140d17ae0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, SetAngleCosine_140D08690);
}

// @decomp va=0x140d17b50 symbol=SQ_ServerWorld_flt1_0x140d17b50 status=cleaned name=SQ_ServerWorld_flt1_0x140d17b50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_flt1_0x140d17b50(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, SetUsableFOV_140D08620);
}

// @decomp va=0x140d17bc0 symbol=SQ_ServerWorld_flt1_0x140d17bc0 status=cleaned name=SQ_ServerWorld_flt1_0x140d17bc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_flt1_0x140d17bc0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, SetUsableDistance_140D085C0);
}

// @decomp va=0x140d1a460 symbol=SQ_ServerWorld_flt1_0x140d1a460 status=cleaned name=SQ_ServerWorld_flt1_0x140d1a460 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_flt1_0x140d1a460(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, EntDB1_SetAC8AndACC);
}

// @decomp va=0x140d1d990 symbol=SQ_ServerWorld_flt1_0x140d1d990 status=cleaned name=SQ_ServerWorld_flt1_0x140d1d990 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_flt1_0x140d1d990(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, FloatCall_140B591E0);
}

// @decomp va=0x140d17140 symbol=SQ_ServerWorld_boolr_0x140d17140 status=cleaned name=SQ_ServerWorld_boolr_0x140d17140 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_boolr_0x140d17140(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_140D2A21C);
}

// @decomp va=0x140d18600 symbol=SQ_ServerWorld_boolr_0x140d18600 status=cleaned name=SQ_ServerWorld_boolr_0x140d18600 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_boolr_0x140d18600(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_140D2A12C);
}

// @decomp va=0x140d18660 symbol=SQ_ServerWorld_boolr_0x140d18660 status=cleaned name=SQ_ServerWorld_boolr_0x140d18660 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_boolr_0x140d18660(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_1403CC4C0);
}

// @decomp va=0x140d186c0 symbol=SQ_ServerWorld_boolr_0x140d186c0 status=cleaned name=SQ_ServerWorld_boolr_0x140d186c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_boolr_0x140d186c0(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_140D2A1E0);
}

// @decomp va=0x140d18790 symbol=SQ_ServerWorld_boolr_0x140d18790 status=cleaned name=SQ_ServerWorld_boolr_0x140d18790 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_boolr_0x140d18790(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_1403CC428);
}

// @decomp va=0x140d14370 symbol=SQ_ServerWorld_ptrr_0x140d14370 status=cleaned name=SQ_ServerWorld_ptrr_0x140d14370 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_ptrr_0x140d14370(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, EntCV2_ReleaseSlotAC0, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140d1a5f0 symbol=SQ_ServerWorld_ptrr_0x140d1a5f0 status=cleaned name=SQ_ServerWorld_ptrr_0x140d1a5f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_ptrr_0x140d1a5f0(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, PtrQuery_140B5E5F0, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140d1ba70 symbol=SQ_ServerWorld_ptrr_0x140d1ba70 status=cleaned name=SQ_ServerWorld_ptrr_0x140d1ba70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_ptrr_0x140d1ba70(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, Func_140D02800, sq_pushvector_141061D30);
}

// @decomp va=0x140d1f2a0 symbol=SQ_ServerWorld_ptrr_0x140d1f2a0 status=cleaned name=SQ_ServerWorld_ptrr_0x140d1f2a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerWorld_ptrr_0x140d1f2a0(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, PtrQuery_140B55BF0, SQVM_PushEntObjNullGS);
}
