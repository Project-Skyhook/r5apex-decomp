#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Value
{
    const char* key;
    unsigned type;
    union { s64 number; double real; const Value* children; const char* text; };
    const Value* next;
};
struct Community
{
    int id;
    bool active;
    char name[64], tag[16], motd[256];
    byte pad[3];
    byte open;
    byte reserved[0x3c4 - 0x159];
    float start, end;
    bool inHappyHour, invites, chat;
    float xpRate;
    unsigned short port;
    int population;
    char room[64], host[128];
    byte tail[0x1c];
};
static_assert(sizeof(Community) == 0x4b8, "Community size");
struct Lock { void* value; };

struct GroupStore { Community* current; Community groups[1]; };
extern "C" GroupStore g_Store_141845ED8;
extern "C" int g_Count_141845ED4;
extern "C" bool g_Changed_141845E61;
extern "C" const char* g_Open_14171A580[];
extern "C" Lock g_Lock_14C063640;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(Lock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(Lock*);
extern "C" double Time_140466C00();
extern "C" void LocalizeText_14031E900(const char*, char*, int);
extern "C" int Compare_1411BE9F4(const char*, const char*);
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE const Value* Find(const Value* entry, const char* key)
{
    while (entry)
    {
        if (!Compare_1411BE9F4(entry->key, key))
            return (const Value*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)entry));
        entry = entry->next;
    }
    return nullptr;
}

static FORCEINLINE bool ReadInt(const Value* values, const char* key, int* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64))
    {
        *out = static_cast<int>(v->number);
        return true;
    }
    *out = 0;
    return false;
}

template<typename Result = bool, size_t N>
static FORCEINLINE Result ReadText(const Value* values, const char* key, char (&out)[N])
{
    const Value* v = Find(values, key);
    if (v && v->type == 2)
    {
        Strncpy_1411BD6D0(out, v->text, N);
        out[N - 1] = 0;
        return true;
    }
    memset(out, 0, N);
    return false;
}

template<typename Number>
static FORCEINLINE const Value* ReadNumber(const Value* entry, const char* key, Number& result)
{
    while (entry)
    {
        if (!Compare_1411BE9F4(entry->key, key))
        {
            if (_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)entry)))
                result = static_cast<Number>(entry->number);
            break;
        }
        entry = entry->next;
        if (!entry)
            return nullptr;
    }
    return entry;
}

static FORCEINLINE Community* GetGroup(int id)
{
    for (int i = 0; i < g_Count_141845ED4; ++i)
        if (g_Store_141845ED8.groups[i].id == id)
            return &g_Store_141845ED8.groups[i];
    return nullptr;
}
}

// @decomp va=0x140321580 symbol=ReadCommunities_140321580 status=cleaned name=ReadCommunities subsys=network
extern "C" DECOMP_NOINLINE void ReadCommunities_140321580(const Value* root)
{
    AcquireSRWLockExclusive(&g_Lock_14C063640);
    int partial;
    ReadInt(root->children, "partial", &partial);
    unsigned count = 0;
    for (const Value* entry = root->children; entry && count < 1; entry = entry->next)
    {
        if (entry->type != 8)
            continue;
        const Value* values = entry->children;
        int id;
        if (!ReadInt(values, "id", &id))
            continue;
        Community* group = nullptr;
        if (partial)
        {
            group = GetGroup(id);
            if (!group)
            {
                g_Count_141845ED4 = g_Count_141845ED4 < 0 ? g_Count_141845ED4 : 0;
                group = &g_Store_141845ED8.groups[g_Count_141845ED4];
                memset(group, 0, sizeof(*group));
                _ReadWriteBarrier();
                ++g_Count_141845ED4;
            }
        }
        if (!group)
        {
            group = &g_Store_141845ED8.groups[count];
            memset(group, 0, sizeof(*group));
        }
        group->id = id;
        char* name = group->name;
        Strncpy_1411BD6D0(name, entry->key, sizeof(group->name));
        name[63] = 0;
        bool valid = ReadText(values, "motd", group->motd);
        valid &= ReadText(values, "clantag", group->tag);
        valid &= ReadText(values, "host", group->host);
        int room = ReadText<int>(values, "room", group->room);
        valid = room & valid;
        char open[32];
        if (!ReadText(values, "open", open))
            valid = false;
        int mode = 0;
        u64 idx = 0;
        while (*g_Open_14171A580[idx])
        {
            if (!strcmp(g_Open_14171A580[idx], open))
                break;
            ++mode;
            ++idx;
        }
        group->open = (byte)mode;
        const Value* port = ReadNumber(values, "port", group->port);
        const Value* pop = ReadNumber(values, "pop", group->population);
        if (const Value* start = Find(values, "nextHappyHour"))
        {
            group->start = (float)(Time_140466C00() + start->number);
            group->inHappyHour = start->number < 0;
        }
        if (const Value* end = Find(values, "nextHappyHourEnd"))
            group->end = (float)(Time_140466C00() + end->number);
        if (const Value* rate = Find(values, "xpRate"))
            group->xpRate = (float)rate->real;
        if (const Value* invites = Find(values, "invitesAllowed"))
            group->invites = invites->number > 0;
        if (const Value* chat = Find(values, "chatAllowed"))
            group->chat = chat->number > 0;

        if (valid && port && pop)
        {
            if (*name == '#')
                LocalizeText_14031E900(name, name, sizeof(group->name));
            if (*group->motd == '#')
                LocalizeText_14031E900(group->motd, group->motd, sizeof(group->motd));
            ++count;
        }
        else
        {
            group->id = 0;
            Community* current = static_cast<Community* volatile&>(g_Store_141845ED8.current);
            if (group == current)
                current = nullptr;
            g_Store_141845ED8.current = current;
        }
    }
    if (!partial)
        g_Count_141845ED4 = count;
    g_Changed_141845E61 = true;
    ReleaseSRWLockExclusive(&g_Lock_14C063640);
}
