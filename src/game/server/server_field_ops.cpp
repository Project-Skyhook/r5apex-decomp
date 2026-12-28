#include "tier0/platform.h"

namespace
{
template<class T>
FORCEINLINE T& Field(void* self, int offset)
{
    return *reinterpret_cast<T*>(static_cast<byte*>(self) + offset);
}

template<class T>
FORCEINLINE const T& Field(const void* self, int offset)
{
    return *reinterpret_cast<const T*>(static_cast<const byte*>(self) + offset);
}
}

extern u32 g_Field_14D4ECBF4;
extern u64 g_Field_14D4EC388;
extern u64 g_Field_16981D1A0;
extern u64 g_Field_16981D1A8;
extern u64 g_Field_16981D1C0;
extern u8 g_Field_141721BAA;
extern u8 g_Field_14D4E6FBB;
extern u8 g_Field_14D4ECBDC;
extern u8 g_Field_14D4ECBDE;

// @decomp va=0x140c149f0 symbol=CRopeKeyframe_ReadBits_140c149f0 status=matched name=CRopeKeyframe::vfunc_100 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 CRopeKeyframe_ReadBits_140c149f0(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0xb10) >> 0xa) & 1);
}

// @decomp va=0x140c15810 symbol=Server_At_140c15810 status=matched name=shared_vfunc_c15810 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 Server_At_140c15810(const void* self, int index)
{
    return reinterpret_cast<const u8*>(static_cast<const byte*>(self) + 0xb10)[index];
}

// @decomp va=0x140c15820 symbol=CScriptNetData_SNDC_GLOBAL_At_140c15820 status=matched name=CScriptNetData_SNDC_GLOBAL::vfunc_282 subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 CScriptNetData_SNDC_GLOBAL_At_140c15820(const void* self, int index)
{
    return reinterpret_cast<const u16*>(static_cast<const byte*>(self) + 0xb20)[index];
}

// @decomp va=0x140c16100 symbol=CScriptNetData_SNDC_TITAN_SOUL_At_140c16100 status=matched name=CScriptNetData_SNDC_TITAN_SOUL::vfunc_282 subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 CScriptNetData_SNDC_TITAN_SOUL_At_140c16100(const void* self, int index)
{
    return reinterpret_cast<const u16*>(static_cast<const byte*>(self) + 0xb18)[index];
}

// @decomp va=0x140c17920 symbol=CScriptNetData_SNDC_DEATH_BOX_At_140c17920 status=matched name=CScriptNetData_SNDC_DEATH_BOX::vfunc_282 subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 CScriptNetData_SNDC_DEATH_BOX_At_140c17920(const void* self, int index)
{
    return reinterpret_cast<const u16*>(static_cast<const byte*>(self) + 0xb12)[index];
}

// @decomp va=0x140c8a200 symbol=Server_Set_140c8a200 status=matched name=shared_vfunc_c8a200 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_Set_140c8a200(void*, void** object)
{
    Field<u32>(*object, 0x18) = 0;
}

// @decomp va=0x140cc9d10 symbol=Server_Set_140cc9d10 status=matched name=shared_vfunc_cc9d10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_Set_140cc9d10(void* self)
{
    Field<u32>(self, 0x230) |= 0x10000000;
}

// @decomp va=0x140d21260 symbol=CUtlVectorDataOps_IsZero_140d21260 status=matched name=CUtlVectorDataOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CUtlVectorDataOps_IsZero_140d21260(void*, void** object)
{
    return Field<u64>(*object, 0x4100) == 0;
}

// @decomp va=0x140d21270 symbol=CUtlVectorDataOps_Set_140d21270 status=matched name=CUtlVectorDataOps::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CUtlVectorDataOps_Set_140d21270(void*, void** object)
{
    Field<u64>(*object, 0x4100) = 0;
}

// @decomp va=0x140d26d80 symbol=CUtlVectorDataOps_IsZero_140d26d80 status=matched name=CUtlVectorDataOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CUtlVectorDataOps_IsZero_140d26d80(void*, void** object)
{
    return Field<u64>(*object, 0x50) == 0;
}

// @decomp va=0x140d26d90 symbol=CUtlVectorDataOps_Set_140d26d90 status=matched name=CUtlVectorDataOps::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CUtlVectorDataOps_Set_140d26d90(void*, void** object)
{
    Field<u64>(*object, 0x50) = 0;
}

// @decomp va=0x140d2abd0 symbol=CBaseHelicopter_Check_140d2abd0 status=matched name=CBaseHelicopter::vfunc_495 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CBaseHelicopter_Check_140d2abd0(const void* self)
{
    return Field<u8>(self, 0x499) != 0;
}

// @decomp va=0x140d341a0 symbol=Server_Copy_140d341a0 status=matched name=shared_vfunc_d341a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u64* Server_Copy_140d341a0(const void* self, u64* result)
{
    *result = Field<u64>(self, 0xc8);
    return result;
}

// @decomp va=0x140d34230 symbol=Server_Copy_140d34230 status=matched name=shared_vfunc_d34230 subsys=server_and_world
extern "C" DECOMP_NOINLINE u64* Server_Copy_140d34230(const void* self, u64* result)
{
    *result = Field<u64>(self, 0xe8);
    return result;
}

// @decomp va=0x140d53da0 symbol=CStringTableSaveRestoreOps_Set_140d53da0 status=matched name=CStringTableSaveRestoreOps::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CStringTableSaveRestoreOps_Set_140d53da0(void*, void** object)
{
    Field<u32>(*object, 0) = 0xffff;
}

// @decomp va=0x140d55f30 symbol=CServerGameDLL_Read_140d55f30 status=matched name=CServerGameDLL::vfunc_18 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 CServerGameDLL_Read_140d55f30(void*)
{
    return g_Field_14D4ECBDC;
}

// @decomp va=0x140d56c20 symbol=CServerGameDLL_Set_140d56c20 status=matched name=CServerGameDLL::vfunc_30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_Set_140d56c20(void*, u8 value)
{
    g_Field_14D4ECBDE = value;
}

// @decomp va=0x140d576b0 symbol=CServerGameDLL_Read_140d576b0 status=matched name=CServerGameDLL::vfunc_66 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 CServerGameDLL_Read_140d576b0(void*)
{
    return g_Field_141721BAA;
}

// @decomp va=0x140d58760 symbol=CServerGameDLL_Read_140d58760 status=matched name=CServerGameDLL::vfunc_13 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 CServerGameDLL_Read_140d58760(void*)
{
    return g_Field_14D4E6FBB;
}

// @decomp va=0x140d58770 symbol=CServerGameDLL_Set_140d58770 status=matched name=CServerGameDLL::vfunc_14 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_Set_140d58770(void*)
{
    g_Field_14D4E6FBB = 1;
}

// @decomp va=0x140d5f900 symbol=CServerGameClients_Set_140d5f900 status=matched name=CServerGameClients::vfunc_14 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameClients_Set_140d5f900(void*, u32 value)
{
    g_Field_14D4ECBF4 = value;
}

// @decomp va=0x140d5f960 symbol=CServerGameClients_Set_140d5f960 status=matched name=CServerGameClients::vfunc_20 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CServerGameClients_Set_140d5f960(void*)
{
    return g_Field_14D4EC388 != 0;
}

// @decomp va=0x140d86da0 symbol=CUtlVectorDataOps_IsZero_140d86da0 status=matched name=CUtlVectorDataOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CUtlVectorDataOps_IsZero_140d86da0(void*, void** object)
{
    return Field<u64>(*object, 0x10) == 0;
}

// @decomp va=0x140d86db0 symbol=CUtlVectorDataOps_Set_140d86db0 status=matched name=CUtlVectorDataOps::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CUtlVectorDataOps_Set_140d86db0(void*, void** object)
{
    Field<u64>(*object, 0x10) = 0;
}

// @decomp va=0x140d8a790 symbol=CPhysicsProp_Check_140d8a790 status=matched name=CPhysicsProp::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CPhysicsProp_Check_140d8a790(const void* self)
{
    return Field<u8>(self, 0x134) == 0;
}

// @decomp va=0x140d8f890 symbol=CModInventoryDataOps_Set_140d8f890 status=matched name=CModInventoryDataOps::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CModInventoryDataOps_Set_140d8f890(void*, void** object)
{
    Field<u32>(*object, 0) = 0xff7fff;
}

// @decomp va=0x140e39340 symbol=CCheckClient_Set_140e39340 status=matched name=CCheckClient::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CCheckClient_Set_140e39340(void* self)
{
    Field<u32>(self, 0x18) = 1;
    Field<u32>(self, 0x1c) = 0xbf800000;
}

// @decomp va=0x140e59b30 symbol=CEntityClassList_Set_140e59b30 status=matched name=CEntityClassList::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEntityClassList_Set_140e59b30(void*)
{
    g_Field_16981D1A0 = 0;
}

// @decomp va=0x140e5ac30 symbol=CEntityClassList_Set_140e5ac30 status=matched name=CEntityClassList::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEntityClassList_Set_140e5ac30(void*)
{
    g_Field_16981D1A8 = 0;
}

// @decomp va=0x140e5b610 symbol=CEntityClassList_Set_140e5b610 status=matched name=CEntityClassList::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEntityClassList_Set_140e5b610(void*)
{
    g_Field_16981D1C0 = 0;
}

// @decomp va=0x140e5b710 symbol=Server_Set_140e5b710 status=matched name=sub_140e5b710 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32* Server_Set_140e5b710(u32* self)
{
    *self = 0xffffffff;
    return self;
}

// @decomp va=0x140e7c910 symbol=CUtlVectorDataOps_IsZero_140e7c910 status=matched name=CUtlVectorDataOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CUtlVectorDataOps_IsZero_140e7c910(void*, void** object)
{
    return Field<u64>(*object, 0x40) == 0;
}

// @decomp va=0x140e7c920 symbol=CUtlVectorDataOps_Set_140e7c920 status=matched name=CUtlVectorDataOps::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CUtlVectorDataOps_Set_140e7c920(void*, void** object)
{
    Field<u64>(*object, 0x40) = 0;
}
