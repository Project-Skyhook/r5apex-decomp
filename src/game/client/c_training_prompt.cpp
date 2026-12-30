// CHLClient::vfunc_117 checks whether survival training HUD prompt is active.
#include "tier0/platform.h"
#include <cstring>

namespace TrainingPrompt
{
struct CEntInfo
{
    void* m_pEntity;     // +0x00
    s32 m_nSerialNumber; // +0x08
    u8 m_pad0C[0x14];
};

struct C_Player
{
    u8 m_pad00[0x730];
    u8 m_bFlag730; // +0x730
};

struct KeyValues
{
    u8 m_pad00[0x03];
    u8 m_nSymbolLow;   // +0x03
    u8 m_pad04[0x26];
    u16 m_nSymbolHigh; // +0x2A
};

struct IKeyValuesSystemVtbl
{
    u8 m_pad00[0x20];
    const char* (*GetStringForSymbol)(void* self, s32 symbol);
};

struct IKeyValuesSystem
{
    IKeyValuesSystemVtbl* vtbl;
};

struct CHandle
{
    u16 m_Index;
    u16 m_Serial;
};

extern "C" CHandle g_LocalPlayerHandle_14172E9CC;
extern "C" CEntInfo g_EntInfo_141F33F58[];
extern "C" KeyValues* g_pModeKV_16705B9F0;
extern "C" IKeyValuesSystem g_KeyValuesSystem_141F105C0;
extern "C" char g_EmptyString_141324120;
extern "C" u8 g_bTrainingPrompt_14D413E14;

extern "C" bool Player_CheckState_140867F10(C_Player* player);
extern "C" s32 Player_GetFlag_14066D190(C_Player* player);
extern "C" s32 Client_GetModeCount_1405C22A0();
extern "C" s32 strcmp_1411C3A50(const char* a, const char* b);

static DECOMP_FORCEINLINE C_Player* ResolveLocalPlayer()
{
    u32 handle;
    std::memcpy(&handle, &g_LocalPlayerHandle_14172E9CC, sizeof(handle));
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    CEntInfo* info = &g_EntInfo_141F33F58[g_LocalPlayerHandle_14172E9CC.m_Index];
    if (info->m_nSerialNumber != static_cast<volatile CHandle&>(g_LocalPlayerHandle_14172E9CC).m_Serial)
        return nullptr;
    return reinterpret_cast<C_Player*>(info->m_pEntity);
}

static DECOMP_FORCEINLINE const char* GetKVName(KeyValues* kv)
{
    if (!kv)
        return &g_EmptyString_141324120;
    s32 sym = (static_cast<s32>(kv->m_nSymbolHigh) << 8) | kv->m_nSymbolLow;
    return g_KeyValuesSystem_141F105C0.vtbl->GetStringForSymbol(&g_KeyValuesSystem_141F105C0, sym);
}
} // namespace TrainingPrompt

using namespace TrainingPrompt;

// @decomp va=0x1405c2370 symbol=CHLClient_Vfunc117_1405C2370 status=cleaned name=CHLClient::vfunc_117 subsys=client_entities
// @decomp-ltcg
extern "C" DECOMP_NOINLINE bool CHLClient_Vfunc117_1405C2370()
{
    C_Player* player = ResolveLocalPlayer();
    if (!player)
        return false;
    if (Player_CheckState_140867F10(player))
        return false;
    if (player->m_bFlag730)
        return false;
    if (Player_GetFlag_14066D190(player) != 0)
        return false;
    if (Client_GetModeCount_1405C22A0() <= 1)
        return false;

    const char* name = GetKVName(g_pModeKV_16705B9F0);
    if (strcmp_1411C3A50(name, "survival_training") == 0)
        return false;

    return g_bTrainingPrompt_14D413E14 != 0;
}
