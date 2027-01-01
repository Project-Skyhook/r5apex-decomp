#include "vscript/script_numeric.h"

namespace CommunityScript
{
using namespace ScriptNumeric;

struct String : RefCounted
{
    byte pad[0x18];
    SharedState* owner;
};

extern "C"
{
    String* SQString_Create_140B34C60(void*, const char*, int);
    int Format_14047CBE0(char*, size_t, const char*, ...);
    void SQ_NewStruct_141063280(VM*, int);
    void SQ_SetField_1410633B0(VM*, int);
    void SQ_PushString_141061A50(VM*, const char*, int);
    void SQ_PushInteger_141061C70(VM*, int);
    void SQ_NewArray_141062040(VM*, int);
    void SQ_ArrayAppend_1410621F0(VM*, int);
}

struct TransferSlot
{
    u32 type;
    u32 pad;
    union { RefCounted* object; int integer; float number; };
};
static_assert(sizeof(TransferSlot) == sizeof(Value), "VM transfer slot");

template <bool AssignTag = true>
static FORCEINLINE void PushString(VM* vm, const char* text, TransferSlot& raw)
{
    SharedState* shared = vm->shared;
    void* table;
    std::memcpy(&table, shared->pad + 0x4048, sizeof(table));
    String* str = SQString_Create_140B34C60(table, text, -1);
    if (AssignTag)
    {
        raw.type = 0x08000010;
        raw.pad = 0;
    }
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

static FORCEINLINE void PushInt(VM* vm, int n, TransferSlot& raw)
{
    raw.type = 0x05000002;
    raw.pad = 0;
    raw.object = nullptr;
    raw.integer = n;
    Value value;
    std::memcpy(&value, &raw, sizeof(value));
    PushValue(vm, value);
}

template <bool AssignTag = true>
static FORCEINLINE void PushBool(VM* vm, bool b, TransferSlot& raw)
{
    if (AssignTag)
    {
        raw.type = 0x01000008;
        raw.pad = 0;
    }
    raw.object = nullptr;
    raw.integer = b;
    Value value;
    std::memcpy(&value, &raw, sizeof(value));
    PushValue(vm, value);
}

static FORCEINLINE void PushFloat(VM* vm, float f, TransferSlot& raw)
{
    raw.type = 0x05000004;
    raw.pad = 0;
    raw.object = nullptr;
    raw.number = f;
    Value value;
    std::memcpy(&value, &raw, sizeof(value));
    PushValue(vm, value);
}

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
    extern int g_Party_1422E3F78;
    extern int g_partyType_1422E3E88;
    extern int g_playlistName_1422E3F28;
    extern int g_originatorName_1422E3EC8;
    extern int g_originatorUID_1422E3F48;
    extern int g_numSlots_1422E3EA8;
    extern int g_numFreeSlots_1422E3FF8;
    extern int g_numClaimedSlots_1422E3F98;
    extern int g_timeLeft_1422E3E68;
    extern int g_amIInThis_1422E3FD8;
    extern int g_amILeader_1422E3FB8;
    extern int g_searching_1422E3F08;
    extern int g_members_1422E3EE8;
    extern int g_PartyMember_1422D9D38;
    extern int g_name_1422DE788;
    extern int g_uid_1422D8BB0;
    extern int g_hardware_1422DB9F8;
    extern int g_ready_1422D8438;
    extern int g_present_1422D8938;
}

struct PartyPeer
{
    byte reserved[8];
    int status;
    byte pad[0x60];
    byte hardware;
    byte pad2[0x33];
    u64 uid;
};
extern "C"
{
    extern const char* g_Hardware_14131A2A0[];
    extern void* g_NetRelayLock_14C063640;
    extern int g_PeerCount_14C18A008;
    extern PartyPeer* g_Peers_14C18A018[];
    __declspec(dllimport) void AcquireSRWLockExclusive(void*);
    __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
}

static FORCEINLINE bool IsPresent(u64 uid, byte hardware)
{
    AcquireSRWLockExclusive(&g_NetRelayLock_14C063640);
    for (int i = 0; i < g_PeerCount_14C18A008; ++i)
    {
        PartyPeer* peer = g_Peers_14C18A018[i];
        if (peer->uid == uid && peer->hardware == hardware)
        {
            int status = peer->status;
            ReleaseSRWLockExclusive(&g_NetRelayLock_14C063640);
            return status == 0;
        }
    }
    ReleaseSRWLockExclusive(&g_NetRelayLock_14C063640);
    return false;
}

// @decomp va=0x14078b680 symbol=Global_VMCall_14078B680 status=cleaned name=GetParty subsys=client_entities
extern "C" DECOMP_NOINLINE int Global_VMCall_14078B680(VM* vm)
{
    TransferSlot scratch[3];
    SQ_NewStruct_141063280(vm, g_Party_1422E3F78);
    const Party* party = g_Service_14D415040->methods->GetParty(g_Service_14D415040);
    if (!party)
    {
        PushString(vm, "", scratch[1]);
        SQ_SetField_1410633B0(vm, g_partyType_1422E3E88);
        PushString(vm, "", scratch[1]);
        SQ_SetField_1410633B0(vm, g_playlistName_1422E3F28);
        PushString(vm, "", scratch[1]);
        SQ_SetField_1410633B0(vm, g_originatorName_1422E3EC8);
        PushString(vm, "", scratch[1]);
        SQ_SetField_1410633B0(vm, g_originatorUID_1422E3F48);
        PushInt(vm, 0, scratch[0]);
        SQ_SetField_1410633B0(vm, g_numSlots_1422E3EA8);
        PushInt(vm, 0, scratch[0]);
        SQ_SetField_1410633B0(vm, g_numFreeSlots_1422E3FF8);
        PushInt(vm, 0, scratch[0]);
        SQ_SetField_1410633B0(vm, g_numClaimedSlots_1422E3F98);
        PushFloat(vm, 0.f, scratch[0]);
        SQ_SetField_1410633B0(vm, g_timeLeft_1422E3E68);
        PushBool(vm, false, scratch[0]);
        SQ_SetField_1410633B0(vm, g_amIInThis_1422E3FD8);
        PushBool(vm, false, scratch[0]);
        SQ_SetField_1410633B0(vm, g_amILeader_1422E3FB8);
        PushBool(vm, false, scratch[0]);
        SQ_SetField_1410633B0(vm, g_searching_1422E3F08);
        SQ_NewArray_141062040(vm, 0);
        SQ_SetField_1410633B0(vm, g_members_1422E3EE8);
        return 1;
    }
    SQ_PushString_141061A50(vm, party->type, -1);
    SQ_SetField_1410633B0(vm, g_partyType_1422E3E88);
    SQ_PushString_141061A50(vm, party->playlist, -1);
    SQ_SetField_1410633B0(vm, g_playlistName_1422E3F28);
    char originator[24];
    if (*party->originatorName)
        Format_14047CBE0(originator, sizeof(originator), "%s", party->originatorName);
    else
        Format_14047CBE0(originator, sizeof(originator), "[...]");
    PushString(vm, originator, scratch[1]);
    SQ_SetField_1410633B0(vm, g_originatorName_1422E3EC8);
    char uid[36];
    Format_14047CBE0(uid, sizeof(uid), "%llu", party->originatorUID);
    PushString(vm, uid, scratch[1]);
    SQ_SetField_1410633B0(vm, g_originatorUID_1422E3F48);
    SQ_PushInteger_141061C70(vm, party->slots);
    SQ_SetField_1410633B0(vm, g_numSlots_1422E3EA8);
    SQ_PushInteger_141061C70(vm, party->slots - party->claimed);
    SQ_SetField_1410633B0(vm, g_numFreeSlots_1422E3FF8);
    SQ_PushInteger_141061C70(vm, party->claimed);
    SQ_SetField_1410633B0(vm, g_numClaimedSlots_1422E3F98);
    SQ_PushFloat_141061DA0(vm, float(party->expiry - Time_140466C00()));
    SQ_SetField_1410633B0(vm, g_timeLeft_1422E3E68);
    SQ_PushBool_141061CD0(vm, party->joined);
    SQ_SetField_1410633B0(vm, g_amIInThis_1422E3FD8);
    SQ_PushBool_141061CD0(vm, party->leader);
    SQ_SetField_1410633B0(vm, g_amILeader_1422E3FB8);
    SQ_PushBool_141061CD0(vm, party->searching);
    SQ_SetField_1410633B0(vm, g_searching_1422E3F08);
    SQ_NewArray_141062040(vm, 0);
    int i = 0;
    if (party->claimed > 0)
    {
        // Only the payload changes between party members.
        scratch[2].type = 0x08000010;
        scratch[2].pad = 0;
        scratch[0].type = 0x01000008;
        scratch[0].pad = 0;
        scratch[1].type = 0x01000008;
        scratch[1].pad = 0;
        do
        {
            SQ_NewStruct_141063280(vm, g_PartyMember_1422D9D38);
            SQ_PushString_141061A50(vm, party->members[i].name, -1);
            SQ_SetField_1410633B0(vm, g_name_1422DE788);
            char memberUID[64];
            Format_14047CBE0(memberUID, sizeof(memberUID), "%llu", party->members[i].uid);
            PushString<false>(vm, memberUID, scratch[2]);
            SQ_SetField_1410633B0(vm, g_uid_1422D8BB0);
            SQ_PushString_141061A50(vm, g_Hardware_14131A2A0[party->members[i].hardware], -1);
            SQ_SetField_1410633B0(vm, g_hardware_1422DB9F8);
            PushBool<false>(vm, party->members[i].ready != 0, scratch[0]);
            SQ_SetField_1410633B0(vm, g_ready_1422D8438);
            u64 uid = party->members[i].uid;
            PushBool<false>(vm, IsPresent(uid, party->members[i].hardware), scratch[1]);
            SQ_SetField_1410633B0(vm, g_present_1422D8938);
            SQ_ArrayAppend_1410621F0(vm, -2);
        } while (++i < party->claimed);
    }
    SQ_SetField_1410633B0(vm, g_members_1422E3EE8);
    return 1;
}
}
