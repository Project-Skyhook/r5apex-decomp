// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <xmmintrin.h>

// --- Merged from sr6_trigger_wind_spawn.cpp ---
namespace src_m0 {
struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;       // 0x10
    u8 pad_14[0x44 - 0x14];
    float m_flIntervalPerTick; // 0x44
};

struct ConVar
{
    u8 pad_00[27 * 4];
    s32 m_nValue;
};

extern "C" void WindThink_140E30920();
extern "C" const char g_EmptyString_141324120[];
extern "C" ConVar* g_pConVar_1427BC0E8;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;

extern "C" void Sub_140B59DB0(void* ent, s32 flags);
extern "C" s32 GetContextIndex_140B5CCB0(void* ent, const char* name);
extern "C" s32 RegisterThinkContext_140B5CD50(void* ent, const char* name);
extern "C" void SetNextThinkUpdate_140B5D0B0(void* ent, bool hasThink);
extern "C" void SetModel_140B61AB0(void* ent, const char* modelName);
extern "C" void CCollisionProperty_SetSolid_140B72690(void* colProp, s32 solid);
extern "C" void CCollisionProperty_SetSolidFlags_140B72A90(void* colProp, u32 flags);
extern "C" void CBaseEntity_SetMoveType_140CFA4A0(void* ent, s32 moveType, s32 moveCollide);

// @decomp va=0x140e30480 symbol=CTriggerWind_vfunc_23_140E30480 status=cleaned name=CTriggerWind::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerWind_vfunc_23_140E30480(u8* self)
{
    u8* pFlag = self + 2888;
    *pFlag = 1;
    *reinterpret_cast<s32*>(self + 2864) = static_cast<s32>(*reinterpret_cast<float*>(self + 1380));

    using VoidFn = void (*)(u8*);
    using ArgFn = void (*)(u8*, s32);

    (*reinterpret_cast<VoidFn**>(self))[192 / 8](self);
    CCollisionProperty_SetSolid_140B72690(self + 808, 6);
    CCollisionProperty_SetSolidFlags_140B72A90(self + 808, *reinterpret_cast<u32*>(self + 848) | 4u);
    CBaseEntity_SetMoveType_140CFA4A0(self, 0, 0);

    const char* modelName = g_EmptyString_141324120;
    if (*reinterpret_cast<const char**>(self + 104))
        modelName = *reinterpret_cast<const char**>(self + 104);
    SetModel_140B61AB0(self, modelName);

    if (!g_pConVar_1427BC0E8->m_nValue)
        Sub_140B59DB0(self, 32);

    (*reinterpret_cast<ArgFn**>(self))[1384 / 8](self, 0);

    *reinterpret_cast<s32*>(self + 2856) = *reinterpret_cast<s32*>(self + 2848);
    *reinterpret_cast<s32*>(self + 2872) = *reinterpret_cast<s32*>(self + 2864);

    CGlobalVarsBase* globals = gpGlobals_14D4EC368;
    float thinkTime = globals->m_flCurTime;
    s32 idx = GetContextIndex_140B5CCB0(self, "WindThinkContext");
    if (idx == -1)
    {
        idx = RegisterThinkContext_140B5CD50(self, "WindThinkContext");
        globals = gpGlobals_14D4EC368;
    }

    s64 offset = 32LL * idx;
    *reinterpret_cast<void**>(*reinterpret_cast<u8**>(self + 152) + offset) = reinterpret_cast<void*>(&WindThink_140E30920);
    if (thinkTime != 0.0f)
    {
        s32 tick;
        if (thinkTime == -1.0f)
            tick = -1;
        else
            tick = static_cast<s32>((thinkTime / globals->m_flIntervalPerTick) + 0.5f);
        *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(self + 152) + offset + 24) = tick;
        SetNextThinkUpdate_140B5D0B0(self, tick != -1);
    }
}
} // namespace src_m0

// --- Merged from zq2s_player_blocker.cpp ---
namespace src_m1 {
// Replace the player blocker and copy the player collision bounds.
namespace PlayerBlocker
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    __forceinline Player* Get() const
    {
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(value)) == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

inline bool Dirty(unsigned flags)
{
    unsigned char bits = flags >> 11;
    return bits & 1;
}
struct Collision
{
    char pad[16];
    Vector mins, maxs;
    int flags;
    unsigned char solid;
};
struct Player
{
    struct Methods { void* pad[0x98 / 8]; void (*SetOwner)(Player*, Player*); };
    Methods* methods;
    unsigned handle;
    char gap[0x40 - 12];
    char network[0x18];
    short index;
    char gap2[0x78 - 0x5a];
    const char* name;
    char gap3[0x230 - 0x80];
    unsigned flags;
    char gap4[0x328 - 0x234];
    Collision collision;
    char gap5[0x450 - 0x358];
    Vector origin, angles;
    char gap6[0x578 - 0x468];
    unsigned key;
    Player *prev, *next;
    char gap7[0x65f0 - 0x590];
    int state;
    char gap8[0x6924 - 0x65f4];
    Handle blocker;
    bool enabled, active;
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
struct Engine
{
    struct Methods
    {
        void* pad[0xa8 / 8];
        void (*Failed)(Engine*);
        void* gap[(0x2e8 - 0xb0) / 8];
        bool (*Check)(Engine*, const char*, bool);
    };
    Methods* methods;
};
extern Engine* g_Engine_14D4EC388;
struct Networkable { void* methods; Player* entity; };
struct Factory
{
    struct Methods { void* pad; Networkable* (*Create)(Factory*, const char*); };
    Methods* methods;
};
extern Factory* Factories_140E36520();
extern short g_Index_141725748;
struct NameEntry { const char* name; Player* head; };
struct Bucket { NameEntry* entries; __int64 capacity, growth; int count; };
struct Listener
{
    struct Methods { void (*Created)(Listener*, Player*); };
    Methods* methods;
};
extern Listener** g_Listeners_14279F208;
extern int g_Count_14279F220;
extern Bucket* g_Buckets_165C55790;
extern bool Find_140D87200(void*, const NameEntry&, int*, int*);
extern void Grow_14033FAE0(Bucket*, int);
static __declspec(noinline) void Created_140D37B30(void*, Player* entity)
{
    if (!entity)
        return;
    const char* name = entity->name;
    NameEntry entry = { name && *name ? name : nullptr, nullptr };
    int bucket, index = 0;
    if (!Find_140D87200(nullptr, entry, &bucket, &index))
    {
        Bucket& list = g_Buckets_165C55790[bucket];
        index = list.count;
        Grow_14033FAE0(&list, 1);
        list.entries[index] = entry;
    }
    unsigned key = (unsigned(bucket) << 16) | index;
    NameEntry& slot = g_Buckets_165C55790[key >> 16].entries[key & 65535];
    entity->key = key;
    if (slot.head)
        slot.head->prev = entity;
    entity->next = slot.head;
    slot.head = entity;
    for (int i = g_Count_14279F220 - 1; i >= 0; --i)
        g_Listeners_14279F208[i]->methods->Created(g_Listeners_14279F208[i], entity);
}

extern void Remove_140E37010(void*);
extern void Calc_140D00790(Player*);
extern void SetOrigin_140D01340(Player*, const Vector&);
extern void SetAngles_140D018F0(Player*, const Vector&);
extern void Spawn_140E39180(Player*);
extern void Bounds_140B73330(Collision*, const Vector&, const Vector&);
extern "C" void SetCollisionType_140B72690(Collision*, int);
extern "C" void SetMovement_140CFA4A0(Player*, int, int);
}
using namespace PlayerBlocker;

// @decomp va=0x140ddc860 symbol=CreatePlayerBlocker status=cleaned name=CreatePlayerBlocker subsys=server_and_world
extern "C" void CreatePlayerBlocker(Player* self, bool enabled)
{
    if (self->blocker.Get())
        if (Player* old = self->blocker.Get())
            Remove_140E37010(old->network);

    unsigned flags = self->flags;
    if (Dirty(flags))
    {
        Calc_140D00790(self);
        flags = self->flags;
    }
    Vector origin = self->origin;
    if (Dirty(flags))
        Calc_140D00790(self);
    Vector angles = self->angles;
    Vector mins = self->collision.mins;
    Vector maxs = self->collision.maxs;
    int solid = self->collision.solid;

    Factory* factory = Factories_140E36520();
    Networkable* net = factory->methods->Create(factory, "entity_blocker");
    g_Index_141725748 = -1;
    Player* entity;
    if (net && (entity = net->entity))
    {
        SetOrigin_140D01340(entity, origin);
        SetAngles_140D018F0(entity, angles);
        entity->methods->SetOwner(entity, self);
        Created_140D37B30(nullptr, entity);
    }
    else
    {
        g_Engine_14D4EC388->methods->Failed(g_Engine_14D4EC388);
        entity = nullptr;
    }
    Spawn_140E39180(entity);
    if (entity)
    {
        Bounds_140B73330(&entity->collision, mins, maxs);
        SetCollisionType_140B72690(&entity->collision, solid);
    }
    if (g_Engine_14D4EC388->methods->Check(g_Engine_14D4EC388, "hover_tank_revive_fix", true))
        SetMovement_140CFA4A0(entity, 4, 0);

    if (self->blocker.Get() != entity)
    {
        self->Changed();
        if (entity)
            self->blocker.value = entity->handle;
        else
            self->blocker.value = ~0u;
    }
    self->enabled = enabled;
    bool active = self->state == 1 || self->state == 2;
    if (self->active != active)
    {
        self->Changed();
        self->active = active;
    }
}
} // namespace src_m1

// --- Merged from zq2s_say_text.cpp ---
namespace src_m2 {
namespace ChatRecipient
{
struct Recipient { int index; bool removed; };
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    u64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    ~Filter();
};
extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

extern "C" bool g_eraseRecipients_1423A2C38;

struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0 && index <= globals->maxPlayers && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace ChatRecipient;

extern "C" void Destroy_140E012D0(Filter*);

inline ChatRecipient::Filter::~Filter()
{
    Destroy_140E012D0(this);
}

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}

static FORCEINLINE void AddRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

namespace ChatMessage
{
struct Engine
{
    void** methods;
};
extern "C" Engine* engine_14D4EC388;
extern "C" void* message_14D4ECAF0;
extern "C" void BeginMessage_140D5FBF0(Filter*, const char*, int);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" __declspec(noalias) bool WriteString_14046DE30(void*, const char*);
}
using namespace ChatMessage;

struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}
}

extern "C" void* singleMethods_1414DB620[];

static FORCEINLINE void SendByte(int value)
{
    if (!message_14D4ECAF0)
        Warning_140464C60("WRITE_BYTE called with no active message\n");
    WriteCheckedBits_1401F9620((Writer*)message_14D4ECAF0, value, 8);
}

struct Setting { u8 pad[0x6c]; int value; };
extern "C" Setting *forceTeams_1423DCC38, *restrictChat_14234A768;

static FORCEINLINE void WriteFlag(Writer* writer, bool set)
{
    if (writer->position + 1 > writer->bits)
        writer->overflow = true;
    else if (!writer->overflow)
    {
        u64 address;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(writer->data), &address);
        byte& data = ((byte*)address)[(s64)_mm_cvtsi128_si64(_mm_cvtsi64_si128(writer->position >> 3))];
        if (set)
            data |= 1L << (_mm_cvtsi128_si32(_mm_cvtsi32_si128(writer->position & 7)));
        else
            data &= ~(1L << (_mm_cvtsi128_si32(_mm_cvtsi32_si128(writer->position & 7))));
        ++writer->position;
    }
}

// @decomp va=0x140d59e40 symbol=SayText_140D59E40 status=cleaned name=CServerGameDLL__OnReceivedSayTextMessage subsys=server_and_world
extern "C" DECOMP_NOINLINE void SayText_140D59E40(void*, int client, const char* message, bool teamOnly)
{
    u8* sender = GetPlayer(g_globals_14D4EC368, client);
    if (!sender)
        return;
    if (forceTeams_1423DCC38->value)
        teamOnly = !teamOnly ? true : teamOnly;
    float& lastMessage = *(float*)(sender + 0x6c2c);
    float now = *(float*)((byte*)g_globals_14D4EC368 + 0x10);
    lastMessage = lastMessage > now ? lastMessage : now;
    Setting*& chat = restrictChat_14234A768;
    bool restricted = chat->value && sender[0x499];
    for (int i = 1; i <= g_globals_14D4EC368->maxPlayers; ++i)
    {
        u8* player = GetPlayer(g_globals_14D4EC368, i);
        if (!player)
            continue;
        if (player != sender)
        {
            if (teamOnly && *(int*)(sender + 0x594) != *(int*)(player + 0x594))
                continue;
            if (restricted && !player[0x499])
                continue;
        }
        Filter filter;
        filter.methods = singleMethods_1414DB620;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
        filter.growSize = 0;
        filter.reliable = filter.init = false;
        filter.count = 0;
        filter.useExclusion = filter.delay = false;
        AddRecipient(&filter, player);
        filter.reliable = true;
        BeginMessage_140D5FBF0(&filter, "SayText", 2);
        short slot = *(short*)(sender + 0x58);
        SendByte(slot != -1 ? slot : 0);
        if (!message_14D4ECAF0)
            Warning_140464C60("WriteString called with no active message\n");
        WriteString_14046DE30(message_14D4ECAF0, message);
        if (!message_14D4ECAF0)
            Warning_140464C60("WriteBool called with no active message\n");
        Writer* writer = (Writer*)message_14D4ECAF0;
        WriteFlag(writer, teamOnly);
        WriteFlag(writer, restricted);
        reinterpret_cast<void(*)(Engine*)>(engine_14D4EC388->methods[29])(engine_14D4EC388);
        message_14D4ECAF0 = nullptr;
    }
}

extern "C" __declspec(dllexport) void WriteSayTextField(Writer* writer, unsigned value, int width)
{
    WriteCheckedBits_1401F9620(writer, value, width);
}
} // namespace src_m2

// --- Merged from zqnt_elinks.cpp ---
namespace src_m3 {
namespace ServerLinks
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* list_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(list_14D4EC368->flags + (short)index + 32, 0x200);
}


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}

struct Vector { float x, y, z; };
struct Slot { u8* entity; unsigned serial; byte pad[36]; };
extern Slot slots_14241F1A8[];

static FORCEINLINE u8* Resolve(const unsigned& h)
{
    if (h == ~0u)
        return nullptr;
    Slot& slot = slots_14241F1A8[h == ~0u ? 65535 : int(h & 65535)];
    if (slot.serial == h >> 16)
        return slot.entity;
    return nullptr;
}

static FORCEINLINE void SetEntity(u8* self, unsigned& field, u8* entity)
{
    if (Resolve(field) != entity)
    {
        NetworkStateChanged(self);
        if (entity)
            field = *reinterpret_cast<unsigned*>(entity + 8);
        else
            field = ~0u;
    }
}
}
using namespace ServerLinks;

// @decomp va=0x140e334e0 symbol=SetEntityLinks_140E334E0 status=cleaned name=SetEntityLinks subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityLinks_140E334E0(u8* self, u8* start, u8* end, const Vector* position, float value)
{
    SetEntity(self, *reinterpret_cast<unsigned*>(self + 0xd44), start);
    SetEntity(self, *reinterpret_cast<unsigned*>(self + 0xd48), end);
    const Vector next = *position;
    auto& current = *reinterpret_cast<Vector*>(self + 0xd4c);
    if (next.x != current.x || next.y != current.y || next.z != current.z)
    {
        NetworkStateChanged(self);
        current.x = next.x;
        current.y = next.y;
        current.z = next.z;
    }
    Set(self, 0xd20, value);
}
} // namespace src_m3

// --- Merged from zqnt_moviescreen.cpp ---
namespace src_m4 {
namespace MovieScreen
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Collision
{
    char pad[16];
    Vector mins, maxs;
    int flags;
    unsigned char solid;
};
struct Entity
{
    struct Methods { void* pad[0x98/8]; void (*SetOwner)(Entity*, Entity*);
        void* gap[(0xf8-0xa0)/8];
        void (*Parent)(Entity*, Entity*, int);
        void* gap2[(0x3d8-0x100)/8];
        void (*SetTeam)(Entity*, int);
    };
    Methods* methods;
    unsigned handle;
    char gap[0x40 - 12];
    char network[0x18];
    short index;
    char gap2[0x78 - 0x5a];
    const char* name;
    char gap3[0x230 - 0x80];
    unsigned flags;
    char gap4[0x328 - 0x234];
    Collision collision;
    char gap5[0x450 - 0x358];
    Vector origin, angles;
    char gap6[0x578 - 0x468];
    unsigned key;
    Entity *prev, *next;
    int reserved, team;
    char gap7[0xb10-0x598];
    bool active;
    char gap8[0xb24-0xb11];
    int panel, attachment, unused, screenFlags;
    char gap9[0xd08-0xb34];
    int width, height, state;
    unsigned screen;
    template<class T>
    __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};

struct Engine
{
    struct Methods
    {
        void* pad[0xa8/8];
        void (*Failed)(Engine*);
        void* gap[(0x2e8 - 0xb0)/8];
        bool (*Check)(Engine*, const char*, bool);
    };
    Methods* methods;
};
extern Engine* g_Engine_14D4EC388;
struct Networkable { void* methods; Entity* entity; };
struct Factory
{
    struct Methods { void* pad; Networkable* (*Create)(Factory*, const char*); };
    Methods* methods;
};
extern Factory* Factories_140E36520();
extern short g_Index_141725748;
struct NameEntry { const char* name; Entity* head; };
struct Bucket { NameEntry* entries; __int64 capacity, growth; int count; };
struct Listener
{
    struct Methods { void (*Created)(Listener*, Entity*); };
    Methods* methods;
};
extern Listener** g_Listeners_14279F208;
extern int g_Count_14279F220;
extern Bucket* g_Buckets_165C55790;
extern bool Find_140D87200(void*, const NameEntry&, int*, int*);
extern void Grow_14033FAE0(Bucket*, int);
static __declspec(noinline) void Created_140D37B30(void*, Entity* entity)
{
    if (!entity)
        return;
    const char* name = entity->name;
    NameEntry entry = { name && *name ? name : nullptr, nullptr };
    int bucket, index = 0;
    if (!Find_140D87200(nullptr, entry, &bucket, &index))
    {
        Bucket& list = g_Buckets_165C55790[bucket];
        index = list.count;
        Grow_14033FAE0(&list, 1);
        list.entries[index] = entry;
    }
    unsigned key = (unsigned(bucket) << 16) | index;
    NameEntry& slot = g_Buckets_165C55790[key >> 16].entries[key & 65535];
    entity->key = key;
    if (slot.head)
        slot.head->prev = entity;
    entity->next = slot.head;
    slot.head = entity;
    for (int i = g_Count_14279F220 - 1; i >= 0; --i)
        g_Listeners_14279F208[i]->methods->Created(g_Listeners_14279F208[i], entity);
}

extern void Remove_140E37010(void*);
extern void Calc_140D00790(Entity*);
extern void SetOrigin_140D01340(Entity*, const Vector&);
extern void SetAngles_140D018F0(Entity*, const Vector&);
extern void Spawn_140E39180(Entity*);
extern void Bounds_140B73330(Collision*, const Vector&, const Vector&);
extern void SetSolid_140B72690(Collision*, int);
extern void SetMoveType_140CFA4A0(Entity*, int, int);
extern Vector g_Origin_167215060, g_Angles_167215070;
extern void AddFlags_140B59DB0(Entity*, int);
extern void CollisionFlags_140B72A90(Collision*, unsigned);
extern void Transform_140D02400(Entity*, const Vector&, const Vector&);
extern void SetSize_140E3FF50(Entity*, float, float);
inline void AddSolidFlags(Collision* collision)
{
    CollisionFlags_140B72A90(collision, collision->flags | 4);
}
struct StringTable
{
    struct Methods { void* pad[8]; int (*Add)(StringTable*, bool, const char*, int, const void*); };
    Methods* methods;
};
extern StringTable* g_Screens_14D4ECC10;
}
using namespace MovieScreen;

// @decomp va=0x140d6e570 symbol=CreateMovieScreen status=cleaned name=CreateMovieScreen subsys=server_and_world
extern "C" void CreateMovieScreen(Entity* self)
{
    float width = float(self->width);
    float height = float(self->height);
    Factory* factory = Factories_140E36520();
    Networkable* net = factory->methods->Create(factory, "vgui_screen");
    g_Index_141725748 = -1;
    Entity* entity;
    if (net && (entity = net->entity))
    {
        SetOrigin_140D01340(entity, g_Origin_167215060);
        SetAngles_140D018F0(entity, g_Angles_167215070);
        entity->methods->SetOwner(entity, self);
        Created_140D37B30(nullptr, entity);
    }
    else
    {
        g_Engine_14D4EC388->methods->Failed(g_Engine_14D4EC388);
        entity = nullptr;
    }
    Spawn_140E39180(entity);
    entity->Set(entity->panel, g_Screens_14D4ECC10->methods->Add(g_Screens_14D4ECC10, true, "movie_display_screen", -1, nullptr));
    entity->methods->Parent(entity, self, -1);
    SetMoveType_140CFA4A0(entity, 0, 0);
    AddFlags_140B59DB0(entity, 1);
    AddSolidFlags(&entity->collision);
    Transform_140D02400(entity, g_Origin_167215060, g_Angles_167215070);
    entity->methods->SetOwner(entity, self);
    entity->Set(entity->attachment, 0);
    entity->methods->SetTeam(entity, self->team);
    SetSize_140E3FF50(entity, width, height);
    if (self->active != bool(entity->screenFlags & 1))
    {
        if (!self->active)
            entity->Set(entity->screenFlags, entity->screenFlags & ~1);
        else
            entity->Set(entity->screenFlags, entity->screenFlags | 1);
    }
    int flags = entity->screenFlags;
    unsigned char flag = unsigned(flags) >> 1;
    _ReadWriteBarrier();
    if (flag & 1)
    {
        int next = flags & ~2;
        if (flags != next)
        {
            entity->Changed();
            entity->screenFlags = next;
            flags = next;
        }
    }
    int next = flags | 8;
    if (flags != next)
    {
        entity->Changed();
        entity->screenFlags = next;
    }
    _addcarry_u32(0, 0, entity->handle, &self->screen);
    _ReadWriteBarrier();
}
} // namespace src_m4

// --- Merged from zqnt_physbox.cpp ---
namespace src_m5 {
namespace PhysBox
{
struct Vector { float x, y, z; };
struct Solid
{
    byte padding[0x620];
    float mass;
    byte properties[8];
    float inertia;
    byte trailing[0x28];
};
struct Mesh { byte padding[8]; void** shapes; };
struct Object { void** methods; };
struct ModelInfo
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual Mesh* GetMesh(int) = 0;
};
struct Box
{
    byte head[0xde];
    short model;
    byte beforeCollision[0x350 - 0xe0];
    int collisionGroup;
    byte collisionType;
    byte beforeFlags[0x5b4 - 0x355];
    unsigned flags;
    byte beforePhysics[0xc10 - 0x5b8];
    int type;
    float massScale;
    const char* solidKeys;
    int forceThreshold;
    float damageThreshold;
};

extern "C" ModelInfo* modelInfo_14D4EC360;
extern "C" Object* collision_14171F270;
extern "C" char boundsTransform_141312B00[];
extern "C" void FillSolid_140BD5E70(Solid*, Box*, Mesh*, int);
extern "C" void SetSolidParameters_140D77C50(Box*, Mesh*, Solid*);
extern "C" void ParseSolidKeys_140D77970(Solid*, const char*);
extern "C" Object* CreatePhysics_140B5D850(Box*, int, int, bool, Solid*, byte);

static FORCEINLINE Mesh* FindMesh(Box* box)
{
    return modelInfo_14D4EC360->GetMesh(box->model);
}
}

// @decomp va=0x140d8b3b0 symbol=InitializePhysicsBox_140D8B3B0 status=cleaned name=InitializePhysicsBox subsys=server_and_world
extern "C" bool InitializePhysicsBox_140D8B3B0(PhysBox::Box* box, byte activate)
{
    using namespace PhysBox;
    const unsigned startActive = activate;
    Solid solid;
    int model = box->model;
    _ReadBarrier();
    auto* modelInfo = modelInfo_14D4EC360;
    Mesh* mesh = modelInfo->GetMesh(model);
    if (mesh)
        FillSolid_140BD5E70(&solid, box, mesh, -1);
    if (box->massScale > 0.0f)
        solid.mass *= box->massScale;
    mesh = FindMesh(box);
    SetSolidParameters_140D77C50(box, mesh, &solid);
    ParseSolidKeys_140D77970(&solid, box->solidKeys);
    if (solid.inertia < 1.0f)
    {
        Vector maximum, minimum;
        reinterpret_cast<void(*)(Object*, Vector*, Vector*, void*, char*)>(
            collision_14171F270->methods[8])(
            collision_14171F270, &minimum, &maximum, mesh->shapes[0], boundsTransform_141312B00);
        float lengths[3] = {
            maximum.x - minimum.x, maximum.y - minimum.y, maximum.z - minimum.z
        };
        int longest = 0;
        float longestLength = lengths[0];
        for (int axis = 1; axis < 3; ++axis)
        {
            if (lengths[axis] > longestLength)
            {
                longestLength = lengths[axis];
                longest = axis;
            }
        }
        lengths[longest] = 0.0f;
        float shortLengthSquared = lengths[0] * lengths[0] + lengths[1] * lengths[1] +
                                   lengths[2] * lengths[2];
        float shortLength = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(shortLengthSquared)));
        if (shortLength > 0.0f && longestLength / shortLength > 9.0f)
            solid.inertia = 1.0f;
    }
    const int collisionType = box->collisionType;
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(&solid), 0, &address);
    Solid* settings = reinterpret_cast<Solid*>(address);
    _ReadBarrier();
    const int collisionGroup = box->collisionGroup;
    Object* physics = CreatePhysics_140B5D850(box, collisionType, collisionGroup,
                                             true, settings, startActive);
    if (box->type == 1)
    {
        unsigned short flags = reinterpret_cast<unsigned short(*)(Object*)>(physics->methods[18])(
            physics);
        reinterpret_cast<void(*)(Object*, unsigned short)>(physics->methods[17])(physics, flags | 1);
    }
    unsigned flags = box->flags;
    unsigned lowFlags = flags >> 12;
    _ReadWriteBarrier();
    if ((static_cast<byte>(lowFlags) & 1) == 0)
    {
        reinterpret_cast<void(*)(Object*)>(physics->methods[23])(physics);
        flags = box->flags;
    }
    unsigned highFlags = flags >> 15;
    _ReadWriteBarrier();
    if ((static_cast<byte>(highFlags) & 1) != 0 || box->forceThreshold > 0 || box->damageThreshold > 0.0f)
        reinterpret_cast<void(*)(Object*, bool)>(physics->methods[12])(physics, false);
    return true;
}
} // namespace src_m5

// --- Merged from zqsw_alt_0x140cfc130.cpp ---
namespace src_m6 {
// Server: blends a local transform toward global origin and angles.

namespace
{
struct Globals { byte pad[16]; float time; byte gap[0x78 - 20]; short* flags; };
extern Globals* g_Globals_14D4EC368;

struct Vector { float x, y, z; };
struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0x2d8 - 0x5a];
    float start, end;
    Vector position, angles;
    template<class T>
    FORCEINLINE void Set(T& __restrict target, const T& value)
    {
        if (target != value)
        {
            if (index != -1)
                _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
            target = value;
        }
    }
};

extern "C" Vector g_Origin_167215060;
extern "C" Vector g_Angles_167215070;
extern "C" void SetLocalTransform_140D02400(Entity*, const Vector*, const Vector*);
}

// @decomp va=0x140cfc130 symbol=BlendLocalTransform_140CFC130 status=cleaned name=BlendLocalTransform subsys=server_and_world
extern "C" DECOMP_NOINLINE void BlendLocalTransform_140CFC130(Entity* self)
{
    if (self->end > self->start)
    {
        if (self->end > g_Globals_14D4EC368->time)
        {
            float t = (g_Globals_14D4EC368->time - self->start) / (self->end - self->start);
            t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()));
            float scale = 1.0f - (3.0f - (t + t)) * (t * t);
            Vector origin = {scale * self->position.x, scale * self->position.y, scale * self->position.z};
            Vector angles = {scale * self->angles.x, scale * self->angles.y, scale * self->angles.z};
            SetLocalTransform_140D02400(self, &origin, &angles);
        }
        else
            SetLocalTransform_140D02400(self, &g_Origin_167215060, &g_Angles_167215070);
        self->Set(self->start, g_Globals_14D4EC368->time);
        float lower = self->start * 0.5f;
        float next = self->start - 0.5f;
        self->Set(self->end, _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), _mm_set_ss(lower))));
    }
}
} // namespace src_m6

// --- Merged from zqsw_checkmsg.cpp ---
namespace src_m7 {
// Server world: sends a client checksum validation message to recipients.

namespace ChecksumRecipient
{
struct Vector { float x, y, z; };
struct Recipient { int index; bool removed; };
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    u64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    ~Filter();
};
extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

extern "C" bool g_eraseRecipients_1423A2C38;


struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0 && index <= globals->maxPlayers && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace ChecksumRecipient;

extern "C" void Destroy_140E012D0(Filter*);


inline ChecksumRecipient::Filter::~Filter()
{
    Destroy_140E012D0(this);
}

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}


static FORCEINLINE void AddRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

namespace ClientChecksum
{
struct Engine
{
    void** methods;
};
extern "C" Engine* engine_14D4EC388;
extern "C" void* message_14D4ECAF0;
extern "C" void* g_methods_1414DC080[];
extern "C" void* reliableMethods_1414DB6A0[];
extern "C" void BeginMessage_140D5FBF0(Filter*, const char*, int);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" __declspec(noalias) bool WriteString_14046DE30(void*, const char*);
extern "C" void WriteBits_14046D130(void*, const void*, int);
}
using namespace ClientChecksum;

extern "C" int checksum_1427B692C;
extern "C" void WriteLong_14046D090(void*, int, int);
extern "C" void* singleMethods_1414DB620[];

// @decomp va=0x140e43750 symbol=SendClientChecksum_140E43750 status=cleaned name=SendClientChecksum subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendClientChecksum_140E43750(Recipient recipient, u8* player)
{
    if (player[0x6e38])
        return;
    Filter filter;
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.methods = singleMethods_1414DB620;
    short slot = *reinterpret_cast<short*>(player + 0x58);
    Recipient& target = recipient;
    target.index = slot != -1 ? slot : 0;
    target.removed = false;
    Append_1401B4AA0(&filter.players, &target);
    if (filter.useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == player)
        RemoveRecipient(&filter, player);
    filter.reliable = true;
    BeginMessage_140D5FBF0(&filter, "RemoteFunctionCallsChecksum", 0);
    int checksum = checksum_1427B692C;
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteLong called with no active message\n");
    WriteLong_14046D090(message_14D4ECAF0, checksum, 32);
    reinterpret_cast<void(*)(Engine*)>(engine_14D4EC388->methods[29])(engine_14D4EC388);
    message_14D4ECAF0 = nullptr;
    player[0x6e38] = 1;
}
} // namespace src_m7
