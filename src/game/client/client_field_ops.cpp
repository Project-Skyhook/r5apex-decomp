#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client field accessors: CHLClient, CViewRender, CClientThinkList, and entity flag/slot ops.
// ---------------------------------------------------------------------------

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

extern u32 g_Field_1422B6BCC;
extern u32 g_Field_1423356E0;
extern u32 g_Field_14D433B38;
extern u64 g_Field_1696DDA58;
extern u8 g_Field_1422B7E88;
extern u8 g_Field_1422C75DA;
extern u8 g_Field_14D415271;
extern u8 g_Field_14D415273;
extern u8 g_Field_14D47521F;
extern u8 g_Field_16432AAC6;

// @decomp va=0x1405c06e0 symbol=CHLClient_Set_1405c06e0 status=cleaned name=CHLClient::vfunc_55 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Set_1405c06e0(void*)
{
    g_Field_16432AAC6 = 0;
}

// @decomp va=0x1405c06f0 symbol=CHLClient_Set_1405c06f0 status=cleaned name=CHLClient::vfunc_56 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Set_1405c06f0(void*)
{
    g_Field_16432AAC6 = 1;
}

// @decomp va=0x1405c17b0 symbol=CHLClient_Set_1405c17b0 status=cleaned name=CHLClient::vfunc_87 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Set_1405c17b0(void*)
{
    g_Field_14D415273 = 0;
}

// @decomp va=0x1405c17c0 symbol=CHLClient_Set_1405c17c0 status=cleaned name=CHLClient::vfunc_88 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Set_1405c17c0(void*)
{
    g_Field_14D415273 = 1;
}

// @decomp va=0x1405c19b0 symbol=CHLClient_Read_1405c19b0 status=cleaned name=CHLClient::vfunc_97 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 CHLClient_Read_1405c19b0(void*)
{
    return g_Field_1422C75DA;
}

// @decomp va=0x1405c1f50 symbol=CHLClient_Set_1405c1f50 status=cleaned name=CHLClient::vfunc_106 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Set_1405c1f50(void*, u8 value)
{
    g_Field_14D47521F = value;
}

// @decomp va=0x1405c2cc0 symbol=CHLClient_Set_1405c2cc0 status=cleaned name=CHLClient::vfunc_118 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Set_1405c2cc0(void*, u32 value)
{
    g_Field_14D433B38 = value;
}

// @decomp va=0x1405d46e0 symbol=CViewRender_At_1405d46e0 status=cleaned name=CViewRender::vfunc_16 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 CViewRender_At_1405d46e0(const void* self, s8 index)
{
    return reinterpret_cast<const u64*>(static_cast<const byte*>(self) + 0x1a93d0)[index];
}

// @decomp va=0x1405d6980 symbol=CClientThinkList_Set_1405d6980 status=cleaned name=CClientThinkList::vfunc_4 subsys=client_entities
extern "C" DECOMP_NOINLINE void CClientThinkList_Set_1405d6980(void* self)
{
    Field<u32>(self, 0x58) = 0;
}

// @decomp va=0x1405d7440 symbol=Client_Set_1405d7440 status=cleaned name=Client_Set_1405d7440 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_1405d7440(void*)
{
    g_Field_1422B6BCC = 0;
}

// @decomp va=0x1405e2ee0 symbol=Client_Set_1405e2ee0 status=cleaned name=Client_Set_1405e2ee0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_1405e2ee0(void* self)
{
    Field<u8>(self, 0xa24) = 0;
    Field<u32>(self, 0xa48) = 0;
}

// @decomp va=0x1405ef110 symbol=Client_ReadBits_1405ef110 status=cleaned name=Client_ReadBits_1405ef110 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 Client_ReadBits_1405ef110(const void* self)
{
    return static_cast<u8>((Field<u8>(self, 0x3c) >> 2) & 1);
}

// @decomp va=0x1405f6d40 symbol=Client_Set_1405f6d40 status=cleaned name=Client_Set_1405f6d40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_1405f6d40(void* self)
{
    Field<u32>(self, 0x1038) = Field<u32>(self, 0xe30);
}

// @decomp va=0x1405fad80 symbol=C_BoneFollower_Copy_1405fad80 status=cleaned name=C_BoneFollower::vfunc_124 subsys=client_entities
extern "C" DECOMP_NOINLINE u32* C_BoneFollower_Copy_1405fad80(const void* self, u32* result)
{
    *result = Field<u32>(self, 0x43c);
    return result;
}

// @decomp va=0x140618370 symbol=Client_ReadBits_140618370 status=cleaned name=Client_ReadBits_140618370 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 Client_ReadBits_140618370(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x750) & 1);
}

// @decomp va=0x140618380 symbol=Client_Check_140618380 status=cleaned name=Client_Check_140618380 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_140618380(const void* self)
{
    return Field<u32>(self, 0x734) != 0;
}

// @decomp va=0x140618390 symbol=Client_Check_140618390 status=cleaned name=Client_Check_140618390 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_140618390(const void* self)
{
    return Field<u32>(self, 0x738) != 0;
}

// @decomp va=0x140619c60 symbol=Client_Set_140619c60 status=cleaned name=Client_Set_140619c60 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_140619c60(void* self)
{
    Field<u32>(self, 0x31c) = 0;
}

// @decomp va=0x140619e50 symbol=Client_Increment_140619e50 status=cleaned name=Client_Increment_140619e50 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Increment_140619e50(void* self)
{
    ++Field<u32>(self, 0x384);
}

// @decomp va=0x140619e80 symbol=Client_Address_140619e80 status=cleaned name=Client_Address subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_Address_140619e80(void* self)
{
    return static_cast<byte*>(self) - 0x18;
}

// @decomp va=0x14061e1c0 symbol=Client_Set_14061e1c0 status=cleaned name=Client_Set_14061e1c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_14061e1c0(void* self, u16 value)
{
    Field<u16>(self, 0x7a0) = value;
}

// @decomp va=0x1406208f0 symbol=Client_Copy_1406208f0 status=cleaned name=Client_Copy subsys=client_entities
extern "C" DECOMP_NOINLINE u64* Client_Copy_1406208f0(const void* self, u64* result)
{
    *result = Field<u64>(self, 0x518);
    return result;
}

// @decomp va=0x140621570 symbol=Client_Check_140621570 status=cleaned name=Client_Check_140621570 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_140621570(const void* self)
{
    return Field<u64>(self, 0x768) != 0;
}

// @decomp va=0x140625f70 symbol=Client_Check_140625f70 status=cleaned name=Client_Check_140625f70 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_140625f70(const void* self)
{
    return Field<u32>(self, 0xa20) == 1;
}

// @decomp va=0x140633650 symbol=Client_Set_140633650 status=cleaned name=Client_Set_140633650 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_140633650(void* self)
{
    Field<u8>(self, 0xa2e) = 0;
}

// @decomp va=0x140648620 symbol=C_StatueProp_Check_140648620 status=cleaned name=C_StatueProp::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_StatueProp_Check_140648620(const void* self)
{
    return Field<u8>(self, 8) == 0;
}

// @decomp va=0x140649d10 symbol=Client_Set_140649d10 status=cleaned name=Client_Set_140649d10 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_140649d10(void*)
{
    g_Field_1422B7E88 = 0;
}

// @decomp va=0x14067adf0 symbol=C_Player_Set_14067adf0 status=cleaned name=C_Player::vfunc_20 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Player_Set_14067adf0(void* self)
{
    Field<u8>(self, 0x3b0c) = 1;
}

// @decomp va=0x14067b3e0 symbol=Client_Set_14067b3e0 status=cleaned name=Client_Set_14067b3e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_14067b3e0(void* self)
{
    Field<u32>(self, 0x3ad8) |= 1;
}

// @decomp va=0x14067b3f0 symbol=Client_Set_14067b3f0 status=cleaned name=Client_Set_14067b3f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_14067b3f0(void* self)
{
    Field<u32>(self, 0x3ad8) &= 0xfffffffe;
}

// @decomp va=0x14067b400 symbol=Client_ReadBits_14067b400 status=cleaned name=Client_ReadBits_14067b400 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 Client_ReadBits_14067b400(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x3ad8) & 1);
}

// @decomp va=0x14067b410 symbol=Client_Set_14067b410 status=cleaned name=Client_Set_14067b410 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Set_14067b410(void*)
{
    return g_Field_1423356E0 != 0;
}

// @decomp va=0x14067b480 symbol=Client_Set_14067b480 status=cleaned name=Client_Set_14067b480 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_14067b480(void* self)
{
    Field<u32>(self, 0x3ad8) |= 2;
}

// @decomp va=0x14067b490 symbol=Client_Set_14067b490 status=cleaned name=Client_Set_14067b490 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_14067b490(void* self)
{
    Field<u32>(self, 0x3ad8) &= 0xfffffffd;
}

// @decomp va=0x14067b4b0 symbol=Client_Set_14067b4b0 status=cleaned name=Client_Set_14067b4b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_14067b4b0(void* self)
{
    Field<u32>(self, 0x3ad8) |= 4;
}

// @decomp va=0x14067b4c0 symbol=Client_Set_14067b4c0 status=cleaned name=Client_Set_14067b4c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_14067b4c0(void* self)
{
    Field<u32>(self, 0x3ad8) &= 0xfffffffb;
}

// @decomp va=0x14067e610 symbol=Client_Set_14067e610 status=cleaned name=Client_Set_14067e610 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_14067e610(void* self)
{
    Field<u32>(self, 0x3bf0) = 0;
}

// @decomp va=0x140686460 symbol=Client_Set_140686460 status=cleaned name=Client_Set_140686460 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_140686460(void* self)
{
    Field<u8>(self, 0x40e8) = 1;
}

// @decomp va=0x1406d9970 symbol=Client_Check_1406d9970 status=cleaned name=Client_Check_1406d9970 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_1406d9970(const void* self)
{
    return Field<s32>(self, 0xad8) > 0;
}

// @decomp va=0x1407094e0 symbol=C_EntityClassList_Set_1407094e0 status=cleaned name=C_EntityClassList::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_EntityClassList_Set_1407094e0(void*)
{
    g_Field_1696DDA58 = 0;
}

// @decomp va=0x140735760 symbol=CParticleEffect_ReadNested_140735760 status=cleaned name=CParticleEffect::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 CParticleEffect_ReadNested_140735760(const void* self)
{
    return Field<u8>(Field<void*>(self, -0x6c8), 0x1db);
}

// @decomp va=0x140737830 symbol=Client_Set_140737830 status=cleaned name=Client_Set_140737830 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_140737830(void*)
{
    g_Field_14D415271 = 1;
}

// @decomp va=0x140744d70 symbol=CExampleEffect_Set_140744d70 status=cleaned name=CExampleEffect::Init subsys=client_entities
extern "C" DECOMP_NOINLINE void CExampleEffect_Set_140744d70(void* self)
{
    Field<u8>(self, 8) = 0;
}

// @decomp va=0x140748910 symbol=BitmapImage_Copy_140748910 status=cleaned name=BitmapImage::GetColor subsys=client_entities
extern "C" DECOMP_NOINLINE u32* BitmapImage_Copy_140748910(const void* self, u32* result)
{
    *result = Field<u32>(self, 0x24);
    return result;
}

// @decomp va=0x140749390 symbol=CCenterStringLabel_Set_140749390 status=cleaned name=CCenterStringLabel::vfunc_286 subsys=client_entities
extern "C" DECOMP_NOINLINE void CCenterStringLabel_Set_140749390(void* self)
{
    Field<u32>(self, 0x320) = 0;
}

// @decomp va=0x14074e6a0 symbol=CMessageCharsPanel_Check_14074e6a0 status=cleaned name=CMessageCharsPanel::vfunc_241 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CMessageCharsPanel_Check_14074e6a0(const void* self)
{
    return Field<u64>(self, 0xc280) != 0;
}

// @decomp va=0x1407690f0 symbol=CViewRender_Set_1407690f0 status=cleaned name=CViewRender::vfunc_22 subsys=client_entities
extern "C" DECOMP_NOINLINE void CViewRender_Set_1407690f0(void* self)
{
    Field<u32>(self, 0x1a9300) = 0xffffffff;
}

// @decomp va=0x140782240 symbol=CVScriptGameSystem_Set_140782240 status=cleaned name=CVScriptGameSystem::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void CVScriptGameSystem_Set_140782240(void* self)
{
    Field<u8>(self, 0x18) = 1;
}

// @decomp va=0x140853db0 symbol=Client_Check_140853db0 status=cleaned name=Client_Check_140853db0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_140853db0(const void* self)
{
    return Field<u32>(self, 0xa0c) == 2;
}

// @decomp va=0x14085faf0 symbol=Client_ReadBits_14085faf0 status=cleaned name=Client_ReadBits_14085faf0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 Client_ReadBits_14085faf0(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x396) & 1);
}

// @decomp va=0x140867c50 symbol=Client_Read_140867c50 status=cleaned name=Client_Read subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_Read_140867c50(const void* self)
{
    return Field<s8>(self, 0x171c);
}

// @decomp va=0x140869390 symbol=Client_Increment_140869390 status=cleaned name=Client_Increment_140869390 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Increment_140869390(void* self)
{
    ++Field<u32>(self, 0x1be4);
}

// @decomp va=0x14086bfa0 symbol=Client_Check_14086bfa0 status=cleaned name=Client_Check_14086bfa0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_14086bfa0(const void* self)
{
    return Field<u32>(self, 0x262c) == 2;
}

// @decomp va=0x14086bfb0 symbol=Client_Check_14086bfb0 status=cleaned name=Client_Check_14086bfb0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_14086bfb0(const void* self)
{
    return Field<u32>(self, 0x262c) == 0;
}

// @decomp va=0x14086e7a0 symbol=Client_HasFlags_14086e7a0 status=cleaned name=Client_HasFlags_14086e7a0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_HasFlags_14086e7a0(const void* self, u32 mask)
{
    return (Field<u32>(self, 0x25e4) & mask) != 0;
}

// @decomp va=0x14086e7b0 symbol=Client_HasFlags_14086e7b0 status=cleaned name=Client_HasFlags_14086e7b0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_HasFlags_14086e7b0(const void* self, u32 mask)
{
    return (Field<u32>(self, 0x25dc) & mask) != 0;
}

// @decomp va=0x14086e7c0 symbol=Client_HasFlags_14086e7c0 status=cleaned name=Client_HasFlags_14086e7c0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_HasFlags_14086e7c0(const void* self, u32 mask)
{
    return (Field<u32>(self, 0x25e0) & mask) != 0;
}

// @decomp va=0x140870ff0 symbol=Client_Check_140870ff0 status=cleaned name=Client_Check_140870ff0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_140870ff0(const void* self)
{
    return Field<u32>(self, 0x4098) != 0;
}

// @decomp va=0x140871000 symbol=Client_Check_140871000 status=cleaned name=Client_Check_140871000 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_140871000(const void* self)
{
    return Field<u32>(self, 0x4098) == 2;
}

// @decomp va=0x14087aa60 symbol=Client_HasFlags_14087aa60 status=cleaned name=Client_HasFlags_14087aa60 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_HasFlags_14087aa60(const void* self, u32 mask)
{
    return (Field<u32>(self, 0xccc) & mask) != 0;
}

// @decomp va=0x140883ca0 symbol=C_PropSurvivalList_Set_140883ca0 status=cleaned name=C_PropSurvivalList::LevelShutdownPostEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PropSurvivalList_Set_140883ca0(void* self)
{
    Field<u32>(self, 0x30) = 0;
}

// @decomp va=0x140886ab0 symbol=Client_At_140886ab0 status=cleaned name=Client_At subsys=client_entities
extern "C" DECOMP_NOINLINE u8 Client_At_140886ab0(const void* self, int index)
{
    return reinterpret_cast<const u8*>(static_cast<const byte*>(self) + 0xc40)[index];
}

// @decomp va=0x140886ac0 symbol=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_At_140886ac0 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_234 subsys=client_entities
extern "C" DECOMP_NOINLINE u16 C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_At_140886ac0(const void* self, int index)
{
    return reinterpret_cast<const u16*>(static_cast<const byte*>(self) + 0xc50)[index];
}

// @decomp va=0x140886ad0 symbol=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_At_140886ad0 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_235 subsys=client_entities
extern "C" DECOMP_NOINLINE u32 C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_At_140886ad0(const void* self, int index)
{
    return reinterpret_cast<const u32*>(static_cast<const byte*>(self) + 0xc90)[index];
}

// @decomp va=0x140886af0 symbol=C_ScriptNetDataGlobal_At_140886af0 status=cleaned name=C_ScriptNetDataGlobal::vfunc_237 subsys=client_entities
extern "C" DECOMP_NOINLINE u32* C_ScriptNetDataGlobal_At_140886af0(const void* self, u32* result, int index)
{
    *result = reinterpret_cast<const u32*>(static_cast<const byte*>(self) + 0xd10)[index];
    return result;
}

// @decomp va=0x1408870f0 symbol=C_ScriptNetData_SNDC_PLAYER_GLOBAL_At_1408870f0 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_234 subsys=client_entities
extern "C" DECOMP_NOINLINE u16 C_ScriptNetData_SNDC_PLAYER_GLOBAL_At_1408870f0(const void* self, int index)
{
    return reinterpret_cast<const u16*>(static_cast<const byte*>(self) + 0xc48)[index];
}

// @decomp va=0x140887100 symbol=C_ScriptNetData_SNDC_PLAYER_GLOBAL_At_140887100 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_235 subsys=client_entities
extern "C" DECOMP_NOINLINE u32 C_ScriptNetData_SNDC_PLAYER_GLOBAL_At_140887100(const void* self, int index)
{
    return reinterpret_cast<const u32*>(static_cast<const byte*>(self) + 0xc88)[index];
}

// @decomp va=0x140887120 symbol=C_ScriptNetData_SNDC_PLAYER_GLOBAL_At_140887120 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_237 subsys=client_entities
extern "C" DECOMP_NOINLINE u32* C_ScriptNetData_SNDC_PLAYER_GLOBAL_At_140887120(const void* self, u32* result, int index)
{
    *result = reinterpret_cast<const u32*>(static_cast<const byte*>(self) + 0xcd8)[index];
    return result;
}

// @decomp va=0x140887780 symbol=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_At_140887780 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_237 subsys=client_entities
extern "C" DECOMP_NOINLINE u32* C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_At_140887780(const void* self, u32* result, int index)
{
    *result = reinterpret_cast<const u32*>(static_cast<const byte*>(self) + 0xcd0)[index];
    return result;
}

// @decomp va=0x140887d90 symbol=C_ScriptNetData_SNDC_TITAN_SOUL_At_140887d90 status=cleaned name=C_ScriptNetData_SNDC_TITAN_SOUL::vfunc_235 subsys=client_entities
extern "C" DECOMP_NOINLINE u32 C_ScriptNetData_SNDC_TITAN_SOUL_At_140887d90(const void* self, int index)
{
    return reinterpret_cast<const u32*>(static_cast<const byte*>(self) + 0xc68)[index];
}

// @decomp va=0x140887db0 symbol=C_ScriptNetData_SNDC_TITAN_SOUL_At_140887db0 status=cleaned name=C_ScriptNetData_SNDC_TITAN_SOUL::vfunc_237 subsys=client_entities
extern "C" DECOMP_NOINLINE u32* C_ScriptNetData_SNDC_TITAN_SOUL_At_140887db0(const void* self, u32* result, int index)
{
    *result = reinterpret_cast<const u32*>(static_cast<const byte*>(self) + 0xc90)[index];
    return result;
}

// @decomp va=0x140888410 symbol=C_ScriptNetData_SNDC_DEATH_BOX_At_140888410 status=cleaned name=C_ScriptNetData_SNDC_DEATH_BOX::vfunc_234 subsys=client_entities
extern "C" DECOMP_NOINLINE u16 C_ScriptNetData_SNDC_DEATH_BOX_At_140888410(const void* self, int index)
{
    return reinterpret_cast<const u16*>(static_cast<const byte*>(self) + 0xc42)[index];
}

// @decomp va=0x140888420 symbol=C_ScriptNetData_SNDC_DEATH_BOX_At_140888420 status=cleaned name=C_ScriptNetData_SNDC_DEATH_BOX::vfunc_235 subsys=client_entities
extern "C" DECOMP_NOINLINE u32 C_ScriptNetData_SNDC_DEATH_BOX_At_140888420(const void* self, int index)
{
    return reinterpret_cast<const u32*>(static_cast<const byte*>(self) + 0xc64)[index];
}

// @decomp va=0x140888440 symbol=C_ScriptNetData_SNDC_DEATH_BOX_At_140888440 status=cleaned name=C_ScriptNetData_SNDC_DEATH_BOX::vfunc_237 subsys=client_entities
extern "C" DECOMP_NOINLINE u32* C_ScriptNetData_SNDC_DEATH_BOX_At_140888440(const void* self, u32* result, int index)
{
    *result = reinterpret_cast<const u32*>(static_cast<const byte*>(self) + 0xc6c)[index];
    return result;
}

// @decomp va=0x1408909b0 symbol=Client_Check_1408909b0 status=cleaned name=Client_Check_1408909b0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_1408909b0(const void* self)
{
    return Field<u32>(self, 0x1444) == 4;
}

// @decomp va=0x1408b0c40 symbol=Client_Set_1408b0c40 status=cleaned name=Client_Set_1408b0c40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Set_1408b0c40(void* self)
{
    Field<u8>(self, 0x1320) = 0;
}

// @decomp va=0x1408e4280 symbol=Client_Set_1408e4280 status=cleaned name=Client_Set_1408e4280 subsys=client_entities
extern "C" DECOMP_NOINLINE u32* Client_Set_1408e4280(u32* self, u32 value)
{
    *self = value;
    return self;
}

// @decomp va=0x1408e42a0 symbol=Client_Set_1408e42a0 status=cleaned name=Client_Set_1408e42a0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Client_Set_1408e42a0(u8* self, u8 value)
{
    *self = value;
    return self;
}

// @decomp va=0x1408e42b0 symbol=Client_Set_1408e42b0 status=cleaned name=Client_Set_1408e42b0 subsys=client_entities
extern "C" DECOMP_NOINLINE u64* Client_Set_1408e42b0(u64* self, u64 value)
{
    *self = value;
    return self;
}

// @decomp va=0x140924f20 symbol=CGameUI_Set_140924f20 status=cleaned name=CGameUI::SetProgressOnStart subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_Set_140924f20(void* self)
{
    Field<u8>(self, 0x10) |= 0x10;
}

// @decomp va=0x140925960 symbol=vgui_ReadBits_140925960 status=cleaned name=vgui::URLButton::vfunc_289 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 vgui_ReadBits_140925960(const void* self)
{
    return static_cast<u8>((Field<u8>(self, 0x31e) >> 4) & 1);
}

// @decomp va=0x1409259e0 symbol=vgui_ReadBits_1409259e0 status=cleaned name=vgui::URLButton::vfunc_282 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 vgui_ReadBits_1409259e0(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x31e) & 1);
}

// @decomp va=0x140925a40 symbol=vgui_ReadBits_140925a40 status=cleaned name=vgui::URLButton::vfunc_283 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 vgui_ReadBits_140925a40(const void* self)
{
    return static_cast<u8>((Field<u8>(self, 0x31e) >> 1) & 1);
}

// @decomp va=0x140925b60 symbol=vgui_Copy_140925b60 status=cleaned name=vgui::URLButton::vfunc_296 subsys=client_entities
extern "C" DECOMP_NOINLINE u32* vgui_Copy_140925b60(const void* self, u32* result)
{
    *result = Field<u32>(self, 0x334);
    return result;
}

// @decomp va=0x140925b70 symbol=vgui_Copy_140925b70 status=cleaned name=vgui::URLButton::vfunc_297 subsys=client_entities
extern "C" DECOMP_NOINLINE u32* vgui_Copy_140925b70(const void* self, u32* result)
{
    *result = Field<u32>(self, 0x338);
    return result;
}

// @decomp va=0x140926cf0 symbol=Client_Check_140926cf0 status=cleaned name=Client_Check_140926cf0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Check_140926cf0(const void* self)
{
    return Field<u32>(self, 0x494) == 3;
}

// @decomp va=0x1409308c0 symbol=GridButtonListPanel_Set_1409308c0 status=cleaned name=GridButtonListPanel::vfunc_115 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButtonListPanel_Set_1409308c0(void* self, bool enabled)
{
    if (!enabled)
        Field<u32>(self, 0x334) = 0;
}
