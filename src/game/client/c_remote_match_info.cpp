#include "vscript/script_numeric.h"

namespace MatchInfoScript
{
using namespace ScriptNumeric;

struct Client
{
    byte pad[8];
    char name[0x14c];
    int teamNum;
    int score;
    int kills;
    int deaths;
    byte reserved[4];
};

struct Match
{
    byte pad[0x118];
    char datacenter[64];
    char gamemode[64];
    char playlist[32];
    char map[40];
    int maxClients;
    unsigned numClients;
    int unused;
    int maxRounds;
    int roundsWonIMC;
    int roundsWonMilitia;
    int timeLimitSecs;
    int elapsedSecs;
    int maxScore;
    int teamsLeft;
    byte reserved[16];
    Client clients[128];
    int teamScores[128];
};

static_assert(sizeof(Client) == 0x168, "Remote client stride");
static_assert(offsetof(Match, teamScores) == 0xb618, "Team score table");

struct Engine
{
    struct Methods
    {
        void* unused[0xd00 / sizeof(void*)];
        const Match* (*GetRemoteMatchInfo)(Engine*);
    }* methods;
};

extern "C"
{
    extern Engine* g_Engine_14D415040;
    void SQ_NewStruct_141063280(VM*, int);
    void SQ_SetField_1410633B0(VM*, int);
    void SQ_PushString_141061A50(VM*, const char*, int);
    void SQ_NewArray_141062040(VM*, int);
    void SQ_ArrayAppend_1410621F0(VM*, int);

    extern int g_RemoteMatchInfo_1422E0C78;
    extern int g_datacenter_1422E0BC8;
    extern int g_gamemode_1422E0BE8;
    extern int g_playlist_1422E0C08;
    extern int g_map_1422E0B28;
    extern int g_maxClients_1422E0C98;
    extern int g_numClients_1422E0C28;
    extern int g_maxScore_1422E0B68;
    extern int g_maxRounds_1422E0CD8;
    extern int g_roundsWonIMC_1422E0B48;
    extern int g_roundsWonMilitia_1422E0CB8;
    extern int g_timeLimitSecs_1422E0CF8;
    extern int g_timeLeftSecs_1422E0C48;
    extern int g_teamsLeft_1422E0B08;
    extern int g_RemoteClientInfoFromMatchInfo_1422D9C78;
    extern int g_name_1422DE748;
    extern int g_teamNum_1422E2500;
    extern int g_score_1422D9368;
    extern int g_kills_1422DBB98;
    extern int g_deaths_1422DA268;
    extern int g_clients_1422E0B88;
    extern int g_teamScores_1422E0BA8;
}

static FORCEINLINE void PushInt(VM* vm, int value)
{
    Value result;
    result.object = nullptr;
    result.tag = 0x05000002;
    result.integer = value;
    PushValue(vm, result);
}

// @decomp va=0x14078ad40 symbol=Global_VMCall_14078AD40 status=cleaned name=GetRemoteMatchInfo subsys=client_entities
extern "C" DECOMP_NOINLINE int Global_VMCall_14078AD40(VM* vm)
{
    const Match* match = g_Engine_14D415040->methods->GetRemoteMatchInfo(g_Engine_14D415040);
    SQ_NewStruct_141063280(vm, g_RemoteMatchInfo_1422E0C78);
    SQ_PushString_141061A50(vm, match->datacenter, -1);
    SQ_SetField_1410633B0(vm, g_datacenter_1422E0BC8);
    SQ_PushString_141061A50(vm, match->gamemode, -1);
    SQ_SetField_1410633B0(vm, g_gamemode_1422E0BE8);
    SQ_PushString_141061A50(vm, match->playlist, -1);
    SQ_SetField_1410633B0(vm, g_playlist_1422E0C08);
    SQ_PushString_141061A50(vm, match->map, -1);
    SQ_SetField_1410633B0(vm, g_map_1422E0B28);
    PushInt(vm, match->maxClients);
    SQ_SetField_1410633B0(vm, g_maxClients_1422E0C98);
    PushInt(vm, match->numClients);
    SQ_SetField_1410633B0(vm, g_numClients_1422E0C28);
    PushInt(vm, match->maxScore);
    SQ_SetField_1410633B0(vm, g_maxScore_1422E0B68);
    PushInt(vm, match->maxRounds);
    SQ_SetField_1410633B0(vm, g_maxRounds_1422E0CD8);
    PushInt(vm, match->roundsWonIMC);
    SQ_SetField_1410633B0(vm, g_roundsWonIMC_1422E0B48);
    PushInt(vm, match->roundsWonMilitia);
    SQ_SetField_1410633B0(vm, g_roundsWonMilitia_1422E0CB8);
    // The match report publishes the Militia round count twice.
    PushInt(vm, match->roundsWonMilitia);
    SQ_SetField_1410633B0(vm, g_roundsWonMilitia_1422E0CB8);
    PushInt(vm, match->timeLimitSecs);
    SQ_SetField_1410633B0(vm, g_timeLimitSecs_1422E0CF8);
    PushInt(vm, match->timeLimitSecs - match->elapsedSecs);
    SQ_SetField_1410633B0(vm, g_timeLeftSecs_1422E0C48);
    PushInt(vm, match->teamsLeft);
    SQ_SetField_1410633B0(vm, g_teamsLeft_1422E0B08);

    SQ_NewArray_141062040(vm, 0);
    for (unsigned i = 0; i < match->numClients; ++i)
    {
        SQ_NewStruct_141063280(vm, g_RemoteClientInfoFromMatchInfo_1422D9C78);
        const Client& client = match->clients[i];
        SQ_PushString_141061A50(vm, client.name, -1);
        SQ_SetField_1410633B0(vm, g_name_1422DE748);
        PushInt(vm, client.teamNum);
        SQ_SetField_1410633B0(vm, g_teamNum_1422E2500);
        PushInt(vm, client.score);
        SQ_SetField_1410633B0(vm, g_score_1422D9368);
        PushInt(vm, client.kills);
        SQ_SetField_1410633B0(vm, g_kills_1422DBB98);
        PushInt(vm, client.deaths);
        SQ_SetField_1410633B0(vm, g_deaths_1422DA268);
        SQ_ArrayAppend_1410621F0(vm, -2);
    }
    SQ_SetField_1410633B0(vm, g_clients_1422E0B88);

    SQ_NewArray_141062040(vm, 0);
    for (unsigned i = 0; i < 128; ++i)
    {
        PushInt(vm, match->teamScores[i]);
        SQ_ArrayAppend_1410621F0(vm, -2);
    }
    SQ_SetField_1410633B0(vm, g_teamScores_1422E0BA8);
    return 1;
}
}
