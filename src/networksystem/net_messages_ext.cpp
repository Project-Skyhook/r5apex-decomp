#include <intrin.h>
#include "tier0/platform.h"
#include <cstdarg>
#include <cstring>

// ============================================================================
// Network Messages (CLC_*, SVC_*, NET_*), Dispatch & Session Helpers (network)
// ============================================================================

struct bf_write_raw { uint8 m_pad00[0x14]; bool m_bOverflow; };
struct bf_read_raw { uint8 m_pad00[0x08]; bool m_bOverflow; };

class INetMessageBase
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0;
    virtual const char* GetName() const = 0; // +0x48
};

class INetMessageHandlerRaw
{
public:
    virtual bool v0(void* msg) = 0;
    virtual bool v1(void* msg) = 0;  // +0x08
    virtual bool v2(void* msg) = 0;  // +0x10
    virtual bool v3(void* msg) = 0;  // +0x18
    virtual bool v4(void* msg) = 0;  // +0x20
    virtual bool v5(void* msg) = 0;  // +0x28
    virtual bool v6(void* msg) = 0;  // +0x30
    virtual bool v7(void* msg) = 0;  // +0x38
    virtual bool v8(void* msg) = 0;  // +0x40
    virtual bool v9(void* msg) = 0;  // +0x48
    virtual bool v10(void* msg) = 0; // +0x50
    virtual bool v11(void* msg) = 0; // +0x58
    virtual bool v12(void* msg) = 0; // +0x60
    virtual bool v13(void* msg) = 0; // +0x68
    virtual bool v14(void* msg) = 0; // +0x70
};

struct NetMsgProcessRaw { void* vtable; uint8 m_pad08[0x10]; INetMessageHandlerRaw* m_pHandler; };
class CLC_ClientSayTextRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; char m_szText[0x100]; uint8 m_bTeamOnly; };
class SVC_SetPauseRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; bool m_bPaused; };
class CLC_FileCRCCheckRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; char m_szPath[0x104]; char m_szFile[0x104]; };
class SVC_SendTableRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; bool m_bNeedsDecoder; uint8 m_pad21[3]; int32 m_nLength; };
class CLC_ClientInfoRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; int32 m_nSendTableCRC; int32 m_nServerCount; int32 m_nField28; int32 m_nField2C; char m_szName[0x40]; };

struct MatchSearchItem { bool m_bActive; uint8 m_pad01[3]; int32 m_nType; uint8 m_pad08[0x40]; char m_szLastMod[0x40]; bool m_bHasHeader; uint8 m_pad89[0x1F]; int32 m_nHandle; };
struct EbisuStateBlock { bool m_bInitialized; uint8 m_pad01[0x2C17]; };
static_assert(sizeof(EbisuStateBlock) == 0x2C18, "EbisuStateBlock");

extern "C" char g_sayTextBuf[0x120];
extern "C" char g_netMsgTextBuf[0x1000];
extern "C" EbisuStateBlock g_EbisuState;
extern "C" int32 Q_snprintf(char* dst, size_t maxLen, const char* fmt, ...);
extern "C" int32 V_vsnprintf(char* dst, size_t maxLen, const char* fmt, va_list ap);
extern "C" void bf_write_WriteSBitLong(bf_write_raw* buf, int32 val, int32 numBits);
extern "C" bool bf_write_WriteString(bf_write_raw* buf, const char* str);
extern "C" uint64 OriginGetDefaultUser();
extern "C" void OriginAcceptInviteSync(uint64 user, uint64 inviteId, int32 timeoutMs);
extern "C" void Matchmaking_AbortSearchHandle(int32 handle);
extern "C" void Matchmaking_SetStatusText(const char* text);
extern "C" void V_strncpy_s(char* dst, size_t maxLen, const char* src);
extern "C" void Ebisu_AbortPendingSearches();
extern "C" EbisuStateBlock* Ebisu_ConstructState(EbisuStateBlock* dst);
extern "C" void Ebisu_DestructState(EbisuStateBlock* dst);
extern "C" void EbisuSDK_Tier0_Init();
extern "C" void EbisuSDK_ShutdownInternal();

class SVC_ServerInfoRaw : public INetMessageBase { public: uint8 m_pad08[0x24]; int32 m_nGameType; uint8 m_pad30[8]; int32 m_nMaxClients; uint8 m_pad3C[0x0C]; const char* m_pszGame; const char* m_pszMap; };
class SVC_SnapshotRaw : public INetMessageBase { public: uint8 m_pad08[0x1C]; int32 m_nRawTick; int32 m_nDeltaTick; uint8 m_pad2C[4]; int32 m_nMaxEnts; int32 m_nChangedEnts; uint8 m_pad38[0x1C]; int32 m_nBits; uint8 m_pad58[8]; int32 m_nFromRawTick; };
class SVC_CreateStringTableRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; const char* m_pszTable; uint8 m_pad28[4]; int32 m_nEntries; uint8 m_pad30[4]; int32 m_nUserDataSize; int32 m_nUserDataBits; uint8 m_pad3C[4]; int32 m_nBits; };
class SVC_ClassInfoRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; bool m_bCreateOnClient; uint8 m_pad21[0x27]; int32 m_nNumClasses; };
class CLC_MoveRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; int32 m_nBackup; int32 m_nNew; int32 m_nBits; };
class SVC_UpdateStringTableRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; int32 m_nTable; int32 m_nChanged; int32 m_nBits; };
class CLC_PINTelemetryRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; int32 m_nNumKV; uint8 m_pad24[0x54]; int32 m_nBits; };
class SVC_VoiceDataRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; int32 m_nClient; int32 m_nBits; };
class SVC_TempEntitiesRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; int32 m_nCount; int32 m_nBits; };
class SVC_DatatableChecksumRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; uint64 m_nCRC; char m_szTable[0x200]; };
class NET_SignonStateRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; int32 m_nState; int32 m_nCount; };
class SVC_PrintRaw : public INetMessageBase { public: uint8 m_pad08[0x20]; const char* m_pszText; };
class NET_StringCmdRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; const char* m_pszCmd; };
class SVC_SetTeamRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; uint64 m_nTeam; };
class CLC_LoadingProgressRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; int32 m_nProgress; };
class CLC_AntiCheatRaw : public INetMessageBase { public: uint8 m_pad08[0x20]; int32 m_nLength; };
class CLC_ClientTickRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; int32 m_nTick; };
class SVC_ServerTickRaw : public INetMessageBase { public: uint8 m_pad08[0x18]; int32 m_nTick; };

// @decomp va=0x1403580e0 symbol=CLC_ClientSayText_ToString status=cleaned name=CLC_ClientSayText::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_ClientSayText_ToString(CLC_ClientSayTextRaw* self)
{
    Q_snprintf(g_sayTextBuf, 0x120, "%d - %s", self->m_bTeamOnly, self->m_szText);
    return g_sayTextBuf;
}

// @decomp va=0x140358ca0 symbol=SVC_SetPause_ToString status=cleaned name=SVC_SetPause::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_SetPause_ToString(SVC_SetPauseRaw* self)
{
    Q_snprintf(g_netMsgTextBuf, sizeof(g_netMsgTextBuf), "%s: %s",
        self->GetName(), self->m_bPaused ? "paused" : "unpaused");
    return g_netMsgTextBuf;
}

// @decomp va=0x1403531e0 symbol=CLC_FileCRCCheck_ToString status=cleaned name=CLC_FileCRCCheck::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_FileCRCCheck_ToString(CLC_FileCRCCheckRaw* self)
{
    Q_snprintf(g_netMsgTextBuf, sizeof(g_netMsgTextBuf), "%s: path: %s, file: %s",
        self->GetName(), self->m_szPath, self->m_szFile);
    return g_netMsgTextBuf;
}

// @decomp va=0x14035b3d0 symbol=SVC_SendTable_ToString status=cleaned name=SVC_SendTable::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_SendTable_ToString(SVC_SendTableRaw* self)
{
    Q_snprintf(g_netMsgTextBuf, sizeof(g_netMsgTextBuf), "%s: needs decoder: %s, bytes %i",
        self->GetName(), self->m_bNeedsDecoder ? "yes" : "no", (self->m_nLength + 7) >> 3);
    return g_netMsgTextBuf;
}

// @decomp va=0x140351e30 symbol=CLC_ClientInfo_WriteToBuffer status=cleaned name=CLC_ClientInfo::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_ClientInfo_WriteToBuffer(CLC_ClientInfoRaw* self, bf_write_raw* buffer)
{
    bf_write_WriteSBitLong(buffer, self->m_nField28, 32);
    bf_write_WriteSBitLong(buffer, self->m_nSendTableCRC, 32);
    bf_write_WriteSBitLong(buffer, self->m_nServerCount, 32);
    bf_write_WriteSBitLong(buffer, self->m_nField2C, 32);
    bf_write_WriteString(buffer, self->m_szName);
    return !buffer->m_bOverflow;
}

// ============================================================================
// Matched Client, SplitScreen & Network Utility Helpers
// ============================================================================

// @decomp va=0x1402f32f0 symbol=Net_FormatStringVarArgs status=cleaned name=Net_FormatStringVarArgs subsys=network
extern "C" DECOMP_NOINLINE int Net_FormatStringVarArgs(char* dst, size_t maxLen, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int res = V_vsnprintf(dst, maxLen, fmt, args);
    va_end(args);
    return res;
}

// @decomp va=0x140330c90 symbol=Origin_AcceptDefaultInvite status=cleaned name=Origin_AcceptDefaultInvite subsys=network
extern "C" DECOMP_NOINLINE void Origin_AcceptDefaultInvite()
{
    uint64 user = OriginGetDefaultUser();
    OriginAcceptInviteSync(user, 0xE8E3EA0F8EULL, 0x7530);
}

// @decomp va=0x140331970 symbol=Matchmaking_ResetSearchItem status=cleaned name=Matchmaking_ResetSearchItem subsys=network
extern "C" DECOMP_NOINLINE void Matchmaking_ResetSearchItem(MatchSearchItem* item)
{
    if (item->m_bActive)
    {
        Matchmaking_AbortSearchHandle(item->m_nHandle);
        item->m_bActive = false;
    }
    if (item->m_nType == 1)
        Matchmaking_SetStatusText("");
    V_strncpy_s(item->m_szLastMod, sizeof(item->m_szLastMod), "Thu, 01 Jan 1970 00:00:00 GMT");
    item->m_bHasHeader = false;
}

// @decomp va=0x140330230 symbol=Ebisu_ReinitState status=cleaned name=Ebisu_ReinitState subsys=network
extern "C" DECOMP_NOINLINE void Ebisu_ReinitState()
{
    if (!g_EbisuState.m_bInitialized)
        return;
    Ebisu_AbortPendingSearches();
    EbisuStateBlock tmp;
    memcpy(&g_EbisuState, Ebisu_ConstructState(&tmp), sizeof(EbisuStateBlock));
    Ebisu_DestructState(&tmp);
    EbisuSDK_Tier0_Init();
}

// @decomp va=0x140330680 symbol=Ebisu_ShutdownState status=cleaned name=Ebisu_ShutdownState subsys=network
extern "C" DECOMP_NOINLINE void Ebisu_ShutdownState()
{
    if (!g_EbisuState.m_bInitialized)
        return;
    Ebisu_AbortPendingSearches();
    EbisuSDK_ShutdownInternal();
    EbisuStateBlock tmp;
    memcpy(&g_EbisuState, Ebisu_ConstructState(&tmp), sizeof(EbisuStateBlock));
    Ebisu_DestructState(&tmp);
}

// @decomp va=0x1402bab40 symbol=CLC_AntiCheat__vfunc_9 status=cleaned name=CLC_AntiCheat::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_AntiCheat__vfunc_9() { return "clc_AntiCheat"; }
// @decomp va=0x1402babe0 symbol=CLC_AntiCheatChallenge__vfunc_9 status=cleaned name=CLC_AntiCheatChallenge::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_AntiCheatChallenge__vfunc_9() { return "clc_AntiCheatChallenge"; }
// @decomp va=0x1402baf70 symbol=CLC_ClientTick__vfunc_9 status=cleaned name=CLC_ClientTick::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_ClientTick__vfunc_9() { return "clc_ClientTick"; }
// @decomp va=0x1402bd470 symbol=CLC_Move__vfunc_9 status=cleaned name=CLC_Move::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_Move__vfunc_9() { return "clc_Move"; }
// @decomp va=0x1402bd4a0 symbol=SVC_SendTable__vfunc_9 status=cleaned name=SVC_SendTable::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_SendTable__vfunc_9() { return "svc_SendTable"; }
// @decomp va=0x1402bd4c0 symbol=SVC_ClassInfo__vfunc_9 status=cleaned name=SVC_ClassInfo::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_ClassInfo__vfunc_9() { return "svc_ClassInfo"; }
// @decomp va=0x1402c3570 symbol=sub_1402c3570 status=cleaned name=TileViewPanelEx::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* sub_1402c3570() { return "TileViewPanelEx"; }
// @decomp va=0x1402c5410 symbol=sub_1402c5410 status=cleaned name=CVmtTextEntry::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* sub_1402c5410() { return "CVmtTextEntry"; }
// @decomp va=0x1402c58b0 symbol=sub_1402c58b0 status=cleaned name=CRenderTextureEditor::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* sub_1402c58b0() { return "CRenderTextureEditor"; }
// @decomp va=0x1402c8f10 symbol=sub_1402c8f10 status=cleaned name=CRenderTexturesListViewPanel::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* sub_1402c8f10() { return "CRenderTexturesListViewPanel"; }
// @decomp va=0x1402ca500 symbol=sub_1402ca500 status=cleaned name=CTextureListPanel::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* sub_1402ca500() { return "CTextureListPanel"; }
// @decomp va=0x1402d0620 symbol=NET_StringCmd__vfunc_9 status=cleaned name=NET_StringCmd::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* NET_StringCmd__vfunc_9() { return "net_StringCmd"; }
// @decomp va=0x1402d06c0 symbol=SVC_ServerTick__vfunc_9 status=cleaned name=SVC_ServerTick::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_ServerTick__vfunc_9() { return "svc_ServerTick"; }
// @decomp va=0x1402d0760 symbol=NET_SignonState__vfunc_9 status=cleaned name=NET_SignonState::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* NET_SignonState__vfunc_9() { return "net_SignonState"; }
// @decomp va=0x1402d0800 symbol=CLC_ClientInfo__vfunc_9 status=cleaned name=CLC_ClientInfo::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_ClientInfo__vfunc_9() { return "clc_ClientInfo"; }
// @decomp va=0x1402d0830 symbol=CLC_LoadingProgress__vfunc_9 status=cleaned name=CLC_LoadingProgress::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_LoadingProgress__vfunc_9() { return "clc_LoadingProgress"; }
// @decomp va=0x1402d0860 symbol=CLC_PersistenceRequestSave__vfunc_9 status=cleaned name=CLC_PersistenceRequestSave::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_PersistenceRequestSave__vfunc_9() { return "clc_PersistenceRequestSave"; }
// @decomp va=0x1402d0890 symbol=CLC_SetPlaylistVarOverride__vfunc_9 status=cleaned name=CLC_SetPlaylistVarOverride::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_SetPlaylistVarOverride__vfunc_9() { return "clc_SetPlaylistVarOverride"; }
// @decomp va=0x1402d0930 symbol=SVC_Print__vfunc_9 status=cleaned name=SVC_Print::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_Print__vfunc_9() { return "svc_Print"; }
// @decomp va=0x1402d09c0 symbol=SVC_DatatableChecksum__vfunc_9 status=cleaned name=SVC_DatatableChecksum::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_DatatableChecksum__vfunc_9() { return "svc_DatatableChecksum"; }
// @decomp va=0x1402d0a70 symbol=SVC_AntiCheat__vfunc_9 status=cleaned name=SVC_AntiCheat::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_AntiCheat__vfunc_9() { return "svc_AntiCheat"; }
// @decomp va=0x1402d0ab0 symbol=SVC_AntiCheatChallenge__vfunc_9 status=cleaned name=SVC_AntiCheatChallenge::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_AntiCheatChallenge__vfunc_9() { return "svc_AntiCheatChallenge"; }
// @decomp va=0x1402d0af0 symbol=SVC_ServerInfo__vfunc_9 status=cleaned name=SVC_ServerInfo::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_ServerInfo__vfunc_9() { return "svc_ServerInfo"; }
// @decomp va=0x1402d0b20 symbol=SVC_PersistenceDefFile__vfunc_9 status=cleaned name=SVC_PersistenceDefFile::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_PersistenceDefFile__vfunc_9() { return "svc_PersistenceDefFile"; }
// @decomp va=0x1402d0bd0 symbol=SVC_UseCachedPersistenceDefFile__vfunc_9 status=cleaned name=SVC_UseCachedPersistenceDefFile::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_UseCachedPersistenceDefFile__vfunc_9() { return "svc_UseCachedPersistenceDefFile"; }
// @decomp va=0x1402d0c10 symbol=SVC_PersistenceBaseline__vfunc_9 status=cleaned name=SVC_PersistenceBaseline::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_PersistenceBaseline__vfunc_9() { return "svc_PersistenceBaseline"; }
// @decomp va=0x1402d0cc0 symbol=SVC_PersistenceUpdateVar__vfunc_9 status=cleaned name=SVC_PersistenceUpdateVar::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_PersistenceUpdateVar__vfunc_9() { return "svc_PersistenceUpdateVar"; }
// @decomp va=0x1402d0d70 symbol=SVC_PersistenceNotifySaved__vfunc_9 status=cleaned name=SVC_PersistenceNotifySaved::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_PersistenceNotifySaved__vfunc_9() { return "svc_PersistenceNotifySaved"; }
// @decomp va=0x1402d0db0 symbol=SVC_DLCNotifyOwnership__vfunc_9 status=cleaned name=SVC_DLCNotifyOwnership::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_DLCNotifyOwnership__vfunc_9() { return "svc_DLCNotifyOwnership"; }
// @decomp va=0x1402d0e80 symbol=SVC_MatchmakingETAs__vfunc_9 status=cleaned name=SVC_MatchmakingETAs::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_MatchmakingETAs__vfunc_9() { return "svc_MatchmakingETAs"; }
// @decomp va=0x1402d0ec0 symbol=SVC_MatchmakingStatus__vfunc_9 status=cleaned name=SVC_MatchmakingStatus::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_MatchmakingStatus__vfunc_9() { return "svc_MatchmakingStatus"; }
// @decomp va=0x1402d0f00 symbol=SVC_MTXUserInfo__vfunc_9 status=cleaned name=SVC_MTXUserInfo::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_MTXUserInfo__vfunc_9() { return "svc_MTXUserInfo"; }
// @decomp va=0x1402d0f40 symbol=SVC_SetPause__vfunc_9 status=cleaned name=SVC_SetPause::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_SetPause__vfunc_9() { return "svc_SetPause"; }
// @decomp va=0x1402d0f70 symbol=SVC_Playlists__vfunc_9 status=cleaned name=SVC_Playlists::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_Playlists__vfunc_9() { return "svc_Playlists"; }
// @decomp va=0x1402d1000 symbol=SVC_VoiceData__vfunc_9 status=cleaned name=SVC_VoiceData::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_VoiceData__vfunc_9() { return "svc_VoiceData"; }
// @decomp va=0x1402d10a0 symbol=SVC_DurangoVoiceData__vfunc_9 status=cleaned name=SVC_DurangoVoiceData::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_DurangoVoiceData__vfunc_9() { return "svc_DurangoVoiceData"; }
// @decomp va=0x1402d10c0 symbol=SVC_FixAngle__vfunc_9 status=cleaned name=SVC_FixAngle::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_FixAngle__vfunc_9() { return "svc_FixAngle"; }
// @decomp va=0x1402d1100 symbol=SVC_CrosshairAngle__vfunc_9 status=cleaned name=SVC_CrosshairAngle::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_CrosshairAngle__vfunc_9() { return "svc_CrosshairAngle"; }
// @decomp va=0x1402d1110 symbol=SVC_GrantClientSidePickup__vfunc_9 status=cleaned name=SVC_GrantClientSidePickup::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_GrantClientSidePickup__vfunc_9() { return "svc_GrantClientSidePickup"; }
// @decomp va=0x1402d1190 symbol=SVC_UserMessage__vfunc_9 status=cleaned name=SVC_UserMessage::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_UserMessage__vfunc_9() { return "svc_UserMessage"; }
// @decomp va=0x1402d12c0 symbol=SVC_Snapshot__vfunc_9 status=cleaned name=SVC_Snapshot::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_Snapshot__vfunc_9() { return "svc_Snapshot"; }
// @decomp va=0x1402d12f0 symbol=SVC_TempEntities__vfunc_9 status=cleaned name=SVC_TempEntities::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_TempEntities__vfunc_9() { return "svc_TempEntities"; }
// @decomp va=0x1402d1310 symbol=SVC_Menu__vfunc_9 status=cleaned name=SVC_Menu::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_Menu__vfunc_9() { return "svc_Menu"; }
// @decomp va=0x1403025e0 symbol=CLC_DurangoVoiceData__vfunc_9 status=cleaned name=CLC_DurangoVoiceData::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_DurangoVoiceData__vfunc_9() { return "clc_DurangoVoiceData"; }
// @decomp va=0x140302670 symbol=CLC_FileCRCCheck__vfunc_9 status=cleaned name=CLC_FileCRCCheck::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_FileCRCCheck__vfunc_9() { return "clc_FileCRCCheck"; }
// @decomp va=0x1403026a0 symbol=CLC_PersistenceClientToken__vfunc_9 status=cleaned name=CLC_PersistenceClientToken::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_PersistenceClientToken__vfunc_9() { return "clc_PersistenceClientToken"; }
// @decomp va=0x140302730 symbol=CLC_SetClientEntitlements__vfunc_9 status=cleaned name=CLC_SetClientEntitlements::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_SetClientEntitlements__vfunc_9() { return "clc_SetClientEntitlements"; }
// @decomp va=0x140302860 symbol=CLC_GamepadMsg__vfunc_9 status=cleaned name=CLC_GamepadMsg::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_GamepadMsg__vfunc_9() { return "clc_GamepadMsg"; }
// @decomp va=0x140350de0 symbol=CLC_CmdKeyValues__vfunc_9 status=cleaned name=CLC_CmdKeyValues::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_CmdKeyValues__vfunc_9() { return "clc_CmdKeyValues"; }
// @decomp va=0x140350e20 symbol=SVC_CmdKeyValues__vfunc_9 status=cleaned name=SVC_CmdKeyValues::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_CmdKeyValues__vfunc_9() { return "svc_CmdKeyValues"; }
// @decomp va=0x140350e50 symbol=SVC_PlaylistChange__vfunc_9 status=cleaned name=SVC_PlaylistChange::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_PlaylistChange__vfunc_9() { return "svc_PlaylistChange"; }
// @decomp va=0x140350ea0 symbol=SVC_SetTeam__vfunc_9 status=cleaned name=SVC_SetTeam::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_SetTeam__vfunc_9() { return "svc_SetTeam"; }
// @decomp va=0x140350ee0 symbol=SVC_CreateStringTable__vfunc_9 status=cleaned name=SVC_CreateStringTable::GetName subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_CreateStringTable__vfunc_9() { return "svc_CreateStringTable"; }

// @decomp va=0x1402bd480 symbol=CLC_Move__vfunc_3 status=cleaned name=CLC_Move::Process subsys=network
extern "C" DECOMP_NOINLINE bool CLC_Move__vfunc_3(NetMsgProcessRaw* self) { return self->m_pHandler->v6(self); }
// @decomp va=0x1402bd4d0 symbol=SVC_ClassInfo__vfunc_3 status=cleaned name=SVC_ClassInfo::Process subsys=network
extern "C" DECOMP_NOINLINE bool SVC_ClassInfo__vfunc_3(NetMsgProcessRaw* self) { return self->m_pHandler->v8(self); }
// @decomp va=0x1402d0630 symbol=NET_StringCmd__vfunc_3 status=cleaned name=NET_StringCmd::Process subsys=network
extern "C" DECOMP_NOINLINE bool NET_StringCmd__vfunc_3(NetMsgProcessRaw* self) { return self->m_pHandler->v1(self); }
// @decomp va=0x1402d0770 symbol=NET_SignonState__vfunc_3 status=cleaned name=NET_SignonState::Process subsys=network
extern "C" DECOMP_NOINLINE bool NET_SignonState__vfunc_3(NetMsgProcessRaw* self) { return self->m_pHandler->v3(self); }
// @decomp va=0x1402d0810 symbol=CLC_ClientInfo__vfunc_3 status=cleaned name=CLC_ClientInfo::Process subsys=network
extern "C" DECOMP_NOINLINE bool CLC_ClientInfo__vfunc_3(NetMsgProcessRaw* self) { return self->m_pHandler->v5(self); }
// @decomp va=0x1402d0840 symbol=CLC_LoadingProgress__vfunc_3 status=cleaned name=CLC_LoadingProgress::Process subsys=network
extern "C" DECOMP_NOINLINE bool CLC_LoadingProgress__vfunc_3(NetMsgProcessRaw* self) { return self->m_pHandler->v10(self); }
// @decomp va=0x1402d0870 symbol=CLC_PersistenceRequestSave__vfunc_3 status=cleaned name=CLC_PersistenceRequestSave::Process subsys=network
extern "C" DECOMP_NOINLINE bool CLC_PersistenceRequestSave__vfunc_3(NetMsgProcessRaw* self) { return self->m_pHandler->v11(self); }
// @decomp va=0x1402d08a0 symbol=SVC_DurangoVoiceData__vfunc_3 status=cleaned name=SVC_DurangoVoiceData::Process subsys=network
extern "C" DECOMP_NOINLINE bool SVC_DurangoVoiceData__vfunc_3(NetMsgProcessRaw* self) { return self->m_pHandler->v14(self); }
// @decomp va=0x1402d0f50 symbol=SVC_SetPause__vfunc_3 status=cleaned name=SVC_SetPause::Process subsys=network
extern "C" DECOMP_NOINLINE bool SVC_SetPause__vfunc_3(NetMsgProcessRaw* self) { return self->m_pHandler->v9(self); }
// @decomp va=0x1402d1010 symbol=SVC_VoiceData__vfunc_3 status=cleaned name=SVC_VoiceData::Process subsys=network
extern "C" DECOMP_NOINLINE bool SVC_VoiceData__vfunc_3(NetMsgProcessRaw* self) { return self->m_pHandler->v13(self); }

// @decomp va=0x140356760 symbol=NET_MTXUserMsg_GetSize status=cleaned name=NET_MTXUserMsg::GetSize subsys=network
extern "C" DECOMP_NOINLINE int64 NET_MTXUserMsg_GetSize(uint8* self)
{
    return (int64)(*reinterpret_cast<int32*>(self + 0x78)) + 0x88;
}

// @decomp va=0x1403524c0 symbol=SVC_Snapshot_WriteEmpty status=cleaned name=SVC_Snapshot::WriteEmpty subsys=network
extern "C" DECOMP_NOINLINE bool SVC_Snapshot_WriteEmpty(void* self, bf_write_raw* buf)
{
    return !buf->m_bOverflow;
}

// @decomp va=0x1403524d0 symbol=CLC_PersistenceRequestSave_ReadEmpty status=cleaned name=CLC_PersistenceRequestSave::ReadEmpty subsys=network
extern "C" DECOMP_NOINLINE bool CLC_PersistenceRequestSave_ReadEmpty(void* self, bf_read_raw* buf)
{
    return !buf->m_bOverflow;
}

// ============================================================================
// Additional Verified Helpers
// ============================================================================

extern "C" uint32 g_set_16073AFB0;
extern "C" uint32 g_val_16073B1B8;
extern "C" uint32 g_val_1634423C0;
extern "C" uint32 g_val_16073B1BC;
extern "C" uint32 g_val_14173638C;
extern "C" uint32 g_val_1634DE458;
extern "C" uint64 g_val_14B37CA68;
extern "C" uint64 g_val_16073B1C8;
extern "C" uint8 g_ptr_1634423B0[16];
extern "C" uint8 g_ptr_16073AF30[16];
extern "C" uint8 g_ptr_141874C40[16];
extern "C" uint8 g_ptr_1417332A8[16];
extern "C" uint8 g_val_162C61208;
extern "C" uint8 g_val_16073AEEB;
extern "C" uint8 g_val_14B37C844;
extern "C" void fn_tgt_1404A4F10();
extern "C" void fn_tgt_1402C91B0();
extern "C" void fn_tgt_1402C39B0();
extern "C" void fn_tgt_1402da09c(uint8*);
extern "C" void fn_tgt_1402da0a8(uint8*);
extern "C" void fn_tgt_1402da0b4(uint8*);
extern "C" void fn_tgt_1402FDA10();
extern "C" void fn_tgt_140312A90();
extern "C" void fn_tgt_14020D5C0();
extern "C" void fn_tgt_14025E1E0();
extern "C" void fn_tgt_140466C70();
extern "C" void fn_tgt_140316a98(uint8*);
extern "C" void fn_tgt_14031D8E0();
extern "C" void fn_tgt_140326300();
extern "C" void fn_tgt_1403311E0();
extern "C" void fn_tgt_140353320();
extern "C" void fn_tgt_140353430();
extern "C" void fn_tgt_140353700();

// @decomp va=0x1402bab30 symbol=CLC_AntiCheat__vfunc_8_1402bab30 status=cleaned name=CLC_AntiCheat::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_AntiCheat__vfunc_8_1402bab30() { return 0x3Fu; }
// @decomp va=0x1402bab70 symbol=shared_vfunc_2bab70_1402bab70 status=cleaned name=shared_vfunc_2bab70 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2bab70_1402bab70() { return 0x130u; }
// @decomp va=0x1402bac10 symbol=CLC_AntiCheatChallenge__vfunc_12_1402bac10 status=cleaned name=CLC_AntiCheatChallenge::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_AntiCheatChallenge__vfunc_12_1402bac10() { return 0xA0u; }
// @decomp va=0x1402baf60 symbol=CLC_ClientTick__vfunc_8_1402baf60 status=cleaned name=CLC_ClientTick::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_ClientTick__vfunc_8_1402baf60() { return 0x3Cu; }
// @decomp va=0x1402bafa0 symbol=shared_vfunc_2bafa0_1402bafa0 status=cleaned name=shared_vfunc_2bafa0 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2bafa0_1402bafa0() { return 0x28u; }
// @decomp va=0x1402bd460 symbol=CLC_Move__vfunc_8_1402bd460 status=cleaned name=CLC_Move::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_Move__vfunc_8_1402bd460() { return 0x2Eu; }
// @decomp va=0x1402bd490 symbol=shared_vfunc_2bd490_1402bd490 status=cleaned name=shared_vfunc_2bd490 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2bd490_1402bd490() { return 0x8u; }
// @decomp va=0x1402bd4b0 symbol=shared_vfunc_2bd4b0_1402bd4b0 status=cleaned name=shared_vfunc_2bd4b0 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2bd4b0_1402bd4b0() { return 0x9u; }
// @decomp va=0x1402bd4e0 symbol=shared_vfunc_2bd4e0_1402bd4e0 status=cleaned name=shared_vfunc_2bd4e0 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2bd4e0_1402bd4e0() { return 0x50u; }
// @decomp va=0x1402c3450 symbol=shared_vfunc_2c3450_1402c3450 status=cleaned name=shared_vfunc_2c3450 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2c3450_1402c3450(const uint8* self) { return *reinterpret_cast<const uint32*>(self + 0x488); }
// @decomp va=0x1402c3460 symbol=shared_vfunc_2c3460_1402c3460 status=cleaned name=shared_vfunc_2c3460 subsys=network
extern "C" DECOMP_NOINLINE void shared_vfunc_2c3460_1402c3460(uint8* self, uint8 v) { *reinterpret_cast<uint8*>(self + 0x764) = v; }
// @decomp va=0x1402c3810 symbol=vgui__TileViewPanelEx__vfunc_240_1402c3810 status=cleaned name=vgui::TileViewPanelEx::vfunc_240 subsys=network
extern "C" DECOMP_NOINLINE uint32 vgui__TileViewPanelEx__vfunc_240_1402c3810(const uint8* self) { return *reinterpret_cast<const uint32*>(self + 0x2B0); }
// @decomp va=0x1402c58d0 symbol=CRenderTextureEditor__vfunc_308_1402c58d0 status=cleaned name=CRenderTextureEditor::vfunc_308 subsys=network
extern "C" DECOMP_NOINLINE uint32 CRenderTextureEditor__vfunc_308_1402c58d0(const uint8* self) { return *reinterpret_cast<const uint32*>(self + 0x3B4); }
// @decomp va=0x1402c6cf0 symbol=CRenderTextureEditor__vfunc_266_1402c6cf0 status=cleaned name=CRenderTextureEditor::vfunc_266 subsys=network
extern "C" DECOMP_NOINLINE void CRenderTextureEditor__vfunc_266_1402c6cf0() { fn_tgt_1404A4F10(); }
// @decomp va=0x1402c8f20 symbol=CRenderTexturesListViewPanel__vfunc_111_1402c8f20 status=cleaned name=CRenderTexturesListViewPanel::vfunc_111 subsys=network
extern "C" DECOMP_NOINLINE void CRenderTexturesListViewPanel__vfunc_111_1402c8f20() { fn_tgt_1402C91B0(); }
// @decomp va=0x1402c91a0 symbol=CRenderTexturesListViewPanel__vfunc_139_1402c91a0 status=cleaned name=CRenderTexturesListViewPanel::vfunc_139 subsys=network
extern "C" DECOMP_NOINLINE void CRenderTexturesListViewPanel__vfunc_139_1402c91a0() { fn_tgt_1402C39B0(); }
// @decomp va=0x1402d0610 symbol=shared_vfunc_2d0610_1402d0610 status=cleaned name=shared_vfunc_2d0610 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2d0610_1402d0610() { return 0x3u; }
// @decomp va=0x1402d0640 symbol=NET_StringCmd__vfunc_12_1402d0640 status=cleaned name=NET_StringCmd::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 NET_StringCmd__vfunc_12_1402d0640() { return 0x428u; }
// @decomp va=0x1402d06b0 symbol=SVC_ServerTick__vfunc_8_1402d06b0 status=cleaned name=SVC_ServerTick::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_ServerTick__vfunc_8_1402d06b0() { return 0x16u; }
// @decomp va=0x1402d06f0 symbol=shared_vfunc_2d06f0_1402d06f0 status=cleaned name=shared_vfunc_2d06f0 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2d06f0_1402d06f0() { return 0x38u; }
// @decomp va=0x1402d0780 symbol=NET_SignonState__vfunc_12_1402d0780 status=cleaned name=NET_SignonState::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 NET_SignonState__vfunc_12_1402d0780() { return 0xB0u; }
// @decomp va=0x1402d07f0 symbol=CLC_ClientInfo__vfunc_8_1402d07f0 status=cleaned name=CLC_ClientInfo::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_ClientInfo__vfunc_8_1402d07f0() { return 0x2Du; }
// @decomp va=0x1402d0820 symbol=CLC_LoadingProgress__vfunc_8_1402d0820 status=cleaned name=CLC_LoadingProgress::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_LoadingProgress__vfunc_8_1402d0820() { return 0x34u; }
// @decomp va=0x1402d0850 symbol=CLC_PersistenceRequestSave__vfunc_8_1402d0850 status=cleaned name=CLC_PersistenceRequestSave::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_PersistenceRequestSave__vfunc_8_1402d0850() { return 0x35u; }
// @decomp va=0x1402d08b0 symbol=CLC_SetPlaylistVarOverride__vfunc_12_1402d08b0 status=cleaned name=CLC_SetPlaylistVarOverride::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_SetPlaylistVarOverride__vfunc_12_1402d08b0() { return 0x120u; }
// @decomp va=0x1402d0920 symbol=shared_vfunc_2d0920_1402d0920 status=cleaned name=shared_vfunc_2d0920 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2d0920_1402d0920() { return 0x10u; }
// @decomp va=0x1402d0940 symbol=SVC_Print__vfunc_12_1402d0940 status=cleaned name=SVC_Print::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_Print__vfunc_12_1402d0940() { return 0x830u; }
// @decomp va=0x1402d09b0 symbol=SVC_DatatableChecksum__vfunc_8_1402d09b0 status=cleaned name=SVC_DatatableChecksum::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_DatatableChecksum__vfunc_8_1402d09b0() { return 0x2Cu; }
// @decomp va=0x1402d09f0 symbol=SVC_DatatableChecksum__vfunc_12_1402d09f0 status=cleaned name=SVC_DatatableChecksum::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_DatatableChecksum__vfunc_12_1402d09f0() { return 0x228u; }
// @decomp va=0x1402d0a60 symbol=SVC_AntiCheat__vfunc_8_1402d0a60 status=cleaned name=SVC_AntiCheat::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_AntiCheat__vfunc_8_1402d0a60() { return 0x23u; }
// @decomp va=0x1402d0aa0 symbol=SVC_AntiCheatChallenge__vfunc_8_1402d0aa0 status=cleaned name=SVC_AntiCheatChallenge::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_AntiCheatChallenge__vfunc_8_1402d0aa0() { return 0x24u; }
// @decomp va=0x1402d0ae0 symbol=SVC_ServerInfo__vfunc_8_1402d0ae0 status=cleaned name=SVC_ServerInfo::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_ServerInfo__vfunc_8_1402d0ae0() { return 0x7u; }
// @decomp va=0x1402d0b00 symbol=SVC_ServerInfo__vfunc_12_1402d0b00 status=cleaned name=SVC_ServerInfo::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_ServerInfo__vfunc_12_1402d0b00() { return 0x828u; }
// @decomp va=0x1402d0b10 symbol=SVC_PersistenceDefFile__vfunc_8_1402d0b10 status=cleaned name=SVC_PersistenceDefFile::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_PersistenceDefFile__vfunc_8_1402d0b10() { return 0x17u; }
// @decomp va=0x1402d0b50 symbol=SVC_PersistenceDefFile__vfunc_12_1402d0b50 status=cleaned name=SVC_PersistenceDefFile::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_PersistenceDefFile__vfunc_12_1402d0b50() { return 0x78u; }
// @decomp va=0x1402d0c00 symbol=SVC_PersistenceBaseline__vfunc_8_1402d0c00 status=cleaned name=SVC_PersistenceBaseline::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_PersistenceBaseline__vfunc_8_1402d0c00() { return 0x19u; }
// @decomp va=0x1402d0c40 symbol=SVC_PersistenceBaseline__vfunc_12_1402d0c40 status=cleaned name=SVC_PersistenceBaseline::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_PersistenceBaseline__vfunc_12_1402d0c40() { return 0x18030u; }
// @decomp va=0x1402d0cb0 symbol=SVC_PersistenceUpdateVar__vfunc_8_1402d0cb0 status=cleaned name=SVC_PersistenceUpdateVar::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_PersistenceUpdateVar__vfunc_8_1402d0cb0() { return 0x1Au; }
// @decomp va=0x1402d0cf0 symbol=SVC_PersistenceUpdateVar__vfunc_12_1402d0cf0 status=cleaned name=SVC_PersistenceUpdateVar::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_PersistenceUpdateVar__vfunc_12_1402d0cf0() { return 0x138u; }
// @decomp va=0x1402d0d60 symbol=shared_vfunc_2d0d60_1402d0d60 status=cleaned name=shared_vfunc_2d0d60 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2d0d60_1402d0d60() { return 0x1Bu; }
// @decomp va=0x1402d0da0 symbol=SVC_DLCNotifyOwnership__vfunc_8_1402d0da0 status=cleaned name=SVC_DLCNotifyOwnership::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_DLCNotifyOwnership__vfunc_8_1402d0da0() { return 0x1Cu; }
// @decomp va=0x1402d0de0 symbol=SVC_DLCNotifyOwnership__vfunc_12_1402d0de0 status=cleaned name=SVC_DLCNotifyOwnership::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_DLCNotifyOwnership__vfunc_12_1402d0de0() { return 0x48u; }
// @decomp va=0x1402d0e70 symbol=SVC_MatchmakingETAs__vfunc_8_1402d0e70 status=cleaned name=SVC_MatchmakingETAs::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_MatchmakingETAs__vfunc_8_1402d0e70() { return 0x1Du; }
// @decomp va=0x1402d0eb0 symbol=SVC_MatchmakingStatus__vfunc_8_1402d0eb0 status=cleaned name=SVC_MatchmakingStatus::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_MatchmakingStatus__vfunc_8_1402d0eb0() { return 0x1Eu; }
// @decomp va=0x1402d0ef0 symbol=SVC_MTXUserInfo__vfunc_8_1402d0ef0 status=cleaned name=SVC_MTXUserInfo::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_MTXUserInfo__vfunc_8_1402d0ef0() { return 0x1Fu; }
// @decomp va=0x1402d0f30 symbol=SVC_SetPause__vfunc_8_1402d0f30 status=cleaned name=SVC_SetPause::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_SetPause__vfunc_8_1402d0f30() { return 0xAu; }
// @decomp va=0x1402d0f60 symbol=SVC_Playlists__vfunc_8_1402d0f60 status=cleaned name=SVC_Playlists::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_Playlists__vfunc_8_1402d0f60() { return 0xBu; }
// @decomp va=0x1402d0f80 symbol=SVC_Playlists__vfunc_12_1402d0f80 status=cleaned name=SVC_Playlists::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_Playlists__vfunc_12_1402d0f80() { return 0x7D030u; }
// @decomp va=0x1402d0ff0 symbol=SVC_VoiceData__vfunc_8_1402d0ff0 status=cleaned name=SVC_VoiceData::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_VoiceData__vfunc_8_1402d0ff0() { return 0xEu; }
// @decomp va=0x1402d1020 symbol=LSXEnumeration__vfunc_13_1402d1020 status=cleaned name=LSXEnumeration::vfunc_13 subsys=network
extern "C" DECOMP_NOINLINE uint32 LSXEnumeration__vfunc_13_1402d1020() { return 0x70u; }
// @decomp va=0x1402d1090 symbol=shared_vfunc_2d1090_1402d1090 status=cleaned name=shared_vfunc_2d1090 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_2d1090_1402d1090() { return 0xFu; }
// @decomp va=0x1402d10b0 symbol=SVC_FixAngle__vfunc_8_1402d10b0 status=cleaned name=SVC_FixAngle::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_FixAngle__vfunc_8_1402d10b0() { return 0x12u; }
// @decomp va=0x1402d10f0 symbol=SVC_CrosshairAngle__vfunc_8_1402d10f0 status=cleaned name=SVC_CrosshairAngle::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_CrosshairAngle__vfunc_8_1402d10f0() { return 0x13u; }
// @decomp va=0x1402d1180 symbol=SVC_UserMessage__vfunc_8_1402d1180 status=cleaned name=SVC_UserMessage::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_UserMessage__vfunc_8_1402d1180() { return 0x25u; }
// @decomp va=0x1402d11a0 symbol=SVC_UserMessage__vfunc_12_1402d11a0 status=cleaned name=SVC_UserMessage::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_UserMessage__vfunc_12_1402d11a0() { return 0xA8u; }
// @decomp va=0x1402d12d0 symbol=SVC_Snapshot__vfunc_12_1402d12d0 status=cleaned name=SVC_Snapshot::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_Snapshot__vfunc_12_1402d12d0() { return 0xD8u; }
// @decomp va=0x1402d12e0 symbol=SVC_TempEntities__vfunc_8_1402d12e0 status=cleaned name=SVC_TempEntities::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_TempEntities__vfunc_8_1402d12e0() { return 0x29u; }
// @decomp va=0x1402d1300 symbol=SVC_Menu__vfunc_8_1402d1300 status=cleaned name=SVC_Menu::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_Menu__vfunc_8_1402d1300() { return 0x2Au; }
// @decomp va=0x1402d1520 symbol=CClientState__vfunc_11_1402d1520 status=cleaned name=CClientState::vfunc_11 subsys=network
extern "C" DECOMP_NOINLINE void CClientState__vfunc_11_1402d1520(uint8* self) { *reinterpret_cast<uint8*>(self + 0x78) = (uint8)0x1ULL; }
// @decomp va=0x1402d1530 symbol=Concurrency__details__VirtualProcessorRoot__vfunc_4_1402d1530 status=cleaned name=Concurrency::details::VirtualProcessorRoot::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE uint32 Concurrency__details__VirtualProcessorRoot__vfunc_4_1402d1530(const uint8* self) { return *reinterpret_cast<const uint32*>(self + 0x74); }
// @decomp va=0x1402d65d0 symbol=CClientState__vfunc_4_1402d65d0 status=cleaned name=CClientState::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE void CClientState__vfunc_4_1402d65d0(uint8* self, uint32 v) { *reinterpret_cast<uint32*>(self + 0xAC) = v; }
// @decomp va=0x1402fe300 symbol=sub_1402fe300_1402fe300 status=cleaned name=sub_1402fe300 subsys=network
extern "C" DECOMP_NOINLINE void sub_1402fe300_1402fe300() { fn_tgt_1402FDA10(); }
// @decomp va=0x1403025f0 symbol=CLC_DurangoVoiceData__vfunc_12_1403025f0 status=cleaned name=CLC_DurangoVoiceData::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_DurangoVoiceData__vfunc_12_1403025f0() { return 0x98u; }
// @decomp va=0x140302660 symbol=CLC_FileCRCCheck__vfunc_8_140302660 status=cleaned name=CLC_FileCRCCheck::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_FileCRCCheck__vfunc_8_140302660() { return 0x32u; }
// @decomp va=0x140302680 symbol=CLC_FileCRCCheck__vfunc_12_140302680 status=cleaned name=CLC_FileCRCCheck::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_FileCRCCheck__vfunc_12_140302680() { return 0x230u; }
// @decomp va=0x140302690 symbol=CLC_PersistenceClientToken__vfunc_8_140302690 status=cleaned name=CLC_PersistenceClientToken::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_PersistenceClientToken__vfunc_8_140302690() { return 0x36u; }
// @decomp va=0x1403026b0 symbol=CLC_PersistenceClientToken__vfunc_12_1403026b0 status=cleaned name=CLC_PersistenceClientToken::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_PersistenceClientToken__vfunc_12_1403026b0() { return 0x430u; }
// @decomp va=0x140302720 symbol=CLC_SetClientEntitlements__vfunc_8_140302720 status=cleaned name=CLC_SetClientEntitlements::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_SetClientEntitlements__vfunc_8_140302720() { return 0x37u; }
// @decomp va=0x140302850 symbol=CLC_GamepadMsg__vfunc_8_140302850 status=cleaned name=CLC_GamepadMsg::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_GamepadMsg__vfunc_8_140302850() { return 0x41u; }
// @decomp va=0x1403087f0 symbol=CClient__vfunc_7_1403087f0 status=cleaned name=CClient::vfunc_7 subsys=network
extern "C" DECOMP_NOINLINE void CClient__vfunc_7_1403087f0(uint8* self) { *reinterpret_cast<uint8*>(self + 0x5A6) = (uint8)0x1ULL; }
// @decomp va=0x14030c190 symbol=sub_14030c190_14030c190 status=cleaned name=sub_14030c190 subsys=network
extern "C" DECOMP_NOINLINE void sub_14030c190_14030c190() { fn_tgt_140312A90(); }
// @decomp va=0x140313d30 symbol=CVEngineServer__vfunc_0_140313d30 status=cleaned name=CVEngineServer::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE uint32 CVEngineServer__vfunc_0_140313d30() { return g_val_16073B1B8; }
// @decomp va=0x140313db0 symbol=CVEngineServer__vfunc_3_140313db0 status=cleaned name=CVEngineServer::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE uint8 CVEngineServer__vfunc_3_140313db0() { return g_val_162C61208; }
// @decomp va=0x140313dc0 symbol=CVEngineServer__vfunc_6_140313dc0 status=cleaned name=CVEngineServer::vfunc_6 subsys=network
extern "C" DECOMP_NOINLINE uint64 CVEngineServer__vfunc_6_140313dc0() { return g_val_14B37CA68; }
// @decomp va=0x140313e60 symbol=CVEngineServer__vfunc_9_140313e60 status=cleaned name=CVEngineServer::vfunc_9 subsys=network
extern "C" DECOMP_NOINLINE uint32 CVEngineServer__vfunc_9_140313e60() { return g_val_1634423C0; }
// @decomp va=0x140314310 symbol=CVEngineServer__vfunc_25_140314310 status=cleaned name=CVEngineServer::vfunc_25 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer__vfunc_25_140314310() { fn_tgt_14020D5C0(); }
// @decomp va=0x140314cd0 symbol=CVEngineServer__vfunc_42_140314cd0 status=cleaned name=CVEngineServer::vfunc_42 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer__vfunc_42_140314cd0() { fn_tgt_14025E1E0(); }
// @decomp va=0x140314d20 symbol=CVEngineServer__vfunc_44_140314d20 status=cleaned name=CVEngineServer::vfunc_44 subsys=network
extern "C" DECOMP_NOINLINE uint32 CVEngineServer__vfunc_44_140314d20() { return g_val_16073B1BC; }
// @decomp va=0x140315030 symbol=CVEngineServer__vfunc_64_140315030 status=cleaned name=CVEngineServer::vfunc_64 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer__vfunc_64_140315030() { fn_tgt_140466C70(); }
// @decomp va=0x140315250 symbol=CVEngineServer__vfunc_120_140315250 status=cleaned name=CVEngineServer::vfunc_120 subsys=network
extern "C" DECOMP_NOINLINE void* CVEngineServer__vfunc_120_140315250() { return g_ptr_1634423B0; }
// @decomp va=0x140315260 symbol=CVEngineServer__vfunc_121_140315260 status=cleaned name=CVEngineServer::vfunc_121 subsys=network
extern "C" DECOMP_NOINLINE uint8 CVEngineServer__vfunc_121_140315260() { return g_val_16073AEEB; }
// @decomp va=0x140315520 symbol=CVEngineServer__vfunc_163_140315520 status=cleaned name=CVEngineServer::vfunc_163 subsys=network
extern "C" DECOMP_NOINLINE uint32 CVEngineServer__vfunc_163_140315520() { return g_val_14173638C; }
// @decomp va=0x140315530 symbol=CVEngineServer__vfunc_164_140315530 status=cleaned name=CVEngineServer::vfunc_164 subsys=network
extern "C" DECOMP_NOINLINE uint64 CVEngineServer__vfunc_164_140315530() { return g_val_16073B1C8; }
// @decomp va=0x1403159a0 symbol=CVEngineServer__vfunc_167_1403159a0 status=cleaned name=CVEngineServer::vfunc_167 subsys=network
extern "C" DECOMP_NOINLINE uint32 CVEngineServer__vfunc_167_1403159a0() { return g_val_1634DE458; }
// @decomp va=0x1403159b0 symbol=CVEngineServer__vfunc_169_1403159b0 status=cleaned name=CVEngineServer::vfunc_169 subsys=network
extern "C" DECOMP_NOINLINE uint8 CVEngineServer__vfunc_169_1403159b0() { return g_val_14B37C844; }
// @decomp va=0x1403159c0 symbol=CVEngineServer__vfunc_172_1403159c0 status=cleaned name=CVEngineServer::vfunc_172 subsys=network
extern "C" DECOMP_NOINLINE void* CVEngineServer__vfunc_172_1403159c0() { return g_ptr_16073AF30; }
// @decomp va=0x140316310 symbol=CVEngineServer__vfunc_203_140316310 status=cleaned name=CVEngineServer::vfunc_203 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer__vfunc_203_140316310(void* self, uint32 v) { g_set_16073AFB0 = v; }
// @decomp va=0x14031dbe0 symbol=sub_14031dbe0_14031dbe0 status=cleaned name=sub_14031dbe0 subsys=network
extern "C" DECOMP_NOINLINE void sub_14031dbe0_14031dbe0() { fn_tgt_14031D8E0(); }
// @decomp va=0x140326600 symbol=sub_140326600_140326600 status=cleaned name=sub_140326600 subsys=network
extern "C" DECOMP_NOINLINE void sub_140326600_140326600() { fn_tgt_140326300(); }
// @decomp va=0x140331560 symbol=sub_140331560_140331560 status=cleaned name=sub_140331560 subsys=network
extern "C" DECOMP_NOINLINE void sub_140331560_140331560() { fn_tgt_1403311E0(); }
// @decomp va=0x140342b90 symbol=sub_140342b90_140342b90 status=cleaned name=sub_140342b90 subsys=network
extern "C" DECOMP_NOINLINE void* sub_140342b90_140342b90() { return g_ptr_141874C40; }
// @decomp va=0x1403454e0 symbol=sub_1403454e0_1403454e0 status=cleaned name=sub_1403454e0 subsys=network
extern "C" DECOMP_NOINLINE void* sub_1403454e0_1403454e0() { return g_ptr_1417332A8; }
// @decomp va=0x140350dd0 symbol=CLC_CmdKeyValues__vfunc_8_140350dd0 status=cleaned name=CLC_CmdKeyValues::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 CLC_CmdKeyValues__vfunc_8_140350dd0() { return 0x3Bu; }
// @decomp va=0x140350e10 symbol=SVC_CmdKeyValues__vfunc_8_140350e10 status=cleaned name=SVC_CmdKeyValues::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_CmdKeyValues__vfunc_8_140350e10() { return 0x2Bu; }
// @decomp va=0x140350e80 symbol=shared_vfunc_350e80_140350e80 status=cleaned name=shared_vfunc_350e80 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_350e80_140350e80() { return 0x60u; }
// @decomp va=0x140350e90 symbol=SVC_SetTeam__vfunc_8_140350e90 status=cleaned name=SVC_SetTeam::GetType subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_SetTeam__vfunc_8_140350e90() { return 0x21u; }
// @decomp va=0x140350ed0 symbol=shared_vfunc_350ed0_140350ed0 status=cleaned name=shared_vfunc_350ed0 subsys=network
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_350ed0_140350ed0() { return 0xCu; }
// @decomp va=0x140350ef0 symbol=SVC_CreateStringTable__vfunc_12_140350ef0 status=cleaned name=SVC_CreateStringTable::GetSize subsys=network
extern "C" DECOMP_NOINLINE uint32 SVC_CreateStringTable__vfunc_12_140350ef0() { return 0x1B0u; }
// @decomp va=0x140353800 symbol=CLC_CmdKeyValues__vfunc_5_140353800 status=cleaned name=CLC_CmdKeyValues::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE void CLC_CmdKeyValues__vfunc_5_140353800() { fn_tgt_140353320(); }
// @decomp va=0x140353810 symbol=CLC_CmdKeyValues__vfunc_4_140353810 status=cleaned name=CLC_CmdKeyValues::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE void CLC_CmdKeyValues__vfunc_4_140353810() { fn_tgt_140353430(); }
// @decomp va=0x140353820 symbol=CLC_CmdKeyValues__vfunc_11_140353820 status=cleaned name=CLC_CmdKeyValues::ToString subsys=network
extern "C" DECOMP_NOINLINE void CLC_CmdKeyValues__vfunc_11_140353820() { fn_tgt_140353700(); }

// ============================================================================
// Additional Verified Leaf Helpers, Bitfield Accessors & VCall Thunks
// ============================================================================
class IAuto2VCall {
public:
    virtual void* v0() = 0;
    virtual void* v1() = 0;
    virtual void* v2() = 0;
    virtual void* v3() = 0;
    virtual void* v4() = 0;
    virtual void* v5() = 0;
    virtual void* v6() = 0;
    virtual void* v7() = 0;
    virtual void* v8() = 0;
    virtual void* v9() = 0;
    virtual void* v10() = 0;
    virtual void* v11() = 0;
    virtual void* v12() = 0;
    virtual void* v13() = 0;
    virtual void* v14() = 0;
    virtual void* v15() = 0;
    virtual void* v16() = 0;
    virtual void* v17() = 0;
    virtual void* v18() = 0;
    virtual void* v19() = 0;
    virtual void* v20() = 0;
    virtual void* v21() = 0;
    virtual void* v22() = 0;
    virtual void* v23() = 0;
    virtual void* v24() = 0;
    virtual void* v25() = 0;
    virtual void* v26() = 0;
    virtual void* v27() = 0;
    virtual void* v28() = 0;
    virtual void* v29() = 0;
    virtual void* v30() = 0;
    virtual void* v31() = 0;
    virtual void* v32() = 0;
    virtual void* v33() = 0;
    virtual void* v34() = 0;
    virtual void* v35() = 0;
    virtual void* v36() = 0;
    virtual void* v37() = 0;
    virtual void* v38() = 0;
    virtual void* v39() = 0;
    virtual void* v40() = 0;
    virtual void* v41() = 0;
    virtual void* v42() = 0;
    virtual void* v43() = 0;
    virtual void* v44() = 0;
    virtual void* v45() = 0;
    virtual void* v46() = 0;
    virtual void* v47() = 0;
    virtual void* v48() = 0;
    virtual void* v49() = 0;
    virtual void* v50() = 0;
    virtual void* v51() = 0;
    virtual void* v52() = 0;
    virtual void* v53() = 0;
    virtual void* v54() = 0;
    virtual void* v55() = 0;
    virtual void* v56() = 0;
    virtual void* v57() = 0;
    virtual void* v58() = 0;
    virtual void* v59() = 0;
    virtual void* v60() = 0;
    virtual void* v61() = 0;
    virtual void* v62() = 0;
    virtual void* v63() = 0;
    virtual void* v64() = 0;
    virtual void* v65() = 0;
    virtual void* v66() = 0;
    virtual void* v67() = 0;
    virtual void* v68() = 0;
    virtual void* v69() = 0;
    virtual void* v70() = 0;
    virtual void* v71() = 0;
    virtual void* v72() = 0;
    virtual void* v73() = 0;
    virtual void* v74() = 0;
    virtual void* v75() = 0;
    virtual void* v76() = 0;
    virtual void* v77() = 0;
    virtual void* v78() = 0;
    virtual void* v79() = 0;
    virtual void* v80() = 0;
    virtual void* v81() = 0;
    virtual void* v82() = 0;
    virtual void* v83() = 0;
    virtual void* v84() = 0;
    virtual void* v85() = 0;
    virtual void* v86() = 0;
    virtual void* v87() = 0;
    virtual void* v88() = 0;
    virtual void* v89() = 0;
    virtual void* v90() = 0;
    virtual void* v91() = 0;
    virtual void* v92() = 0;
    virtual void* v93() = 0;
    virtual void* v94() = 0;
    virtual void* v95() = 0;
    virtual void* v96() = 0;
    virtual void* v97() = 0;
    virtual void* v98() = 0;
    virtual void* v99() = 0;
    virtual void* v100() = 0;
    virtual void* v101() = 0;
    virtual void* v102() = 0;
    virtual void* v103() = 0;
    virtual void* v104() = 0;
    virtual void* v105() = 0;
    virtual void* v106() = 0;
    virtual void* v107() = 0;
    virtual void* v108() = 0;
    virtual void* v109() = 0;
    virtual void* v110() = 0;
    virtual void* v111() = 0;
    virtual void* v112() = 0;
    virtual void* v113() = 0;
    virtual void* v114() = 0;
    virtual void* v115() = 0;
    virtual void* v116() = 0;
    virtual void* v117() = 0;
    virtual void* v118() = 0;
    virtual void* v119() = 0;
    virtual void* v120() = 0;
    virtual void* v121() = 0;
    virtual void* v122() = 0;
    virtual void* v123() = 0;
    virtual void* v124() = 0;
    virtual void* v125() = 0;
    virtual void* v126() = 0;
    virtual void* v127() = 0;
    virtual void* v128() = 0;
    virtual void* v129() = 0;
    virtual void* v130() = 0;
    virtual void* v131() = 0;
    virtual void* v132() = 0;
    virtual void* v133() = 0;
    virtual void* v134() = 0;
    virtual void* v135() = 0;
    virtual void* v136() = 0;
    virtual void* v137() = 0;
    virtual void* v138() = 0;
    virtual void* v139() = 0;
    virtual void* v140() = 0;
    virtual void* v141() = 0;
    virtual void* v142() = 0;
    virtual void* v143() = 0;
    virtual void* v144() = 0;
    virtual void* v145() = 0;
    virtual void* v146() = 0;
    virtual void* v147() = 0;
    virtual void* v148() = 0;
    virtual void* v149() = 0;
    virtual void* v150() = 0;
    virtual void* v151() = 0;
    virtual void* v152() = 0;
    virtual void* v153() = 0;
    virtual void* v154() = 0;
    virtual void* v155() = 0;
    virtual void* v156() = 0;
    virtual void* v157() = 0;
    virtual void* v158() = 0;
    virtual void* v159() = 0;
    virtual void* v160() = 0;
    virtual void* v161() = 0;
    virtual void* v162() = 0;
    virtual void* v163() = 0;
    virtual void* v164() = 0;
    virtual void* v165() = 0;
    virtual void* v166() = 0;
    virtual void* v167() = 0;
    virtual void* v168() = 0;
    virtual void* v169() = 0;
    virtual void* v170() = 0;
    virtual void* v171() = 0;
    virtual void* v172() = 0;
    virtual void* v173() = 0;
    virtual void* v174() = 0;
    virtual void* v175() = 0;
    virtual void* v176() = 0;
    virtual void* v177() = 0;
    virtual void* v178() = 0;
    virtual void* v179() = 0;
    virtual void* v180() = 0;
    virtual void* v181() = 0;
    virtual void* v182() = 0;
    virtual void* v183() = 0;
    virtual void* v184() = 0;
    virtual void* v185() = 0;
    virtual void* v186() = 0;
    virtual void* v187() = 0;
    virtual void* v188() = 0;
    virtual void* v189() = 0;
    virtual void* v190() = 0;
    virtual void* v191() = 0;
    virtual void* v192() = 0;
    virtual void* v193() = 0;
    virtual void* v194() = 0;
    virtual void* v195() = 0;
    virtual void* v196() = 0;
    virtual void* v197() = 0;
    virtual void* v198() = 0;
    virtual void* v199() = 0;
};
class IAuto2VCallP {
public:
    virtual void v0() = 0;
    virtual void* vp1(void*) = 0;
};
class IAuto2VCallI {
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void* vi8(int32) = 0;
};
extern "C" void g_Auto2_Fn0();
extern "C" void* g_Auto2_Fn1(void*);
extern "C" void g_Auto2_Fn1V(void*);
extern "C" void* g_Auto2_Fn1U_14027A450(uint32);
extern "C" void* g_Auto2_Fn1U_140274200(uint32);
extern "C" void* g_Auto2_Fn2(void*, void*);
extern "C" void* g_Auto2_Fn2U(void*, uint32);
extern "C" void* g_Auto2_Fn3(void*, void*, void*);
extern "C" void* g_Auto2_Fn3U(uint32, void*, void*);
extern "C" void (*g_NotifyValue_14C119A98)(uint32);
extern "C" char g_Auto2_Str[16];
extern "C" int32 g_Auto2_Int_1634423C0;
extern "C" int32 g_Auto2_Int_16073AE08;
extern "C" uint8 g_Auto2_Byte;
extern "C" int32 g_Auto2_IntArr[256];

// @decomp va=0x1402c06f0 symbol=Auto2_net_1402c06f0 status=cleaned name=sub_1402c06f0 subsys=network
extern "C" DECOMP_NOINLINE void Auto2_net_1402c06f0()
{
    if (g_Auto2_Byte != 0)
        g_Auto2_Fn0();
}

// @decomp va=0x1402c3800 symbol=Auto2_net_1402c3800 status=cleaned name=vgui::TileViewPanelEx::vfunc_239 subsys=network
extern "C" DECOMP_NOINLINE void* Auto2_net_1402c3800(uint8* self, int32 v)
{
    *reinterpret_cast<int32*>(self + 0x2b0) = v;
    return reinterpret_cast<IAuto2VCall*>(self)->v5();
}

// @decomp va=0x1402c58c0 symbol=Auto2_net_1402c58c0 status=cleaned name=CRenderTextureEditor::vfunc_307 subsys=network
extern "C" DECOMP_NOINLINE void* Auto2_net_1402c58c0(uint8* self, int32 v)
{
    *reinterpret_cast<int32*>(self + 0x3b4) = v;
    return reinterpret_cast<IAuto2VCall*>(self)->v5();
}

// @decomp va=0x1402c94f0 symbol=Auto2_net_1402c94f0 status=cleaned name=CRenderTexturesListViewPanel::vfunc_244 subsys=network
extern "C" DECOMP_NOINLINE void Auto2_net_1402c94f0(void* self, int32* a, int32* b)
{
    *a = 232;
    *b = 267;
}

// @decomp va=0x1402d34f0 symbol=Auto2_net_1402d34f0 status=cleaned name=CClientState::vfunc_6 subsys=network
extern "C" DECOMP_NOINLINE void* Auto2_net_1402d34f0(uint8* self)
{
    return reinterpret_cast<IAuto2VCall*>(self + 0x18758)->v1();
}

// @decomp va=0x1402dbd30 symbol=Auto2_net_1402dbd30 status=cleaned name=sub_1402dbd30 subsys=network
extern "C" DECOMP_NOINLINE void* Auto2_net_1402dbd30(void* self, void* a, const uint32* b)
{
    return g_Auto2_Fn2U(a, *b);
}

// @decomp va=0x1402ee260 symbol=Auto2_net_1402ee260 status=cleaned name=sub_1402ee260 subsys=network
extern "C" DECOMP_NOINLINE int32 Auto2_net_1402ee260(int32 a, int32 b)
{
    return (a < b) ? a : b;
}

// @decomp va=0x1402f3860 symbol=Auto2_net_1402f3860 status=cleaned name=sub_1402f3860 subsys=network
extern "C" DECOMP_NOINLINE void Auto2_net_1402f3860(const uint8* self)
{
    g_NotifyValue_14C119A98(*reinterpret_cast<const uint32*>(self + 0x28));
}

// @decomp va=0x1402f39b0 symbol=Auto2_net_1402f39b0 status=cleaned name=sub_1402f39b0 subsys=network
extern "C" DECOMP_NOINLINE void Auto2_net_1402f39b0(const uint8* self)
{
    g_NotifyValue_14C119A98(*reinterpret_cast<const uint32*>(self + 0x40));
}

// @decomp va=0x1402fc420 symbol=Auto2_net_1402fc420 status=cleaned name=sub_1402fc420 subsys=network
extern "C" DECOMP_NOINLINE void* Auto2_net_1402fc420(void*** self)
{
    return g_Auto2_Fn1(**self);
}

// @decomp va=0x140301a30 symbol=Auto2_net_140301a30 status=cleaned name=sub_140301a30 subsys=network
extern "C" DECOMP_NOINLINE bool Auto2_net_140301a30(const uint8* self)
{
    **reinterpret_cast<uint64* const*>(self + 0x70) = *reinterpret_cast<const uint64*>(self + 0x28);
    return true;
}

// @decomp va=0x140306760 symbol=Auto2_net_140306760 status=cleaned name=CClient::vfunc_10 subsys=network
extern "C" DECOMP_NOINLINE bool Auto2_net_140306760(uint8* self, const uint8* msg)
{
    *reinterpret_cast<uint32*>(self + 0x3d0) = *reinterpret_cast<const uint32*>(msg + 0x20);
    return true;
}

// @decomp va=0x140306770 symbol=Auto2_net_140306770 status=cleaned name=CClient::vfunc_11 subsys=network
extern "C" DECOMP_NOINLINE bool Auto2_net_140306770(uint8* self)
{
    self[0x48704] = 1;
    return true;
}

// @decomp va=0x1403085b0 symbol=Auto2_net_1403085b0 status=cleaned name=ServerDataBlockSender::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE uint8* Auto2_net_1403085b0(const uint8* self)
{
    return *reinterpret_cast<uint8* const*>(self + 0x80) + 0x16;
}

// @decomp va=0x140314140 symbol=Auto2_net_140314140 status=cleaned name=CVEngineServer::vfunc_19 subsys=network
extern "C" DECOMP_NOINLINE void* Auto2_net_140314140(void* self, uint16 v)
{
    return g_Auto2_Fn1U_14027A450((uint32)v);
}

// @decomp va=0x1403141b0 symbol=Auto2_net_1403141b0 status=cleaned name=CVEngineServer::vfunc_21 subsys=network
extern "C" DECOMP_NOINLINE bool Auto2_net_1403141b0()
{
    return g_Auto2_Int_1634423C0 < 16383;
}

// @decomp va=0x1403149d0 symbol=Auto2_net_1403149d0 status=cleaned name=CVEngineServer::vfunc_35 subsys=network
extern "C" DECOMP_NOINLINE uint32 Auto2_net_1403149d0(void* self, uint16 v)
{
    return v;
}

// @decomp va=0x140315270 symbol=Auto2_net_140315270 status=cleaned name=CVEngineServer::vfunc_122 subsys=network
extern "C" DECOMP_NOINLINE bool Auto2_net_140315270()
{
    return g_Auto2_Int_16073AE08 == 3;
}

// @decomp va=0x140315830 symbol=Auto2_net_140315830 status=cleaned name=CVEngineServer::vfunc_108 subsys=network
extern "C" DECOMP_NOINLINE void* Auto2_net_140315830()
{
    return g_Auto2_Fn1U_140274200(1);
}

// @decomp va=0x140316380 symbol=Auto2_net_140316380 status=cleaned name=CVEngineServer::vfunc_206 subsys=network
extern "C" DECOMP_NOINLINE bool Auto2_net_140316380()
{
    return g_Auto2_Int_16073AE08 == 1;
}

// @decomp va=0x140356750 symbol=Auto2_net_140356750 status=cleaned name=SVC_MatchmakingETAs::ToString subsys=network
extern "C" DECOMP_NOINLINE void* Auto2_net_140356750(IAuto2VCall* self)
{
    return self->v9();
}

