// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "vscript/script_numeric.h"
#include <string.h>
#include "vscript/script_instance.h"

// --- Merged from zq2c_pending_entry.cpp ---
namespace src_m0 {
namespace
{
#pragma pack(push, 8)
struct EntrySnapshot
{
    volatile __m128 value;
};
#pragma pack(pop)

struct PendingEntry
{
    bool pending;
    bool mode;
    byte reserved[6];
    void* payload;
};

static_assert(sizeof(PendingEntry) == sizeof(__m128), "Pending entry size");

struct UpdateList
{
    PendingEntry* entries;
    s64 capacity, growth;
    int count;
};

struct Allocator
{
    virtual void v0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" UpdateList g_PendingEntries_164323228;
extern "C" unsigned g_MainThread_1641E443C;
extern "C" PendingEntry g_PendingEntry_16434FCE8;
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

static FORCEINLINE s64 ComputeSize(s64 capacity, s64 growth, s64 required)
{
    if (growth)
    {
        const s64 base = required - 1;
        capacity = (1 + (base / growth)) * growth;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        while (capacity < required)
            capacity *= 2;
    }
    return capacity;
}

// @decomp va=0x1405f0b60 symbol=QueuePendingEntry_1405F0B60 status=cleaned name=QueuePendingEntry subsys=client_entities
extern "C" DECOMP_NOINLINE void QueuePendingEntry_1405F0B60(void*, bool mode, void* payload)
{
    if (GetCurrentThreadId() != g_MainThread_1641E443C)
        return;

    __m128 value = _mm_loadu_ps(reinterpret_cast<const float*>(&g_PendingEntry_16434FCE8));
    alignas(8) byte record[sizeof(PendingEntry)];
    new (record) EntrySnapshot{ value };
    UpdateList& list = g_PendingEntries_164323228;
    s64 capacity = list.capacity;
    const int index = list.count;
    u64 difference;
    _subborrow_u64(0, s64(index + 1), capacity, &difference);
    const s64 increment = difference;
    if (increment > 0 && list.growth >= 0)
    {
        const s64 required = increment + capacity;
        const s64 growth = list.growth;
        capacity = ComputeSize(capacity, growth, required);
        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                {
                    u64 sum;
                    _addcarry_u64(0, required, capacity, &sum);
                    capacity = s64(sum) / 2;
                }
        }

        PendingEntry* items = list.entries;
        Allocator* allocator = g_pMemAlloc;
        list.capacity = capacity;
        if (items)
        {
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                items = list.entries;
                capacity = list.capacity;
                g_pMemAlloc = allocator;
            }
            auto* result = static_cast<PendingEntry*>(allocator->Reallocate(items, capacity * sizeof(*items)));
            value = _mm_loadu_ps(reinterpret_cast<const float*>(record));
            _ReadWriteBarrier();
            list.entries = result;
        }
        else
        {
            const size_t bytes = capacity * sizeof(*items);
            allocator = (Allocator*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)allocator));
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_pMemAlloc = allocator;
            }
            auto* result = static_cast<PendingEntry*>(allocator->Allocate(bytes));
            value = _mm_loadu_ps(reinterpret_cast<const float*>(record));
            _ReadWriteBarrier();
            list.entries = result;
        }
    }
    ++list.count;
    _mm_storeu_ps(reinterpret_cast<float*>(&list.entries[index]), value);
    g_PendingEntry_16434FCE8.pending = true;
    g_PendingEntry_16434FCE8.mode = mode;
    g_PendingEntry_16434FCE8.payload = payload;
}
} // namespace src_m0

// --- Merged from zq2c_player_entries.cpp ---
namespace src_m1 {
using namespace ScriptNumeric;

namespace
{
struct Entry { byte a, b; };
struct Player
{
    byte reserved[0x22e4];
    Entry entries[32];
};
extern "C" int g_Record_14239D668;
extern "C" int g_Index_142394BC8;
extern "C" int g_First_142394B88;
extern "C" int g_Second_142394BA8;
extern "C" void NewArray_141062040(VM*, int);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void PushStruct_141063280(VM*, int);
extern "C" void SetFrameMember_1410633B0(VM*, int);

static FORCEINLINE void PushInt(VM* vm, int n)
{
    Value result{};
    result.object = nullptr;
    result.tag = 0x05000002;
    static_cast<volatile Value&>(result).integer = n;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ReplaceSlot(slot, result);
}

static FORCEINLINE void PushInt(VM* vm, byte n)
{
    Value result;
    result.tag = 0x05000002;
    result.object = nullptr;
    static_cast<volatile Value&>(result).integer = n;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ReplaceSlot(slot, result);
}
}

// @decomp va=0x14085f780 symbol=PushPlayerEntries_14085F780 status=cleaned name=PushPlayerEntries subsys=client_entities
extern "C" DECOMP_NOINLINE int PushPlayerEntries_14085F780(Player* object, VM* script)
{
    Player*& self = object;
    VM*& vm = script;
    NewArray_141062040(vm, 0);
    Entry* cursor = self->entries;
    for (s64 i = 0; i < 32; ++i, ++cursor)
    {
        Entry entry = *cursor;
        if (!entry.b)
            continue;
        PushStruct_141063280(vm, g_Record_14239D668);
        PushInt(vm, int(i));
        SetFrameMember_1410633B0(vm, g_Index_142394BC8);
        PushInt(vm, entry.a);
        SetFrameMember_1410633B0(vm, g_First_142394B88);
        PushInt(vm, entry.b);
        SetFrameMember_1410633B0(vm, g_Second_142394BA8);
        Append_1410621F0(vm, -2);
    }
    return 1;
}
} // namespace src_m1

// --- Merged from zq2c_player_solid.cpp ---
namespace src_m2 {
namespace PlayerPhysics
{
struct Solid
{
    byte data[0x618];
    union
    {
        byte properties[64];
        struct
        {
            byte pad0[0x20];
            const char* name;
            void* player;
            byte flags[8];
            bool collisions;
            byte pad[7];
        };
    };
};
struct Parser
{
    struct Methods
    {
        void* first;
        const char* (*GetCurrentBlockName)(Parser*);
        bool (*Finished)(Parser*);
        void (*ParseSolid)(Parser*, Solid*, void*);
        void* pad[4];
        void (*SkipBlock)(Parser*);
    }* methods;
};
struct Collision
{
    struct Methods
    {
        void* pad[15];
        Parser* (*CreateParser)(Collision*, const char*);
        void* reserved;
        void (*DestroyParser)(Collision*, Parser*);
    }* methods;
};
extern "C" const __m128 g_Defaults_14131B0C0[4];
extern "C" Collision* g_Collision_14171F270;
extern "C" byte g_Handler_14238CDC8[];
extern "C" void AssignSolid_140852DA0(Solid*, const Solid*);
extern "C" const char* GetName_1407DBD40(void*);

extern "C" void* SetMemory_14119FFD0(void*, int, size_t);
static FORCEINLINE void Initialize(Solid* params)
{
    SetMemory_14119FFD0(params, 0, sizeof(Solid));
    auto* data = reinterpret_cast<float*>(reinterpret_cast<byte*>(params) + 0x618);
    _mm_storeu_ps(data, g_Defaults_14131B0C0[0]);
    _mm_storeu_ps(data + 4, g_Defaults_14131B0C0[1]);
    _mm_storeu_ps(data + 8, g_Defaults_14131B0C0[2]);
    _mm_storeu_ps(data + 12, g_Defaults_14131B0C0[3]);
}

static FORCEINLINE int Compare(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
static FORCEINLINE Collision* InitializeInput(Solid* solid)
{
    SetMemory_14119FFD0(solid, 0, sizeof(Solid));
    auto* data = reinterpret_cast<byte*>(solid) + 0x618;
    __m128 row0 = g_Defaults_14131B0C0[0];
    __m128 row1 = g_Defaults_14131B0C0[1];
    Collision* reader = g_Collision_14171F270;
    memcpy(data + 0, &row0, 16);
    __m128 row2 = g_Defaults_14131B0C0[2];
    _mm_storeu_ps(reinterpret_cast<float*>(data + 16), row1);
    __m128 row3 = g_Defaults_14131B0C0[3];
    _mm_storeu_ps(reinterpret_cast<float*>(data + 32), row2);
    memcpy(data + 48, &row3, 16);
    return reader;
}
// @decomp va=0x140852b80 symbol=ParsePlayerSolid_140852B80 status=cleaned name=ParsePlayerSolid subsys=client_entities
extern "C" DECOMP_NOINLINE bool ParsePlayerSolid_140852B80(Solid* solid, void* player, const char* keyValues)
{
    bool found = false;
    Collision* reader = InitializeInput(solid);
    Parser* parser = reader->methods->CreateParser(reader, keyValues);
    while (!parser->methods->Finished(parser))
    {
        solid = reinterpret_cast<decltype(solid)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(solid))));
        const char* block = parser->methods->GetCurrentBlockName(parser);
        const char* key = "solid";
        _ReadWriteBarrier();
        int cmp = Compare(block, key);
        auto* methods = parser->methods;
        if (cmp)
            methods->SkipBlock(parser);
        else
        {
            Solid parsed;
            Initialize(&parsed);
            methods->ParseSolid(parser, &parsed, g_Handler_14238CDC8);
            found = true;
            AssignSolid_140852DA0(solid, &parsed);
            break;
        }
    }
    g_Collision_14171F270->methods->DestroyParser(g_Collision_14171F270, parser);
    solid->collisions = true;
    solid->player = player;
    solid->name = GetName_1407DBD40(player);
    return found;
}
}
} // namespace src_m2

// --- Merged from zq2c_player_view_angles.cpp ---
namespace src_m3 {
namespace PlayerView
{
struct Vector
{
    float x, y, z;
    FORCEINLINE void Set(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};
struct Player;
struct Methods
{
    void* data[6];
    Player* (*entity)(Player*);
    void* pad[(0x648 - 0x38)/8];
    Vector* (*angles)(Player*, Vector*);
};
struct Player
{
    Methods* methods;
    byte data[0x118-8];
    u32 parent;
    byte pad[0x134c-0x11c];
    float pitch, yaw;
    byte more[0x2188-0x1354];
    Vector view;
    byte rest[0x2628-0x2194];
    u32 observer;
};
struct Slot { Player* entity; u32 serial; byte pad[20]; };
struct EntityInfo { void* reserved; Player* entity; byte data[16]; };
struct Engine;
struct EngineMethods { void* data[0x130/8]; int (*localIndex)(Engine*, int); };
struct Engine { EngineMethods* methods; };
extern "C" Slot g_Slots_141F33F58[];
extern "C" EntityInfo g_List_141F33F50[];
extern "C" Vector g_ZeroAngles_167215070;
extern "C" Engine* g_Engine_14D415040;
extern "C" Vector* Transform_14086B530(Player*, Vector*, const Vector&);

template<bool Parent>
static FORCEINLINE Player* Resolve(u32 handle)
{
    u32 keyIndex = u16(handle);
    u32 keySerial = handle >> 16;
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Slots_141F33F58[Parent ? _mm_cvtsi128_si32(_mm_cvtsi32_si128(keyIndex)) : (handle & 0xffff)];
    return slot.serial == keySerial ? slot.entity : nullptr;
}

static FORCEINLINE Player* LocalPlayer()
{
    int index = g_Engine_14D415040->methods->localIndex(g_Engine_14D415040, 0);
    if (!index)
        return nullptr;
    s64 slot;
    if (index <= -2)
        slot = 0x3ffe - index;
    else if (index < 0)
        return nullptr;
    else
        slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index));
    s64 scaled = slot * sizeof(EntityInfo);
    auto* table = g_List_141F33F50;
    Player* player = reinterpret_cast<EntityInfo*>(_mm_cvtsi128_si64(
        _mm_cvtsi64_si128(scaled + reinterpret_cast<u64>(table))))->entity;
    return player ? player->methods->entity(player) : nullptr;
}

// @decomp va=0x140856c10 symbol=PlayerViewAngles_140856C10 status=cleaned name=PlayerViewAngles subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* PlayerViewAngles_140856C10(Player* player, Vector* __restrict result)
{
    *result = g_ZeroAngles_167215070;
    Player* parent = reinterpret_cast<Player*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(
        reinterpret_cast<u64>(Resolve<true>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(player->parent)))))));
    Player* observer = Resolve<false>(player->observer);
    Vector temp;
    if (parent && parent != observer)
    {
        result->Set(*Transform_14086B530(player, &temp, player->view));
        return result;
    }
    Player* local = LocalPlayer();
    if (local && local != player)
    {
        result->Set(*local->methods->angles(local, &temp));
        return result;
    }
    if (observer)
    {
        result->x = observer->pitch;
        result->y = observer->yaw;
        result->z = 0.f;
        return result;
    }
    Transform_14086B530(player, &temp, player->view);
    result->Set(temp);
    return result;
}
}
} // namespace src_m3

// --- Merged from zq2c_players_ex.cpp ---
namespace src_m4 {
// Filter the player array by class, team relationship, and radius.

namespace ClientPlayersEx
{
using namespace ScriptBinding;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE void Name(VM* vm, int index, const char*& result)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    result = arg.stringObject + 0x40;
}
extern "C" bool Hostile_14082D8A0(int, int);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void CalcOrigin_14061F810(byte*);
extern "C" void PushObject_141065150(VM*, Value*);
extern "C" u32 roleOffset_1423880E0;
// The binding signature requires numeric arguments for team filters and radius.
static FORCEINLINE int ReadInt(const Value& arg)
{
    int result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return result;
}

static FORCEINLINE float ReadFloat(const Value& arg)
{
    float result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000002 ? float(arg.integer) : arg.number;
    return result;
}
}
using namespace ClientPlayersEx;

struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
};
extern "C" Globals* g_globals_14171F448;
struct Slot { byte* entity; byte pad[24]; };
extern "C" Slot entities_141F33F58[];

template<class T, int offset>
static FORCEINLINE T Query(byte* entity)
{
    using Fn = T (*)(byte*);
    return (*reinterpret_cast<Fn**>(entity))[offset/8](entity);
}

static FORCEINLINE byte* GetPlayer(s64 index, int i, int count)
{
    if (index < 1 || i > count)
        return nullptr;
    Slot* slot;
    if (index <= -2)
        slot = &entities_141F33F58[0x3ffe - index];
    else if (index >= 0)
        slot = &entities_141F33F58[index];
    else
        return nullptr;
    byte* entity = slot->entity;
    if (entity)
        entity = Query<byte*, 0x30>(entity);
    return entity ? Query<byte*, 0x550>(entity) : nullptr;
}

// @decomp va=0x1408cba90 symbol=ClientPlayersEx_1408CBA90 status=cleaned name=Script_GetPlayerArrayEx subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientPlayersEx_1408CBA90(VM* vm)
{
    const char* name = nullptr;
    Name(vm, 1, name);
    int team = ReadInt(vm->args[2]);
    int hostile = ReadInt(vm->args[3]);
    const float* center = vm->args[4].type == 0x40000 ? &vm->args[4].tagLane + 1 : nullptr;
    float radius = ReadFloat(vm->args[5]);
    float limit = radius * radius;
    NewArray_141062040(vm, 0);
    long long match = strcmp(name, "any");
    bool titan = match && !strcmp(name, "titan");
    if (match && !titan && strcmp(name, "pilot"))
    {
        Error_1408DDB70("GetPlayerArrayEx: Invalid class 's'. Must be 'titan', 'pilot', or 'any'\n");
        return -1;
    }
    int count = g_globals_14171F448->maxPlayers;
    int i = 1;
    if (i <= count)
    {
        s64 index = i;
        for (; i <= count; ++i, ++index, count = g_globals_14171F448->maxPlayers)
        {
            byte* entity = GetPlayer(index, i, count);
            if (!entity || !Query<bool, 0x4b8>(entity))
                continue;
            int current = Query<int, 0x2c0>(entity);
            if (s64(team) > -1 && team != current)
                continue;
            if (hostile > -1 && !Hostile_14082D8A0(hostile, current))
                continue;
            byte* player = Query<byte*, 0x550>(entity);
            if (match)
            {
                byte* data = *reinterpret_cast<byte**>(player + 0x2240);
                int role = *reinterpret_cast<int*>((u64)roleOffset_1423880E0 + (u64)data);
                bool isTitan = role == 1 || role == 3;
                if (titan != isTitan)
                    continue;
            }
            if (radius > 0.f)
            {
                CalcOrigin_14061F810(player);
                const float* origin = reinterpret_cast<float*>(player + 0x14c);
                float y = origin[1];
                float x = origin[0];
                float z = origin[2];
                x -= center[0];
                _ReadWriteBarrier();
                y -= center[1];
                _ReadWriteBarrier();
                z -= center[2];
                _ReadWriteBarrier();
                if (x*x + y*y + z*z > limit)
                    continue;
            }
            if (!player)
                continue;
            Value* instance = GetInstance_1407D9330(player);
            if (!instance)
                continue;
            alignas(16) Value value = *instance;
            PushObject_141065150(vm, &value);
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
} // namespace src_m4

// --- Merged from zq2c_profile_status.cpp ---
namespace src_m5 {
namespace ClientProfile
{
using namespace ScriptNumeric;

struct Profile
{
    int type;
    u8 reserved[0x174];
    int count;
    u8 data[0x83];
    char active;
    u8 pad[0xf2b4-0x200];
    int capacity;
};

extern "C"
{
    extern char g_Enabled_1634F1690;
    extern int g_Pending_1634F16A8;
    extern void* g_Context_1634F16B0;
    extern char g_Ready_1634F1695;
    extern int g_Mode_141809DDC;
    extern char g_Name_1634F30D8[];
    extern char g_Title_1634F31D8[];
    extern int g_State_14180A128;
    extern char g_Initialized_1634F3FA4;
    extern int g_Phase_1634F3FA0;
    extern Profile g_Profile_1418510E8;
}

static FORCEINLINE Profile* GetProfile()
{
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(g_Profile_1418510E8.count)) && g_Profile_1418510E8.type == 1)
        return &g_Profile_1418510E8;
    return nullptr;
}

static FORCEINLINE int CheckStatus(u64 zero)
{
    if (g_Enabled_1634F1690 == (char)zero)
        return 1001;
    if (g_Pending_1634F16A8 != (int)zero)
        return 1002;
    if (g_Context_1634F16B0 == reinterpret_cast<void*>(zero) || g_Ready_1634F1695 == (char)zero ||
        (g_Mode_141809DDC == 1 && (*g_Name_1634F30D8 == (char)zero || *g_Title_1634F31D8 == (char)zero)))
        return 1004;
    if (g_State_14180A128 != 8)
        return 1005;
    if (g_Mode_141809DDC != 1 && g_Mode_141809DDC != 2)
        return 1006;
    if (g_Initialized_1634F3FA4 == (char)zero)
        return 1007;
    if (g_Phase_1634F3FA0 != 6 && g_Phase_1634F3FA0 != 7)
        return 1008;
    // The ready phases require an active profile.
    if (GetProfile()->active == (char)zero)
        return 1009;
    int delta = GetProfile()->capacity - GetProfile()->count;
    const s64 success = _mm_cvtsi128_si32(_mm_cvtsi32_si128((u32)zero));
    const s64 failure = 1010;
    return static_cast<int>(delta <= 0 ? failure : success);
}

// @decomp va=0x1407a95a0 symbol=ScriptCheckStatus_1407A95A0 status=cleaned name=ScriptCheckStatus subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptCheckStatus_1407A95A0(VM* vm)
{
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    int status = CheckStatus(zero);
    Value result;
    result.object = reinterpret_cast<RefCounted*>(zero);
    result.tag = 0x05000002;
    result.integer = status;
    return Push(vm, result);
}
}
} // namespace src_m5
