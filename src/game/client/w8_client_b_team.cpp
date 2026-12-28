#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client team, playlist, and gamemode query helpers
// ---------------------------------------------------------------------------

struct C_TeamStub
{
    u8 pad_000[0xa00];
    int m_iStat[4];       // +0xa00..+0xa0f
    u8 pad_a10[0x04];
    int m_iTeamNumber;    // +0xa14
    u8 pad_a18[0x20];
    char m_szTeamName[1]; // +0xa38
};

struct TeamOverrideEntry
{
    int stat[4];
    u8 pad[0x08];
};

extern C_TeamStub** g_pTeamList;
extern int g_nTeamCount;
extern u8 g_TeamOverrideFlags[];
extern TeamOverrideEntry g_TeamOverrideStats[];

class IEngineClientPlaylist
{
public:
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual int GetPlaylistCount() = 0;                                                       // +0x210
    virtual const char* GetPlaylistName(int idx) = 0;                                         // +0x218
    virtual const char* GetPlaylistVarString(const char* pPlaylist, const char* pVar) = 0;    // +0x220
    virtual const char* GetPlaylistVarOrUseValueOriginal(const char* pP, const char* pV) = 0; // +0x228
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual const char* GetGamemodeVar(const char* pGamemode, const char* pVar) = 0;          // +0x290
    virtual void vf298() = 0;
    virtual const char* GetCurrentPlaylistName() = 0;                                         // +0x2a0
    virtual void vf2a8() = 0;
    virtual const char* GetCurrentPlaylistVarString(const char* pVar) = 0;                    // +0x2b0
    virtual void vf2b8() = 0;
    virtual const char* GetCurrentPlaylistVarOrUseValue(const char* pVar) = 0;                // +0x2c0
    virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual u8 GetCurrentPlaylistGamemodesCount() = 0;                                        // +0x2e8
    virtual u8 GetPlaylistGamemodesCount(const char* pPlaylist) = 0;                          // +0x2f0
    virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0;
    virtual const char* GetCurrentPlaylistGamemodeByIndexVar(u8 idx, const char* pVar) = 0;   // +0x310
    virtual u8 GetCurrentPlaylistGamemodeByIndexMapsCount(u8 idx) = 0;                        // +0x318
    virtual u8 GetPlaylistGamemodeByIndexMapsCount(const char* pPlaylist, u8 idx) = 0;        // +0x320
    virtual void vf328() = 0; virtual void vf330() = 0;
    virtual u8 GetCurrentPlaylistMapsCount() = 0;                                             // +0x338
    virtual u8 GetPlaylistMapsCount(const char* pPlaylist) = 0;                               // +0x340
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0;
    virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual bool AreWeMatchmaking() = 0;                                                      // +0x380
    virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0;
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0;
    virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0;
    virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0;
    virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0;
    virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0;
    virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0;
    virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0;
    virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0;
    virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0;
    virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0;
    virtual bool IsConnectedOrPlaying() = 0;                                                  // +0x628
};

extern IEngineClientPlaylist* g_pEngineClientPlaylist;
extern "C" void Client_Warning(const char* fmt, ...);
extern "C" __declspec(dllimport) u32 __stdcall GetCurrentThreadId(void);
extern u32 g_dwServerThreadId;
extern int g_nVMContextIdx[2];
extern void* g_pVMContextSlots[2][512];
extern void* g_pClientVM;
extern void* g_pServerVM;
extern void* g_pActiveVM;

static __forceinline bool Client_IsPlaylistContextAvailable()
{
    if (g_pEngineClientPlaylist->IsConnectedOrPlaying())
        return true;
    int side = (GetCurrentThreadId() != g_dwServerThreadId) ? 1 : 0;
    void* pVM = nullptr;
    if (g_nVMContextIdx[side])
        pVM = g_pVMContextSlots[side][g_nVMContextIdx[side]];
    if (!pVM)
        pVM = !side ? g_pClientVM : g_pServerVM;
    return pVM != g_pActiveVM;
}

static inline C_TeamStub* GetTeamByIndex(int idx)
{
    for (int i = 0; i < g_nTeamCount; ++i)
    {
        if (g_pTeamList[i]->m_iTeamNumber == idx)
            return g_pTeamList[i];
    }
    return nullptr;
}

// @decomp va=0x14082b5e0 symbol=Client_GetTeamName status=cleaned name=Client_GetTeamName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Client_GetTeamName(int teamNum)
{
    if (teamNum < 0 || teamNum >= g_nTeamCount)
    {
        Client_Warning("Invalid team index: %d", teamNum);
        return nullptr;
    }
    return GetTeamByIndex(teamNum)->m_szTeamName;
}

// @decomp va=0x14082b660 symbol=Client_GetTeamStat0 status=cleaned name=Client_GetTeamStat0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_GetTeamStat0(int teamNum)
{
    if (teamNum < 0 || teamNum >= g_nTeamCount)
    {
        Client_Warning("Invalid team index: %d", teamNum);
        return 0;
    }
    C_TeamStub* pTeam = GetTeamByIndex(teamNum);
    int idx = pTeam->m_iTeamNumber;
    if ((u32)idx <= 3u && g_TeamOverrideFlags[idx])
        return g_TeamOverrideStats[idx].stat[0];
    return pTeam->m_iStat[0];
}

// @decomp va=0x14082b700 symbol=Client_GetTeamStat1 status=cleaned name=Client_GetTeamStat1 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_GetTeamStat1(int teamNum)
{
    if (teamNum < 0 || teamNum >= g_nTeamCount)
    {
        Client_Warning("Invalid team index: %d", teamNum);
        return 0;
    }
    C_TeamStub* pTeam = GetTeamByIndex(teamNum);
    int idx = pTeam->m_iTeamNumber;
    if ((u32)idx <= 3u && g_TeamOverrideFlags[idx])
        return g_TeamOverrideStats[idx].stat[1];
    return pTeam->m_iStat[1];
}

// @decomp va=0x14082b7a0 symbol=Client_GetTeamStat2 status=cleaned name=Client_GetTeamStat2 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_GetTeamStat2(int teamNum)
{
    if (teamNum < 0 || teamNum >= g_nTeamCount)
    {
        Client_Warning("Invalid team index: %d", teamNum);
        return 0;
    }
    C_TeamStub* pTeam = GetTeamByIndex(teamNum);
    int idx = pTeam->m_iTeamNumber;
    if ((u32)idx <= 3u && g_TeamOverrideFlags[idx])
        return g_TeamOverrideStats[idx].stat[2];
    return pTeam->m_iStat[2];
}

// @decomp va=0x14082b840 symbol=Client_GetTeamStat3 status=cleaned name=Client_GetTeamStat3 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_GetTeamStat3(int teamNum)
{
    if (teamNum < 0 || teamNum >= g_nTeamCount)
    {
        Client_Warning("Invalid team index: %d", teamNum);
        return 0;
    }
    C_TeamStub* pTeam = GetTeamByIndex(teamNum);
    int idx = pTeam->m_iTeamNumber;
    if ((u32)idx <= 3u && g_TeamOverrideFlags[idx])
        return g_TeamOverrideStats[idx].stat[3];
    return pTeam->m_iStat[3];
}
















