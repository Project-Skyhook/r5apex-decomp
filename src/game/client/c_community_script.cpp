#include "vscript/script_numeric.h"

namespace CommunityScript
{
using namespace ScriptNumeric;

struct UserInfo
{
    char hardware[16];
    s64 uid;
    char name[32];
    int wins;
    byte pad[4];
    s64 kills;
    int matches;
    int banReason;
    int banSeconds;
    int eliteStreak;
    int rankScore;
    char rankedPeriodName[32];
    int rankedLadderPos;
    int lastCharIdx;
    int charData[32];
    byte isLivestreaming;
    byte isOnline;
    byte pad2[2];
    int privacySetting;
    byte isJoinable;
    byte partyFull;
    byte partyInMatch;
    byte pad3;
    float lastServerChangeTime;
    int numCommunities;
    byte reserved[0x78];
};
static_assert(sizeof(UserInfo) == 0x190, "Community user record");

struct String : RefCounted
{
    byte pad[0x18];
    SharedState* owner;
};

extern "C"
{
    bool QueryUser_14031C870(const char*, u64, void*, UserInfo*, bool);
    String* SQString_Create_140B34C60(void*, const char*, int);
    int Format_14047CBE0(char*, size_t, const char*, ...);
    void SQ_NewStruct_141063280(VM*, int);
    void SQ_SetField_1410633B0(VM*, int);
    void SQ_PushString_141061A50(VM*, const char*, int);
    void SQ_PushInteger_141061C70(VM*, int);
    void SQ_NewArray_141062040(VM*, int);
    void SQ_ArrayAppend_1410621F0(VM*, int);
    extern const char* g_Privacy_14131A0C8[];
    extern int g_CommunityUserInfo_1422DE068;
    extern int g_hardware_1422DDEF8;
    extern int g_uid_1422DDF38;
    extern int g_name_1422DE7A8;
    extern int g_lastCharIdx_1422DDFD8;
    extern int g_charData_1422DE0C8;
    extern int g_wins_1422DE128;
    extern int g_matches_1422DDFF8;
    extern int g_banReason_1422DE148;
    extern int g_banSeconds_1422DDFB8;
    extern int g_eliteStreak_1422DDF18;
    extern int g_rankScore_1422E0508;
    extern int g_rankedPeriodName_1422DDF98;
    extern int g_rankedLadderPos_1422DDF58;
    extern int g_kills_1422DDF78;
    extern int g_isLivestreaming_1422DE0E8;
    extern int g_isOnline_1422DE038;
    extern int g_partyFull_1422DE018;
    extern int g_partyInMatch_1422E2470;
    extern int g_lastServerChangeTime_1422DE088;
    extern int g_isJoinable_1422DED48;
    extern int g_numCommunities_1422DE108;
    extern int g_privacySetting_1422DE0A8;
}

static FORCEINLINE void PushString(VM* vm, const char* text)
{
    SharedState* shared = vm->shared;
    void* table;
    std::memcpy(&table, shared->pad + 0x4048, sizeof(table));
    String* str = SQString_Create_140B34C60(table, text, -1);
    struct StringSlot
    {
        u32 type;
        u32 pad;
        RefCounted* object;
    };
    static_assert(sizeof(StringSlot) == sizeof(Value), "String value layout");
    StringSlot raw;
    raw.type = 0x08000010;
    raw.pad = 0;
    raw.object = str;
    Value value;
    std::memcpy(&value, &raw, sizeof(value));
    str->owner = shared;
    // Hold a temporary reference while replacing the previous stack entry.
    ++value.object->refs;
    const unsigned index = vm->top++;
    Value& slot = vm->stack[index];
    ++value.object->refs;
    ReplaceSlot(slot, value);
    if (!--str->refs)
        str->Release();
}

static FORCEINLINE void PushInt(VM* vm, int n)
{
    Value value;
    value.object = nullptr;
    value.tag = 0x05000002;
    value.integer = n;
    PushValue(vm, value);
}

static FORCEINLINE void PushBool(VM* vm, bool b)
{
    struct NumericSlot
    {
        u32 type;
        u32 pad;
        union { void* object; int integer; };
    };
    static_assert(sizeof(NumericSlot) == sizeof(Value), "Numeric value layout");
    NumericSlot raw;
    raw.type = 0x01000008;
    raw.pad = 0;
    raw.object = nullptr;
    raw.integer = b;
    Value value;
    std::memcpy(&value, &raw, sizeof(value));
    PushValue(vm, value);
}

static FORCEINLINE void PushFloat(VM* vm, float f)
{
    Value value;
    value.object = nullptr;
    value.number = f;
    value.tag = 0x05000004;
    PushValue(vm, value);
}

// @decomp va=0x14078d2d0 symbol=FindUser_14078D2D0 status=cleaned name=FindUser subsys=client_entities
extern "C" DECOMP_NOINLINE int FindUser_14078D2D0(VM* vm, const char* hardware, u64 uid, void* users)
{
    UserInfo user;
    if (!QueryUser_14031C870(hardware, uid, users, &user, true))
        return 0;

    SQ_NewStruct_141063280(vm, g_CommunityUserInfo_1422DE068);
    PushString(vm, user.hardware);
    SQ_SetField_1410633B0(vm, g_hardware_1422DDEF8);
    char uidText[64];
    Format_14047CBE0(uidText, sizeof(uidText), "%lld", user.uid);
    PushString(vm, uidText);
    SQ_SetField_1410633B0(vm, g_uid_1422DDF38);
    PushString(vm, user.name);
    SQ_SetField_1410633B0(vm, g_name_1422DE7A8);
    SQ_PushInteger_141061C70(vm, user.lastCharIdx);
    SQ_SetField_1410633B0(vm, g_lastCharIdx_1422DDFD8);

    SQ_NewArray_141062040(vm, 0);
    for (int i = 0; i < 32; ++i)
    {
        PushInt(vm, user.charData[i]);
        SQ_ArrayAppend_1410621F0(vm, -2);
    }
    SQ_SetField_1410633B0(vm, g_charData_1422DE0C8);

    PushInt(vm, user.wins);
    SQ_SetField_1410633B0(vm, g_wins_1422DE128);
    PushInt(vm, user.matches);
    SQ_SetField_1410633B0(vm, g_matches_1422DDFF8);
    PushInt(vm, user.banReason);
    SQ_SetField_1410633B0(vm, g_banReason_1422DE148);
    PushInt(vm, user.banSeconds);
    SQ_SetField_1410633B0(vm, g_banSeconds_1422DDFB8);
    PushInt(vm, user.eliteStreak);
    SQ_SetField_1410633B0(vm, g_eliteStreak_1422DDF18);
    PushInt(vm, user.rankScore);
    SQ_SetField_1410633B0(vm, g_rankScore_1422E0508);
    PushString(vm, user.rankedPeriodName);
    SQ_SetField_1410633B0(vm, g_rankedPeriodName_1422DDF98);
    PushInt(vm, user.rankedLadderPos);
    SQ_SetField_1410633B0(vm, g_rankedLadderPos_1422DDF58);

    char killsText[64];
    Format_14047CBE0(killsText, sizeof(killsText), "%lld", user.kills);
    PushString(vm, killsText);
    SQ_SetField_1410633B0(vm, g_kills_1422DDF78);

    PushBool(vm, user.isLivestreaming != 0);
    SQ_SetField_1410633B0(vm, g_isLivestreaming_1422DE0E8);
    PushBool(vm, user.isOnline != 0);
    SQ_SetField_1410633B0(vm, g_isOnline_1422DE038);
    PushBool(vm, user.partyFull != 0);
    SQ_SetField_1410633B0(vm, g_partyFull_1422DE018);
    PushBool(vm, user.partyInMatch != 0);
    SQ_SetField_1410633B0(vm, g_partyInMatch_1422E2470);
    PushFloat(vm, user.lastServerChangeTime);
    SQ_SetField_1410633B0(vm, g_lastServerChangeTime_1422DE088);
    PushBool(vm, user.isJoinable != 0);
    SQ_SetField_1410633B0(vm, g_isJoinable_1422DED48);
    PushInt(vm, user.numCommunities);
    SQ_SetField_1410633B0(vm, g_numCommunities_1422DE108);
    SQ_PushString_141061A50(vm, g_Privacy_14131A0C8[user.privacySetting], -1);
    SQ_SetField_1410633B0(vm, g_privacySetting_1422DE0A8);
    return 1;
}
}
namespace CommunityScript
{
struct PartyMember
{
    byte pad[3];
    byte hardware;
    char name[0x104];
    u64 uid;
    byte reserved[0xb8];
    byte ready;
    byte tail[15];
};
static_assert(sizeof(PartyMember) == 0x1d8, "Party member stride");

struct Party
{
    byte pad[8];
    u64 originatorUID;
    char originatorName[0x104];
    char type[0x60];
    float expiry;
    int claimed;
    byte reserved[0x1fe - 0x17c];
    bool leader;
    bool joined;
    byte gap[16];
    PartyMember members[128];
    byte pad2[0xf0f0 - 0xee10];
    bool searching;
    byte pad3[0xf2b4 - 0xf0f1];
    int slots;
    byte pad4[0xf2f8 - 0xf2b8];
    char playlist[64];
};
static_assert(offsetof(Party, playlist) == 0xf2f8, "Party playlist");

struct PartyService
{
    struct Methods
    {
        void* reserved[0xd50 / sizeof(void*)];
        const Party* (*GetOpenInvite)(PartyService*);
        const Party* (*GetParty)(PartyService*);
    }* methods;
};
extern "C"
{
    extern PartyService* g_Service_14D415040;
    void SQ_PushBool_141061CD0(VM*, bool);
    void SQ_PushFloat_141061DA0(VM*, float);
    double Time_140466C00();
    extern int g_OpenInvite_1422D9D68;
    extern int g_inviteType_1422D98B0;
    extern int g_playlistName_1422D9B08;
    extern int g_originatorName_1422E0DD8;
    extern int g_originatorUID_1422D8FC8;
    extern int g_numSlots_1422DCA78;
    extern int g_numFreeSlots_1422D95A8;
    extern int g_numClaimedSlots_1422D9890;
    extern int g_timeLeft_1422E07D8;
    extern int g_amIInThis_1422D9088;
    extern int g_amILeader_1422DBAD8;
    extern int g_PartyMember_1422D9D38;
    extern int g_name_1422DE788;
    extern int g_uid_1422D8BB0;
    extern int g_ready_1422D8438;
    extern int g_members_1422DBF98;
}

// @decomp va=0x14078c740 symbol=Global_VMCall_14078C740 status=cleaned name=GetOpenInvite subsys=client_entities
extern "C" DECOMP_NOINLINE int Global_VMCall_14078C740(VM* vm)
{
    SQ_NewStruct_141063280(vm, g_OpenInvite_1422D9D68);
    const Party* party = g_Service_14D415040->methods->GetOpenInvite(g_Service_14D415040);
    if (!party)
    {
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_inviteType_1422D98B0);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_playlistName_1422D9B08);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_originatorName_1422E0DD8);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_originatorUID_1422D8FC8);
        PushInt(vm, 0);
        SQ_SetField_1410633B0(vm, g_numSlots_1422DCA78);
        PushInt(vm, 0);
        SQ_SetField_1410633B0(vm, g_numFreeSlots_1422D95A8);
        PushInt(vm, 0);
        SQ_SetField_1410633B0(vm, g_numClaimedSlots_1422D9890);
        PushFloat(vm, 0.f);
        SQ_SetField_1410633B0(vm, g_timeLeft_1422E07D8);
        PushBool(vm, false);
        SQ_SetField_1410633B0(vm, g_amIInThis_1422D9088);
        PushBool(vm, false);
        SQ_SetField_1410633B0(vm, g_amILeader_1422DBAD8);
        return 1;
    }
    SQ_PushString_141061A50(vm, party->type, -1);
    SQ_SetField_1410633B0(vm, g_inviteType_1422D98B0);
    SQ_PushString_141061A50(vm, party->playlist, -1);
    SQ_SetField_1410633B0(vm, g_playlistName_1422D9B08);
    char originator[24];
    if (*party->originatorName)
        Format_14047CBE0(originator, sizeof(originator), "%s", party->originatorName);
    else
        Format_14047CBE0(originator, sizeof(originator), "[...]");
    PushString(vm, originator);
    SQ_SetField_1410633B0(vm, g_originatorName_1422E0DD8);
    char uid[36];
    Format_14047CBE0(uid, sizeof(uid), "%llu", party->originatorUID);
    PushString(vm, uid);
    SQ_SetField_1410633B0(vm, g_originatorUID_1422D8FC8);
    SQ_PushInteger_141061C70(vm, party->slots);
    SQ_SetField_1410633B0(vm, g_numSlots_1422DCA78);
    SQ_PushInteger_141061C70(vm, party->slots - party->claimed);
    SQ_SetField_1410633B0(vm, g_numFreeSlots_1422D95A8);
    SQ_PushInteger_141061C70(vm, party->claimed);
    SQ_SetField_1410633B0(vm, g_numClaimedSlots_1422D9890);
    SQ_PushFloat_141061DA0(vm, float(party->expiry - Time_140466C00()));
    SQ_SetField_1410633B0(vm, g_timeLeft_1422E07D8);
    SQ_PushBool_141061CD0(vm, party->joined);
    SQ_SetField_1410633B0(vm, g_amIInThis_1422D9088);
    SQ_PushBool_141061CD0(vm, party->leader);
    SQ_SetField_1410633B0(vm, g_amILeader_1422DBAD8);

    SQ_NewArray_141062040(vm, 0);
    for (int i = 0; i < party->claimed; ++i)
    {
        SQ_NewStruct_141063280(vm, g_PartyMember_1422D9D38);
        SQ_PushString_141061A50(vm, party->members[i].name, -1);
        SQ_SetField_1410633B0(vm, g_name_1422DE788);
        char memberUID[64];
        Format_14047CBE0(memberUID, sizeof(memberUID), "%llu", party->members[i].uid);
        PushString(vm, memberUID);
        SQ_SetField_1410633B0(vm, g_uid_1422D8BB0);

        PushBool(vm, party->members[i].ready != 0);
        SQ_SetField_1410633B0(vm, g_ready_1422D8438);

        SQ_ArrayAppend_1410621F0(vm, -2);
    }
    SQ_SetField_1410633B0(vm, g_members_1422DBF98);
    return 1;
}
}

namespace CommunityScript
{
struct Settings
{
    int communityId;
    byte verified;
    char name[64];
    char clanTag[16];
    char motd[256];
    byte category;
    byte communityType;
    byte visibility;
    byte membershipType;
    byte micPolicy;
    char languages[3][64];
    char regions[5][64];
    int happyHourStart;
    int ownerCount;
    int adminCount;
    int memberCount;
    int wins;
    int losses;
    s64 kills;
    s64 deaths;
    int matches;
    s64 xp;
    byte gap[8];
    s64 creatorUID;
    char creatorName[0x25];
    byte invitesAllowed;
    byte chatAllowed;
    byte doneResolving;
    byte reserved[8];
    int onlineNow;
    byte tail[0xe4];
};
static_assert(offsetof(Settings, onlineNow) == 0x3d8, "Community status");

struct CommunityService
{
    struct Methods
    {
        void* reserved[0xd60 / sizeof(void*)];
        bool (*GetSettings)(CommunityService*, int, Settings*);
    }* methods;
};
extern "C"
{
    extern CommunityService* g_Community_14D415040;
    extern const char* g_Category_141720570[];
    extern const char* g_Type_1417205B0[];
    extern const char* g_Visibility_141720660[];
    extern const char* g_Membership_141720680[];
    extern const char* g_MicPolicy_141720640[];
    void ScriptError_1408DDB70(const char*, ...);
    extern int g_CommunitySettings_1422D9DC8;
    extern int g_communityId_1422D9930;
    extern int g_name_1422DE7C8;
    extern int g_clanTag_1422DABB8;
    extern int g_motd_1422DA0D8;
    extern int g_communityType_1422DF628;
    extern int g_visibility_1422DD600;
    extern int g_membershipType_1422DD858;
    extern int g_category_1422D99D0;
    extern int g_micPolicy_1422DCF68;
    extern int g_language1_1422E0DB8;
    extern int g_language2_1422DCC90;
    extern int g_language3_1422DB828;
    extern int g_region1_1422DDC38;
    extern int g_region2_1422E0AE8;
    extern int g_region3_1422E4018;
    extern int g_region4_1422D98F0;
    extern int g_region5_1422DE890;
    extern int g_happyHourStart_1422E2D78;
    extern int g_verified_1422DA648;
    extern int g_invitesAllowed_1422D9950;
    extern int g_chatAllowed_1422DBF78;
    extern int g_doneResolving_1422DEC68;
    extern int g_xp_1422DA310;
    extern int g_matches_1422D9990;
    extern int g_wins_1422DA1A8;
    extern int g_losses_1422D99B0;
    extern int g_ownerCount_1422D9970;
    extern int g_adminCount_1422D99F0;
    extern int g_memberCount_1422DD778;
    extern int g_onlineNow_1422D9910;
    extern int g_kills_1422DBBB8;
    extern int g_deaths_1422DA288;
    extern int g_creatorUID_1422D98D0;
    extern int g_creatorName_1422E2D58;
}

// @decomp va=0x14078e070 symbol=Global_VMCall_14078E070 status=cleaned name=GetCommunitySettings subsys=client_entities
extern "C" DECOMP_NOINLINE int Global_VMCall_14078E070(VM* vm)
{
    unsigned base;
    std::memcpy(&base, vm->pad + 0x54, sizeof(base));
    if (vm->top - base != 2)
    {
        ScriptError_1408DDB70("Function takes 1 parameter");
        return 0;
    }
    const Value& arg = vm->args[1];
    if (!(arg.type & 0x04000000))
        return 0;
    int id = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    if (id <= 0)
        return 0;
    Settings settings;
    if (!g_Community_14D415040->methods->GetSettings(g_Community_14D415040, id, &settings))
        return 0;

    SQ_NewStruct_141063280(vm, g_CommunitySettings_1422D9DC8);
    SQ_PushInteger_141061C70(vm, settings.communityId);
    SQ_SetField_1410633B0(vm, g_communityId_1422D9930);
    PushString(vm, settings.name);
    SQ_SetField_1410633B0(vm, g_name_1422DE7C8);
    PushString(vm, settings.clanTag);
    SQ_SetField_1410633B0(vm, g_clanTag_1422DABB8);
    PushString(vm, settings.motd);
    SQ_SetField_1410633B0(vm, g_motd_1422DA0D8);

    SQ_PushString_141061A50(vm, g_Type_1417205B0[settings.communityType], -1);
    SQ_SetField_1410633B0(vm, g_communityType_1422DF628);
    SQ_PushString_141061A50(vm, g_Visibility_141720660[settings.visibility], -1);
    SQ_SetField_1410633B0(vm, g_visibility_1422DD600);
    SQ_PushString_141061A50(vm, g_Membership_141720680[settings.membershipType], -1);
    SQ_SetField_1410633B0(vm, g_membershipType_1422DD858);
    SQ_PushString_141061A50(vm, g_Category_141720570[settings.category], -1);
    SQ_SetField_1410633B0(vm, g_category_1422D99D0);
    SQ_PushString_141061A50(vm, g_MicPolicy_141720640[settings.micPolicy], -1);
    SQ_SetField_1410633B0(vm, g_micPolicy_1422DCF68);
    SQ_PushString_141061A50(vm, settings.languages[0], -1);
    SQ_SetField_1410633B0(vm, g_language1_1422E0DB8);
    SQ_PushString_141061A50(vm, settings.languages[1], -1);
    SQ_SetField_1410633B0(vm, g_language2_1422DCC90);
    SQ_PushString_141061A50(vm, settings.languages[2], -1);
    SQ_SetField_1410633B0(vm, g_language3_1422DB828);
    SQ_PushString_141061A50(vm, settings.regions[0], -1);
    SQ_SetField_1410633B0(vm, g_region1_1422DDC38);
    SQ_PushString_141061A50(vm, settings.regions[1], -1);
    SQ_SetField_1410633B0(vm, g_region2_1422E0AE8);
    SQ_PushString_141061A50(vm, settings.regions[2], -1);
    SQ_SetField_1410633B0(vm, g_region3_1422E4018);
    SQ_PushString_141061A50(vm, settings.regions[3], -1);
    SQ_SetField_1410633B0(vm, g_region4_1422D98F0);
    SQ_PushString_141061A50(vm, settings.regions[4], -1);
    SQ_SetField_1410633B0(vm, g_region5_1422DE890);

    SQ_PushInteger_141061C70(vm, settings.happyHourStart);
    SQ_SetField_1410633B0(vm, g_happyHourStart_1422E2D78);
    SQ_PushInteger_141061C70(vm, settings.verified);
    SQ_SetField_1410633B0(vm, g_verified_1422DA648);
    SQ_PushInteger_141061C70(vm, settings.invitesAllowed);
    SQ_SetField_1410633B0(vm, g_invitesAllowed_1422D9950);
    SQ_PushInteger_141061C70(vm, settings.chatAllowed);
    SQ_SetField_1410633B0(vm, g_chatAllowed_1422DBF78);
    SQ_PushInteger_141061C70(vm, settings.doneResolving);
    SQ_SetField_1410633B0(vm, g_doneResolving_1422DEC68);

    char xpText[64];
    Format_14047CBE0(xpText, sizeof(xpText), "%lld", settings.xp);
    PushString(vm, xpText);
    SQ_SetField_1410633B0(vm, g_xp_1422DA310);
    SQ_PushInteger_141061C70(vm, settings.matches);
    SQ_SetField_1410633B0(vm, g_matches_1422D9990);
    SQ_PushInteger_141061C70(vm, settings.wins);
    SQ_SetField_1410633B0(vm, g_wins_1422DA1A8);
    SQ_PushInteger_141061C70(vm, settings.losses);
    SQ_SetField_1410633B0(vm, g_losses_1422D99B0);
    SQ_PushInteger_141061C70(vm, settings.ownerCount);
    SQ_SetField_1410633B0(vm, g_ownerCount_1422D9970);
    SQ_PushInteger_141061C70(vm, settings.adminCount);
    SQ_SetField_1410633B0(vm, g_adminCount_1422D99F0);
    SQ_PushInteger_141061C70(vm, settings.memberCount);
    SQ_SetField_1410633B0(vm, g_memberCount_1422DD778);
    SQ_PushInteger_141061C70(vm, settings.onlineNow);
    SQ_SetField_1410633B0(vm, g_onlineNow_1422D9910);

    char killsText[64];
    Format_14047CBE0(killsText, sizeof(killsText), "%lld", settings.kills);
    PushString(vm, killsText);
    SQ_SetField_1410633B0(vm, g_kills_1422DBBB8);
    char deathsText[64];
    Format_14047CBE0(deathsText, sizeof(deathsText), "%lld", settings.deaths);
    PushString(vm, deathsText);
    SQ_SetField_1410633B0(vm, g_deaths_1422DA288);

    char creatorUIDText[64];
    Format_14047CBE0(creatorUIDText, sizeof(creatorUIDText), "%lld", settings.creatorUID);
    PushString(vm, creatorUIDText);
    SQ_SetField_1410633B0(vm, g_creatorUID_1422D98D0);
    PushString(vm, settings.creatorName);
    SQ_SetField_1410633B0(vm, g_creatorName_1422E2D58);
    return 1;
}
}

namespace CommunityScript
{
struct InboxMessage
{
    byte reserved;
    byte deleting;
    int messageId;
    int messageType;
    char dateSent[32];
    byte senderHardware;
    byte deletable;
    byte reportable;
    byte doneResolving;
    byte gap[8];
    char senderUID[36];
    char senderName[24];
    int communityID;
    char communityName[64];
    char messageText[2048];
    char actionLabel[64];
    char actionURL[1024];
    byte tail[8];
};
static_assert(sizeof(InboxMessage) == 0xd00, "Inbox message record");

struct InboxService
{
    struct Methods
    {
        void* reserved[0xd88 / sizeof(void*)];
        const char* (*HardwareName)(InboxService*, byte);
        bool (*GetMessage)(InboxService*, int, int, InboxMessage*);
    }* methods;
};
extern "C"
{
    extern InboxService* g_Inbox_14D415040;
    extern const char* g_MessageTypes_141319EC8[];
    extern int g_InboxMessage_1422DD398;
    extern int g_messageId_1422DD368;
    extern int g_deletable_1422E3260;
    extern int g_doneResolving_1422DEC88;
    extern int g_deleting_1422DD2C8;
    extern int g_reportable_1422DD308;
    extern int g_messageType_1422DF848;
    extern int g_dateSent_1422DD3B8;
    extern int g_senderUID_1422E2A18;
    extern int g_senderName_1422DD328;
    extern int g_senderHardware_1422DD3F8;
    extern int g_communityID_1422DD348;
    extern int g_communityName_1422DD2E8;
    extern int g_messageText_1422DD438;
    extern int g_actionLabel_1422DD418;
    extern int g_actionURL_1422DD3D8;
}

// @decomp va=0x140790960 symbol=GetInboxMessage_140790960 status=cleaned name=GetInboxMessage subsys=client_entities
extern "C" DECOMP_NOINLINE int GetInboxMessage_140790960(int inbox, int index, VM* vm)
{
    SQ_NewStruct_141063280(vm, g_InboxMessage_1422DD398);
    InboxMessage msg;
    if (!g_Inbox_14D415040->methods->GetMessage(g_Inbox_14D415040, inbox, index, &msg))
    {
        PushInt(vm, -1);
        SQ_SetField_1410633B0(vm, g_messageId_1422DD368);
        PushInt(vm, 0);
        SQ_SetField_1410633B0(vm, g_deletable_1422E3260);
        PushInt(vm, 1);
        SQ_SetField_1410633B0(vm, g_doneResolving_1422DEC88);
        PushInt(vm, 0);
        SQ_SetField_1410633B0(vm, g_deleting_1422DD2C8);
        PushInt(vm, 0);
        SQ_SetField_1410633B0(vm, g_reportable_1422DD308);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_messageType_1422DF848);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_dateSent_1422DD3B8);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_senderUID_1422E2A18);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_senderName_1422DD328);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_senderHardware_1422DD3F8);
        PushInt(vm, -1);
        SQ_SetField_1410633B0(vm, g_communityID_1422DD348);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_communityName_1422DD2E8);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_messageText_1422DD438);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_actionLabel_1422DD418);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_actionURL_1422DD3D8);
        return 1;
    }

    SQ_PushInteger_141061C70(vm, msg.messageId);
    SQ_SetField_1410633B0(vm, g_messageId_1422DD368);
    SQ_PushInteger_141061C70(vm, msg.deletable);
    SQ_SetField_1410633B0(vm, g_deletable_1422E3260);
    SQ_PushInteger_141061C70(vm, msg.deleting);
    SQ_SetField_1410633B0(vm, g_deleting_1422DD2C8);
    SQ_PushInteger_141061C70(vm, msg.reportable);
    SQ_SetField_1410633B0(vm, g_reportable_1422DD308);
    SQ_PushInteger_141061C70(vm, msg.doneResolving);
    SQ_SetField_1410633B0(vm, g_doneResolving_1422DEC88);
    SQ_PushString_141061A50(vm, g_MessageTypes_141319EC8[msg.messageType], -1);
    SQ_SetField_1410633B0(vm, g_messageType_1422DF848);
    PushString(vm, msg.dateSent);
    SQ_SetField_1410633B0(vm, g_dateSent_1422DD3B8);
    PushString(vm, msg.senderUID);
    SQ_SetField_1410633B0(vm, g_senderUID_1422E2A18);
    PushString(vm, msg.senderName);
    SQ_SetField_1410633B0(vm, g_senderName_1422DD328);
    SQ_PushString_141061A50(vm, g_Inbox_14D415040->methods->HardwareName(g_Inbox_14D415040, msg.senderHardware), -1);
    SQ_SetField_1410633B0(vm, g_senderHardware_1422DD3F8);
    SQ_PushInteger_141061C70(vm, msg.communityID);
    SQ_SetField_1410633B0(vm, g_communityID_1422DD348);
    PushString(vm, msg.communityName);
    SQ_SetField_1410633B0(vm, g_communityName_1422DD2E8);
    PushString(vm, msg.messageText);
    SQ_SetField_1410633B0(vm, g_messageText_1422DD438);
    PushString(vm, msg.actionLabel);
    SQ_SetField_1410633B0(vm, g_actionLabel_1422DD418);
    SQ_PushString_141061A50(vm, msg.actionURL, -1);
    SQ_SetField_1410633B0(vm, g_actionURL_1422DD3D8);
    return 1;
}
}

namespace CommunityScript
{
struct MainMenuPromos
{
    int protocol;
    int version;
    char promoRpak[260];
    char miniPromoRpak[260];
    char layout[1];
};

struct PromoService
{
    struct Methods
    {
        void* reserved[0xe70 / sizeof(void*)];
        const MainMenuPromos* (*GetPromos)(PromoService*);
    }* methods;
};
extern "C"
{
    extern PromoService* g_Promos_14D415040;
    extern int g_MainMenuPromos_1422E18E8;
    extern int g_prot_1422E1898;
    extern int g_version_1422E1878;
    extern int g_layout_1422E1858;
    extern int g_promoRpak_1422E18B8;
    extern int g_miniPromoRpak_1422E1838;
}

// @decomp va=0x14078c120 symbol=Global_VMCall_14078C120 status=cleaned name=GetMainMenuPromos subsys=client_entities
extern "C" DECOMP_NOINLINE int Global_VMCall_14078C120(VM* vm)
{
    SQ_NewStruct_141063280(vm, g_MainMenuPromos_1422E18E8);
    const MainMenuPromos* promos = g_Promos_14D415040->methods->GetPromos(g_Promos_14D415040);
    if (!promos)
    {
        PushInt(vm, 0);
        SQ_SetField_1410633B0(vm, g_prot_1422E1898);
        PushInt(vm, 0);
        SQ_SetField_1410633B0(vm, g_version_1422E1878);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_layout_1422E1858);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_promoRpak_1422E18B8);
        PushString(vm, "");
        SQ_SetField_1410633B0(vm, g_miniPromoRpak_1422E1838);
        return 1;
    }
    SQ_PushInteger_141061C70(vm, promos->protocol);
    SQ_SetField_1410633B0(vm, g_prot_1422E1898);
    SQ_PushInteger_141061C70(vm, promos->version);
    SQ_SetField_1410633B0(vm, g_version_1422E1878);
    SQ_PushString_141061A50(vm, promos->layout, -1);
    SQ_SetField_1410633B0(vm, g_layout_1422E1858);
    SQ_PushString_141061A50(vm, promos->promoRpak, -1);
    SQ_SetField_1410633B0(vm, g_promoRpak_1422E18B8);
    SQ_PushString_141061A50(vm, promos->miniPromoRpak, -1);
    SQ_SetField_1410633B0(vm, g_miniPromoRpak_1422E1838);
    return 1;
}
}
