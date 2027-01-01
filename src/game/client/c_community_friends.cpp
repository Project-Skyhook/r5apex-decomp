#include "tier0/pointer_bits.h"
#include "tier1/utlvector.h"
#include "vscript/script_numeric.h"

namespace CommunityScript
{
using namespace ScriptNumeric;

extern "C"
{
    void SQ_NewStruct_141063280(VM*, int);
    void SQ_SetField_1410633B0(VM*, int);
    void SQ_PushString_141061A50(VM*, const char*, int);
    void SQ_NewArray_141062040(VM*, int);
    void SQ_ArrayAppend_1410621F0(VM*, int);
}

struct FlagSlot
{
    u32 type;
    u32 pad;
    union { RefCounted* object; int integer; };
};
static_assert(sizeof(FlagSlot) == sizeof(Value), "Flag VM slot");

static FORCEINLINE void PushFlag(VM* vm, const FlagSlot& encoded)
{
    Value value;
    std::memcpy(&value, &encoded, sizeof(value));
    PushValue(vm, value);
}

static FORCEINLINE void PushInt(VM* vm, int n, FlagSlot& raw)
{
    raw.type = 0x05000002;
    raw.pad = 0;
    raw.object = nullptr;
    raw.integer = n;
    PushFlag(vm, raw);
}

struct FriendText
{
    const char* data;
    byte storage[16];
    size_t length;

    const char* Get() const
    {
        const char* text = "";
        if (length)
            text = data;
        return text;
    }
};

static_assert(sizeof(FriendText) == 32, "Friend text stride");

using TextList = CUtlVector<FriendText>;
using FlagList = CUtlVector<byte>;

static FORCEINLINE const char* ReadFriendText(const TextList& list, int index)
{
    return PointerOps::ThroughSimd(list.Base())[index].Get();
}

struct FriendsService
{
    struct Methods
    {
        void* reserved[0xD08 / 8];
        bool (*GetFriends)(FriendsService*, TextList*, TextList*, TextList*);
        bool (*GetFriendsWithPresence)(FriendsService*, TextList*, TextList*, TextList*,
                                      FlagList*, FlagList*, TextList*, FlagList*);
    }* methods;
};

extern "C"
{
    extern FriendsService* g_FriendsService_14D415040;
    void ClearTexts_1401E2E60(TextList*);
    extern int g_CommunityFriendsWithPresence_1422D9D08;
    extern int g_isValid_1422D92A8;
    extern int g_CommunityFriendsData_1422D9CD8;
    extern int g_id_1422DC450;
    extern int g_hardware_1422DB9D8;
    extern int g_name_1422DE768;
    extern int g_presence_1422DD838;
    extern int g_online_1422D9448;
    extern int g_ingame_1422D91E8;
    extern int g_away_1422DC5A8;
    extern int g_friends_1422E1138;
}

template<typename T>
static FORCEINLINE void InitList(CUtlVector<T>& list)
{
    list.m_Memory.m_pMemory = nullptr;
    list.m_Memory.m_nAllocationCount = 0;
    list.m_Memory.m_nGrowSize = 0;
    list.m_Size = 0;
}

// The vector releases its elements and storage before the backing memory
// is torn down. Purge clears the pointer so the final pass is safe.
static FORCEINLINE void DestroyList(TextList& list)
{
    ClearTexts_1401E2E60(&list);
    list.m_Memory.Purge();
    list.m_Memory.Purge();
}

static FORCEINLINE void DestroyList(FlagList& list)
{
    list.Purge();
    list.m_Memory.Purge();
}

// @decomp va=0x14078a5a0 symbol=GetFriendsWithPresence_14078A5A0 status=cleaned name=GetFriendsWithPresence subsys=client_entities
extern "C" int GetFriendsWithPresence_14078A5A0(VM* vm)
{
    TextList names, presence, ids, hardware;
    FlagList online, ingame, away;
    InitList(names);
    InitList(presence);
    InitList(ids);
    InitList(hardware);
    InitList(online);
    InitList(ingame);
    InitList(away);
    FriendsService* service = g_FriendsService_14D415040;
    FlagSlot onlineFlag, ingameFlag, awayFlag;
    bool valid = service->methods->GetFriendsWithPresence(service, &names, &ids, &hardware,
                                                          &online, &ingame, &presence, &away);
    SQ_NewStruct_141063280(vm, g_CommunityFriendsWithPresence_1422D9D08);
    PushInt(vm, valid, onlineFlag);
    SQ_SetField_1410633B0(vm, g_isValid_1422D92A8);
    SQ_NewArray_141062040(vm, 0);
    // A successful query supplies one entry in each list per friend ID.
    if (valid)
    {
        for (int i = 0; i < ids.Count(); ++i)
        {
            SQ_NewStruct_141063280(vm, g_CommunityFriendsData_1422D9CD8);
            SQ_PushString_141061A50(vm, ReadFriendText(ids, i), -1);
            SQ_SetField_1410633B0(vm, g_id_1422DC450);
            SQ_PushString_141061A50(vm, ReadFriendText(hardware, i), -1);
            SQ_SetField_1410633B0(vm, g_hardware_1422DB9D8);
            SQ_PushString_141061A50(vm, ReadFriendText(names, i), -1);
            SQ_SetField_1410633B0(vm, g_name_1422DE768);
            SQ_PushString_141061A50(vm, ReadFriendText(presence, i), -1);
            SQ_SetField_1410633B0(vm, g_presence_1422DD838);
            bool onlineNow = online[i] != 0;
            onlineFlag.type = 0x01000008;
            onlineFlag.pad = 0;
            onlineFlag.object = nullptr;
            onlineFlag.integer = onlineNow;
            PushFlag(vm, onlineFlag);
            SQ_SetField_1410633B0(vm, g_online_1422D9448);
            bool ingameNow = ingame[i] != 0;
            ingameFlag.type = 0x01000008;
            ingameFlag.pad = 0;
            ingameFlag.object = nullptr;
            ingameFlag.integer = ingameNow;
            PushFlag(vm, ingameFlag);
            SQ_SetField_1410633B0(vm, g_ingame_1422D91E8);
            bool awayNow = away[i] != 0;
            awayFlag.type = 0x01000008;
            awayFlag.pad = 0;
            awayFlag.object = nullptr;
            awayFlag.integer = awayNow;
            PushFlag(vm, awayFlag);
            SQ_SetField_1410633B0(vm, g_away_1422DC5A8);
            SQ_ArrayAppend_1410621F0(vm, -2);
        }
    }
    SQ_SetField_1410633B0(vm, g_friends_1422E1138);
    DestroyList(away);
    DestroyList(ingame);
    DestroyList(online);
    DestroyList(hardware);
    DestroyList(ids);
    DestroyList(presence);
    DestroyList(names);
    return 1;
}
}
