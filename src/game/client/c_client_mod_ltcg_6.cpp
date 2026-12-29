// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_numeric.h"
#include "vscript/script_instance.h"

// --- Merged from zqsclient_request_party_join.cpp ---
namespace src_m0 {
namespace
{
struct ConVar
{
    struct Vtable
    {
        void* reserved[16];
        void (*setInt)(ConVar*, int);
    } *vtable;
    byte reserved[0x50];
    const char* text;
};

struct JoinState
{
    bool pending;
    bool failed;
    bool ready;
};

// The shared request reserves its fourth argument slot.
struct Unused {};
extern "C"
{
    extern int g_PartyEnabled_141851260, g_PartyState_1418510E8;
    extern JoinState g_Join_141845E62;
    extern ConVar *g_Clear_141872B18, *g_Reset_14173E758;
    extern ConVar *g_First_141742488, *g_Second_1418404F8;
    extern int g_FirstFlags_141742478, g_SecondFlags_1418404E8;
    extern byte g_Search_14B37C530[452];
    extern const char g_JoinID_16710A748[];

    void ScriptError_1408DDB70(const char*, ...);
    u64 ParseUserId_14047C4B0(const char*);
    bool IsPartyMember_140333450(const char*, u64);
    void* ClearMemory_14119FFD0(void*, int, size_t);
    void UpdatePartySearchStatus_140332360(const void*);
    void RequestJoin(const char*, const char*, const char*, const char*, u64, bool);
    static DECOMP_NOINLINE void RequestJoin_140333AB0(const char* label, const char* first, const char* second,
        Unused, const char* hardware, u64 id, bool mode)
    {
        RequestJoin(label, first, second, hardware, id, mode);
    }
}

// Keep the shared request callable with a label supplied by its caller.
extern "C" __declspec(dllexport) void InvokePartyJoin(const char* label, const char* first, const char* second,
    const char* hardware, u64 id, bool mode)
{
    RequestJoin_140333AB0(label, first, second, {}, hardware, id, mode);
        _ReadWriteBarrier();
}

static FORCEINLINE const char* Text(int flags, ConVar** value, const char* missing)
{
    if (flags & 0x1000)
        return missing;
    const char* text = (*value)->text;
    return text ? text : "";
}
}

// @decomp va=0x14078dea0 symbol=RequestPartyJoin_14078DEA0 status=cleaned name=RequestPartyJoin subsys=client_entities
extern "C" DECOMP_NOINLINE bool RequestPartyJoin_14078DEA0(const char* hardware, const char* userId, bool requestedMode)
{
    if (!hardware || !*hardware)
    {
        ScriptError_1408DDB70("Invalid hardware value passed in");
        return false;
    }
    if (!userId || !*userId)
    {
        ScriptError_1408DDB70("Invalid userId value passed in");
        return false;
    }

    const auto id = ParseUserId_14047C4B0(userId);
    if (!id)
    {
        ScriptError_1408DDB70("Invalid userId value passed in - 0 is not a valid userId");
        return false;
    }

    const bool existing = IsPartyMember_140333450(hardware, id);
    if (!existing)
    {
        g_Join_141845E62.pending = true;
        g_Join_141845E62.failed = false;
        g_Join_141845E62.ready = existing;
        const int* party = g_PartyEnabled_141851260 && g_PartyState_1418510E8 == 1 ? &g_PartyState_1418510E8 : nullptr;
        const bool mode = party ? requestedMode : false;

        g_Clear_141872B18->vtable->setInt(g_Clear_141872B18, 0);
        g_Reset_14173E758->vtable->setInt(g_Reset_14173E758, 0);
        ClearMemory_14119FFD0(g_Search_14B37C530, 0, sizeof(g_Search_14B37C530));
        UpdatePartySearchStatus_140332360(g_Search_14B37C530);

        const char* missing = "FCVAR_NEVER_AS_STRING";
        const char* first = Text(g_FirstFlags_141742478, &g_First_141742488, missing);
        const char* second = Text(g_SecondFlags_1418404E8, &g_Second_1418404F8, missing);
        RequestJoin_140333AB0(g_JoinID_16710A748, first, second, {}, hardware, id, mode);
        _ReadWriteBarrier();
        g_Join_141845E62.pending = true;
        g_Join_141845E62.failed = false;
        g_Join_141845E62.ready = false;
    }
    return true;
}
} // namespace src_m0

// --- Merged from zqsl_bindkey.cpp ---
namespace src_m1 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Object* obj, Args... args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
struct Panel
{
    byte pad[0x3e8];
    Object* overlay;
    Object* list;
    int column;
};
struct KeyValues
{
    byte pad[0x18];
    int value;
    byte reserved[0xc];
    byte type;
    byte gap[0xf];
    KeyValues* child;
};
struct Slot { void* panel; byte gap[32]; };
struct View { void* panel; u64 state; };
extern "C" Slot g_Rui_1646E4688[];
extern "C" byte* (*GetField_14D4109F0)(View*, const char*, unsigned, byte);
extern "C" bool EnsureRui_140937EF0(unsigned*, Object*);
extern "C" Object* g_Input_14D40B380;
extern "C" Object* g_Surface_14D40B3B0;
extern "C" const char* g_Columns_14131AB00[2];
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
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
extern "C" void ApplyBinding_1409A0AA0(Panel*, KeyValues*, const char*, int, bool);
extern "C" void* g_BindingEvent_1417204E8;
extern "C" void* g_ClientMgr_14D4151F0;
extern "C" void ScriptFireEvent_141055BF0(void*, void*, void*, int, void*, void*);

struct Argument { const char* text; unsigned reserved, type; };
static DECOMP_NOINLINE void Dispatch_1407A7EB0(void*, void* event, void*, void*, void*, const char* name, const char* command)
{
    Argument args[2];
    args[0].text = name;
    args[0].type = 0x220000;
    args[1].text = command;
    args[1].type = 0x220000;
    ScriptFireEvent_141055BF0(g_ClientMgr_14D4151F0, event, args, 2, nullptr, nullptr);
}

}

// @decomp va=0x1409a22c0 symbol=BindPressedKey_1409A22C0 status=cleaned name=KeyboardBindingsPanel::BindPressedKey subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool BindPressedKey_1409A22C0(Panel* self, int key)
{
    if (unsigned(key) - 115 <= 193)
        return false;
    int id = Call<0x928, int>(self->list);
    Call<0x910, void>(self->list, 2);
    auto item = Call<0x868, KeyValues*>(self->list, id);
    if (item)
    {
        const char* sound;
        if (key != -1 && key != 0 && key != 70)
        {
            const char* name = Call<0xc8, const char*>(g_Input_14D40B380, key);
            if (void* event = g_BindingEvent_1417204E8)
            {
                auto command = GetString_140474AE0(item->child, nullptr, "");
                Dispatch_1407A7EB0(nullptr, event, nullptr, nullptr, nullptr, name, command);
            }
            auto primary = GetString_140474AE0(item, g_Columns_14131AB00[0], "");
            if (self->column == 1 && (!*primary || !Compare_140466D30(primary, name)))
                self->column = 0;
            ApplyBinding_1409A0AA0(self, item, name, self->column, true);
            int column = self->column;
            if (auto* field = FindKey_1404744E0(item, "LastBoundColumn", true))
            {
                field->value = column;
                field->type = 2;
            }
            sound = "UI_Menu_Accept";
        }
        else
            sound = "UI_Menu_Back";
        Call<0x338, void>(g_Surface_14D40B3B0, sound);
        Call<0x878, void>(self->list, id);
    }
    Call<0x130, void>(self->overlay, false);
    auto* handle = reinterpret_cast<unsigned*>(reinterpret_cast<byte*>(self->overlay) + 0x280);
    if (EnsureRui_140937EF0(handle, self->overlay) && *handle != ~0u)
    {
        if (void* panel = g_Rui_1646E4688[*handle & 0xfff].panel)
        {
            View view{panel, u64(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)))};
            if (byte* visible = GetField_14D4109F0(&view, "isVisible", 0, 3))
                *visible = 0;
        }
    }
    return true;
}
} // namespace src_m1

// --- Merged from zqsl_breakmodel.cpp ---
namespace src_m2 {
namespace
{
struct BreakModel { byte data[0x428]; };
struct Handler
{
    void* methods;
    int type;
    float scale;
    byte reserved[8];
};
struct Parser
{
    struct Methods
    {
        void* pad;
        const unsigned char* (*Name)(Parser*);
        bool (*Finished)(Parser*);
        void* pad2[4];
        void (*Read)(Parser*, BreakModel*, Handler*);
        void (*Skip)(Parser*);
    }* methods;
};
struct Physics
{
    struct Methods
    {
        void* pad[15];
        Parser* (*Create)(Physics*, const char*);
        void* pad2;
        void (*Destroy)(Physics*, Parser*);
    }* methods;
};
extern "C" Physics* g_Physics_14171F270;
extern "C" void* g_BreakHandler_1414F21B8[];
template<class T>
struct List
{
    T* memory;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void* Reallocate(void* memory, size_t size) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE Allocator* GetMemory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

template<class T>
static FORCEINLINE void Grow(List<T>& list, s64 amount)
{
    if (list.growSize < 0)
        return;

    s64 requested = amount + list.capacity;
    s64 capacity = list.capacity;

    if (list.growSize)
    {
        capacity = requested - 1;
        u64 result;
        _addcarry_u64(0, list.growSize - capacity % list.growSize, capacity, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        if (capacity < requested)
        {
            do { capacity *= 2; } while (capacity < requested);
            _ReadWriteBarrier();
        }
    }
    if (capacity < requested)
    {
        if (!capacity && requested <= -1)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    list.capacity = capacity;

    T*& storage = list.memory;
    if (storage)
    {
        list.memory = (T*)GetMemory()->Reallocate(storage, list.capacity * sizeof(T));
    }
    else
    {
        size_t size = capacity * sizeof(T);
        list.memory = (T*)GetMemory()->Allocate(size);
    }
}

static FORCEINLINE const unsigned char* Cursor(const unsigned char* text)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)text)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareName(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            rhs = Cursor(rhs);
            if (!right)
                return left;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs += 2;
        rhs += 2;
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            rhs = Cursor(rhs);
            if (!right)
                return left;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x1408821c0 symbol=ParseBreakModels_1408821C0 status=cleaned name=ParseBreakModels subsys=client_entities
extern "C" DECOMP_NOINLINE void ParseBreakModels_1408821C0(List<BreakModel>* list, float scale, int type, const char* text)
{
    Parser* parser = g_Physics_14171F270->methods->Create(g_Physics_14171F270, text);
    while (!parser->methods->Finished(parser))
    {
        Handler handler;
        handler.methods = g_BreakHandler_1414F21B8;
        handler.type = type;
        handler.scale = scale;
        auto name = parser->methods->Name(parser);
        _ReadWriteBarrier();
        if (!CompareName(reinterpret_cast<const unsigned char*>("break"), name))
        {
            int index = list->count;
            s64 amount = index + 1 - list->capacity;
            if (amount > 0)
                Grow(*list, amount);
            ++list->count;
            parser->methods->Read(parser, &list->memory[index], &handler);
        }
        else
            parser->methods->Skip(parser);
    }
    g_Physics_14171F270->methods->Destroy(g_Physics_14171F270, parser);
}
} // namespace src_m2

// --- Merged from zqsl_emitentity.cpp ---
namespace src_m3 {
using namespace ScriptNumeric;

namespace
{
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int Error_1410833A0(VM*, const char*, ...);
static FORCEINLINE void StringArgument(VM* vm, Value* arg, const char** text, Value& type)
{
    if (arg->type != 0x08000010)
    {
        type.tag = 0x1000001;
        type.object = reinterpret_cast<RefCounted*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        TypeName_14109AED0(vm, arg, &type);
        Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
        *text = arg->stringObject + 64;
}

struct Entity { byte pad[0x38]; int id; };
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" Entity* Resolve_141056980(VM*, Value*, const void*);
extern "C" const byte entityType_141F30CF0[];
extern "C" const char* Name_1407DC230(Entity*);
extern "C" volatile int mode_1655B9644;
extern "C" int index_1655B9660;
extern "C" float offset_1655B9650;
struct SoundEntry
{
    unsigned next;
    unsigned reserved;
    u64 nameHash;
    byte data[32];
};
extern "C" u32 g_SoundBuckets_14D4E0AE8[4096];
extern "C" SoundEntry* g_SoundEntries_14D4E4AE8;
extern "C" u64 g_SoundName_1655B9658;

static DECOMP_NOINLINE void SoundName_14095B480(const char* name)
{
    if (!*name)
    {
        g_SoundName_1655B9658 = 1;
        return;
    }

    u64 hash = 0xcbf29ce484222325ull;
    for (; *name; ++name)
    {
        byte c = byte(*name);
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c == '.')
            c = '_';
        hash = (hash * 0x100000001b3ull) ^ c;
    }
    SoundEntry* entry = &g_SoundEntries_14D4E4AE8[g_SoundBuckets_14D4E0AE8[hash & 4095]];
    while (entry->nameHash != hash)
    {
        if (!entry->next)
        {
            g_SoundName_1655B9658 = 2;
            return;
        }
        entry = &g_SoundEntries_14D4E4AE8[entry->next];
    }
    g_SoundName_1655B9658 = reinterpret_cast<u64>(&entry->nameHash);
}

extern "C" u64 Dispatch_140956660(int);
extern "C" void PushSound_1409A7890(const char*, int, VM*, const char*, u64);
}

// @decomp va=0x1409b5510 symbol=Hud_EntitySeek_1409B5510 status=cleaned name=Script::EmitSoundOnEntityWithSeek subsys=hud_and_rui
extern "C" int Hud_EntitySeek_1409B5510(VM* vm)
{
    const char* function = "EmitSoundOnEntityWithTimeOffset";
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) - 1;
    if (count != 3)
    {
        Warning_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 3, count);
        return -1;
    }
    Value arg;
    auto raw = _mm_loadu_ps(reinterpret_cast<const float*>(vm->args + 1));
    _mm_storeu_ps(reinterpret_cast<float*>(&arg), raw);
    Entity* entity = _mm_cvtsi128_si32(_mm_castps_si128(raw)) == 0x1000001 ? nullptr : Resolve_141056980(vm, &arg, entityType_141F30CF0);
    if (!entity)
    {
        Warning_1408DDB70("%s - null entity", function);
        return -1;
    }
    // The VM signals a type error before assigning the string on invalid input.
    const char* sound;
    StringArgument(vm, &vm->args[2], &sound, arg);
    if (!*sound)
    {
        Warning_1408DDB70("%s: Sound name was empty string! Associated entity debugName is '%s'\n", function, Name_1407DC230(entity));
        return -1;
    }
    // The binding requires a numeric time argument.
    vm = reinterpret_cast<VM*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)vm)));
    float offset;
    auto& time = vm->args[3];
    if (time.type & 0x4000000)
        offset = time.type == 0x5000002 ? float(time.integer) : time.number;
    mode_1655B9644 = 3;
    index_1655B9660 = static_cast<volatile Entity*>(entity)->id;
    SoundName_14095B480(sound);
    offset_1655B9650 = -offset;
    PushSound_1409A7890(function, 1, vm, sound, Dispatch_140956660(1));
    return 1;
}

// @decomp va=0x1409b52e0 symbol=Hud_EntityTimeOffset_1409B52E0 status=cleaned name=Script::EmitSoundOnEntityWithTimeOffset subsys=hud_and_rui
extern "C" int Hud_EntityTimeOffset_1409B52E0(VM* vm)
{
    const char* function = "EmitSoundOnEntityWithTimeOffset";
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) - 1;
    if (count != 3)
    {
        Warning_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 3, count);
        return -1;
    }
    Value arg;
    auto raw = _mm_loadu_ps(reinterpret_cast<const float*>(vm->args + 1));
    _mm_storeu_ps(reinterpret_cast<float*>(&arg), raw);
    Entity* entity = _mm_cvtsi128_si32(_mm_castps_si128(raw)) == 0x1000001 ? nullptr : Resolve_141056980(vm, &arg, entityType_141F30CF0);
    if (!entity)
    {
        Warning_1408DDB70("%s - null entity", function);
        return -1;
    }
    // The VM signals a type error before assigning the string on invalid input.
    const char* sound;
    StringArgument(vm, &vm->args[2], &sound, arg);
    if (!*sound)
    {
        Warning_1408DDB70("%s: Sound name was empty string! Associated entity debugName is '%s'\n", function, Name_1407DC230(entity));
        return -1;
    }
    // The binding requires a numeric time argument.
    vm = reinterpret_cast<VM*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)vm)));
    float offset;
    auto& time = vm->args[3];
    if (time.type & 0x4000000)
        offset = time.type == 0x5000002 ? float(time.integer) : time.number;
    mode_1655B9644 = 3;
    index_1655B9660 = static_cast<volatile Entity*>(entity)->id;
    SoundName_14095B480(sound);
    offset_1655B9650 = offset;
    PushSound_1409A7890(function, 1, vm, sound, Dispatch_140956660(1));
    return 1;
}
} // namespace src_m3

// --- Merged from zqsl_emittime.cpp ---
namespace src_m4 {
using namespace ScriptNumeric;

namespace
{
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int Error_1410833A0(VM*, const char*, ...);
static FORCEINLINE void StringArgument(VM* vm, Value* arg, const char** text)
{
    if (arg->type != 0x08000010)
    {
        Value type;
        type.tag = 0x1000001;
        type.object = nullptr;
        TypeName_14109AED0(vm, arg, &type);
        Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
        *text = arg->stringObject + 64;
}

struct Player {
    byte pad[0x3f0];
    int team;
};
struct Entry {
    Player* player;
    int serial;
    byte pad[20];
};
struct Handle {
    u16 id, serial;
};
struct Vector { float x, y, z; };
extern "C" Handle local_14172E9CC;
extern "C" Entry entries_141F33F58[];
extern "C" bool Team_14082D8A0(int, int);
extern "C" int filter_1655B9648;
extern "C" Vector position_1655B9664;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int mode_1655B9644;
extern "C" float offset_1655B9650;
struct SoundEntry
{
    unsigned next;
    unsigned reserved;
    u64 nameHash;
    byte data[32];
};
extern "C" u32 g_SoundBuckets_14D4E0AE8[4096];
extern "C" SoundEntry* g_SoundEntries_14D4E4AE8;
extern "C" u64 g_SoundName_1655B9658;

static DECOMP_NOINLINE void SoundName_14095B480(const char* name)
{
    if (!*name)
    {
        g_SoundName_1655B9658 = 1;
        return;
    }

    u64 hash = 0xcbf29ce484222325ull;
    for (; *name; ++name)
    {
        byte c = byte(*name);
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c == '.')
            c = '_';
        hash = (hash * 0x100000001b3ull) ^ c;
    }
    SoundEntry* entry = &g_SoundEntries_14D4E4AE8[g_SoundBuckets_14D4E0AE8[hash & 4095]];
    while (entry->nameHash != hash)
    {
        if (!entry->next)
        {
            g_SoundName_1655B9658 = 2;
            return;
        }
        entry = &g_SoundEntries_14D4E4AE8[entry->next];
    }
    g_SoundName_1655B9658 = reinterpret_cast<u64>(&entry->nameHash);
}
extern "C" u64 Dispatch_140956660(int);
extern "C" void PushSound_1409A7890(const char*, int, VM*, const char*, u64);
static FORCEINLINE Player* Local()
{
    unsigned handle = *reinterpret_cast<unsigned*>(&local_14172E9CC);
    if (handle == ~0u)
        return nullptr;
    auto& entry = entries_141F33F58[u16(handle)];
    return entry.serial == static_cast<volatile Handle&>(local_14172E9CC).serial ? entry.player : nullptr;
}
}

// @decomp va=0x1409b5ca0 symbol=Hud_EmitWithOffset_1409B5CA0 status=cleaned name=Script::EmitSoundAtPositionWithTimeOffset subsys=hud_and_rui
extern "C" int Hud_EmitWithOffset_1409B5CA0(VM* vm)
{
    const char* function = "EmitSoundAtPositionWithTimeOffset";
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) - 1;
    if (count != 4)
    {
        Warning_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 4, count);
        return -1;
    }
    // The binding requires a local player and typed arguments for team, position, sound and offset.
    auto args = vm->args;
    int team;
    if (args[1].type & 0x4000000)
        team = args[1].type == 0x5000004 ? int(args[1].number) : args[1].integer;
    int filter = Team_14082D8A0(Local()->team, team);
    Vector position;
    if (args[2].type == 0x40000)
    {
        auto source = reinterpret_cast<float*>(&args[2]);
        position.x = source[1];
        position.y = source[2];
        position.z = source[3];
    }
    const char* sound;
    StringArgument(vm, args + 3, &sound);
    if (!*sound)
    {
        Warning_1408DDB70("%s: Sound name was empty string!\n", function);
        return -1;
    }
    float offset;
    auto& time = static_cast<volatile VM*>(vm)->args[4];
    if (time.type & 0x4000000)
        offset = time.type == 0x5000002 ? float(time.integer) : time.number;
    static_cast<volatile Vector&>(position_1655B9664).x = position.x;
    position_1655B9664.y = position.y;
    position_1655B9664.z = position.z;
    mode_1655B9644 = 1;
    SoundName_14095B480(sound);
    offset_1655B9650 = offset;
    filter_1655B9648 = filter;
    PushSound_1409A7890(function, 1, vm, sound, Dispatch_140956660(1));
    return 1;
}
} // namespace src_m4

// --- Merged from zqsl_tageffects.cpp ---
namespace src_m5 {
namespace
{
struct Effect
{
    int system, type;
    char name[32], secondary[32];
};
struct TimedEffect
{
    int system, type;
    float start, end;
    char name[32], secondary[32];
};
struct Sound
{
    int channel, type;
    float start, end;
    char name[64];
};
template<class T>
struct List
{
    T* memory;
    s64 capacity, growSize;
    int count;
};
struct Tag
{
    byte pad[0x68];
    List<TimedEffect> timed;
    List<Effect> effects;
    List<Sound> sounds;
};
struct Node
{
    int left, right, parent, color;
    const char* name;
    Tag* tag;
};
struct Tree
{
    bool (*less)(const char* const*, const char* const*);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
struct Group { byte reserved; bool dirty; byte pad[6]; Tree tree; };
struct Systems
{
    struct Methods
    {
        void* pad[8];
        void (*Precache)(Systems*, int, const char*, int, void*);
        int (*Find)(Systems*, const char*);
    }* methods;
};

extern "C"
{
    extern Group* g_Group_14D415130;
    extern Systems* g_Systems_14D414768;
    extern bool* g_Dirty_14D415058;
    void Error_1408DDB70(const char*, ...);
    Node* TreeLinks_140711EC0_W8(Tree*, int);
    int AddTag_1406EB2B0(const char*);
    char* CopyName_1411BD6D0(char*, const char*, size_t);
    void ModelFxGroup_Bind_1406EBA20();
}

static FORCEINLINE int FindTag(Group* group, const char* name)
{
    if (name)
    {
        Tree& tree = group->tree;
        int i = tree.root;
        const char* key = name;
        while (i != -1)
        {
            if (tree.less(&key, &tree.nodes[i].name))
                i = TreeLinks_140711EC0_W8(&tree, i)->left;
            else if (tree.less(&tree.nodes[i].name, &key))
                i = TreeLinks_140711EC0_W8(&tree, i)->right;
            else
                break;
        }
        i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(i));
        if (i != -1)
            return i;
    }
    return AddTag_1406EB2B0(name);
}

static FORCEINLINE int FindSystem(const char* name)
{
    if (name && *name)
    {
        int system = g_Systems_14D414768->methods->Find(g_Systems_14D414768, name);
        if (system != 0xffff)
            return system;
        Error_1408DDB70("Client: Missing precache for particle system \"%s\"!\n", name);
    }
    return 0;
}

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void* Reallocate(void* memory, size_t size) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE Allocator* GetMemory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

template<class T>
static FORCEINLINE void Grow(List<T>& list, s64 amount)
{
    if (list.growSize < 0)
        return;

    s64 requested = amount + list.capacity;
    s64 capacity = list.capacity;

    if (list.growSize)
    {
        capacity = requested - 1;
        u64 result;
        _addcarry_u64(0, list.growSize - capacity % list.growSize, capacity, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        if (capacity < requested)
        {
            do { capacity *= 2; } while (capacity < requested);
            _ReadWriteBarrier();
        }
    }
    if (capacity < requested)
    {
        if (!capacity && requested < 0)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    list.capacity = capacity;

    T*& storage = list.memory;
    if (storage)
    {
        list.memory = (T*)GetMemory()->Reallocate(storage, list.capacity * sizeof(T));
    }
    else
    {
        size_t size = capacity * sizeof(T);
        list.memory = (T*)GetMemory()->Allocate(size);
    }
}

template<class T>
static FORCEINLINE void Append(List<T>& list, const T& effect)
{
    int index = list.count;
    s64 amount = index + 1 - list.capacity;
    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    list.memory[index] = effect;
}
}

// @decomp va=0x1406eba80 symbol=AddTagEffect_1406EBA80 status=cleaned name=AddTagEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagEffect_1406EBA80(int type, const char* tag, const char* name, const char* sound)
{
    Group* group = g_Group_14D415130;
    if (!group)
    {
        Error_1408DDB70("Model fx group not set");
        return;
    }
    int index = FindTag(group, tag);
    g_Systems_14D414768->methods->Precache(g_Systems_14D414768, 0, name, -1, nullptr);
    alignas(16) Effect effect;
    CopyName_1411BD6D0(effect.name, name, sizeof(effect.name));
    effect.name[31] = 0;
    CopyName_1411BD6D0(effect.secondary, sound, sizeof(effect.secondary));
    effect.secondary[31] = 0;
    effect.system = FindSystem(name);
    effect.type = type;
    bool* dirty = g_Dirty_14D415058;
    if (type == -1)
        dirty[1] = true;
    *dirty = true;
    Append(g_Group_14D415130->tree.nodes[index].tag->effects, effect);
    ModelFxGroup_Bind_1406EBA20();
}

// @decomp va=0x1406ec070 symbol=AddTagTimedEffect_1406EC070 status=cleaned name=AddTagTimedEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagTimedEffect_1406EC070(int type, const char* tag, const char* name, float start, float end, const char* sound)
{
    Group* group = g_Group_14D415130;
    if (!group)
    {
        Error_1408DDB70("Model fx group not set");
        return;
    }
    int index = FindTag(group, tag);
    g_Systems_14D414768->methods->Precache(g_Systems_14D414768, 0, name, -1, nullptr);
    alignas(16) TimedEffect effect;
    CopyName_1411BD6D0(effect.name, name, sizeof(effect.name));
    effect.name[31] = 0;
    CopyName_1411BD6D0(effect.secondary, sound, sizeof(effect.secondary));
    effect.secondary[31] = 0;
    effect.start = start;
    effect.end = end;
    effect.system = FindSystem(name);
    effect.type = type;
    Append(g_Group_14D415130->tree.nodes[index].tag->timed, effect);
    *g_Dirty_14D415058 = true;
    ModelFxGroup_Bind_1406EBA20();
}

// @decomp va=0x1406ebda0 symbol=AddTagSound_1406EBDA0 status=cleaned name=AddTagSound subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagSound_1406EBDA0(int type, const char* tag, const char* name, int channel, float start, float end)
{
    Group* group = g_Group_14D415130;
    if (!group)
    {
        Error_1408DDB70("Model fx group not set");
        return;
    }
    int index = FindTag(group, tag);
    alignas(16) Sound effect;
    CopyName_1411BD6D0(effect.name, name, sizeof(effect.name));
    effect.name[63] = 0;
    effect.start = start;
    effect.end = end;
    effect.type = type;
    effect.channel = channel;
    bool* dirty = g_Dirty_14D415058;
    if (type == -1)
        dirty[1] = true;
    *dirty = true;
    Append(g_Group_14D415130->tree.nodes[index].tag->sounds, effect);
    ModelFxGroup_Bind_1406EBA20();
}
} // namespace src_m5

// --- Merged from zqsp_chatlist.cpp ---
namespace src_m6 {
namespace
{
struct CHorizontalCommunityChatRoomList
{
    struct Methods { void* slots[1]; }* methods;
    byte base[0x108 - 8];
    byte flags;
    byte base2[0x2d3 - 0x109];
    byte selection[60];
    int count;
    byte pad[0x338 - 0x314];
    int textures[6];
    int active, selected;
    int state;
    bool enabled, pending;
    byte pad2[2];
    byte index;
    byte gap[0x798 - 0x361];
    void* owner;
    bool broadcast;
};
struct Surface
{
    struct Methods
    {
        void* pad[40];
        void (*SetTexture)(Surface*, int, const char*, int, bool);
        void* gap[11];
        int (*CreateTexture)(Surface*, bool);
    }* methods;
};
static_assert(offsetof(CHorizontalCommunityChatRoomList, textures)==0x338, "chat textures");
extern "C" Surface* Surface_14D40B3B0;
extern "C" void PanelInit_14049E5B0(CHorizontalCommunityChatRoomList*, void*, const char*);
extern "C" CHorizontalCommunityChatRoomList::Methods Methods_141486668;

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" void* CreateCHorizontalCommunityChatRoomList_140930D10();
static bool g_MessagesRegistered_1696E9B94;
static bool g_AnimationsRegistered_1696E9B85;
static bool g_VariablesRegistered_1696E98AC;
}

// @decomp va=0x140933b70 symbol=ConstructCHorizontalCommunityChatRoomList_140933B70 status=cleaned name=CHorizontalCommunityChatRoomList_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE CHorizontalCommunityChatRoomList* ConstructCHorizontalCommunityChatRoomList_140933B70(CHorizontalCommunityChatRoomList* self)
{
    PanelInit_14049E5B0(self, nullptr, nullptr);
    self->methods = &Methods_141486668;

    if (!g_MessagesRegistered_1696E9B94)
    {
        g_MessagesRegistered_1696E9B94 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHorizontalCommunityChatRoomList");
        entry->factory = CreateCHorizontalCommunityChatRoomList_140930D10;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "EditablePanel");
    }

    if (!g_AnimationsRegistered_1696E9B85)
    {
        g_AnimationsRegistered_1696E9B85 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHorizontalCommunityChatRoomList");
        entry->factory = CreateCHorizontalCommunityChatRoomList_140930D10;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "EditablePanel");
    }

    if (!g_VariablesRegistered_1696E98AC)
    {
        g_VariablesRegistered_1696E98AC = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHorizontalCommunityChatRoomList");
        entry->factory = CreateCHorizontalCommunityChatRoomList_140930D10;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "EditablePanel");
    }

    Surface* surface = Surface_14D40B3B0;
    for (int i = 0; i < 7; ++i)
        *reinterpret_cast<__unaligned u64*>(self->selection + 8 * i) = 0;
    *reinterpret_cast<__unaligned int*>(self->selection + 56) = 0;
    self->count = 0;
    *reinterpret_cast<__unaligned int*>(self->selection) = -1;
    self->textures[0] = surface->methods->CreateTexture(surface, false);
    self->textures[1] = Surface_14D40B3B0->methods->CreateTexture(Surface_14D40B3B0, false);
    self->textures[2] = Surface_14D40B3B0->methods->CreateTexture(Surface_14D40B3B0, false);
    self->textures[3] = Surface_14D40B3B0->methods->CreateTexture(Surface_14D40B3B0, false);
    self->textures[4] = Surface_14D40B3B0->methods->CreateTexture(Surface_14D40B3B0, false);
    self->textures[5] = Surface_14D40B3B0->methods->CreateTexture(Surface_14D40B3B0, false);

    int first = self->textures[0];
    self->index = 0;
    self->active = -1;
    self->selected = -1;
    self->enabled = true;
    self->pending = false;
    self->state = 0;
    self->owner = nullptr;
    self->broadcast = false;
    surface->methods->SetTexture(surface, first, "ui/menu/scoreboard/sb_icon_voip_mute", 1, true);
    surface->methods->SetTexture(surface, self->textures[1], "ui/menu/scoreboard/sb_icon_voip_talk", 1, true);
    surface->methods->SetTexture(surface, self->textures[2], "ui/menu/scoreboard/sb_icon_voip_default", 1, true);
    surface->methods->SetTexture(surface, self->textures[3], "rui/menu/common/lobby_icon_owner", 1, true);
    surface->methods->SetTexture(surface, self->textures[4], "rui/menu/common/lobby_icon_admin", 1, true);
    surface->methods->SetTexture(surface, self->textures[5], "rui/menu/common/lobby_icon_broadcasting", 1, true);
    self->flags |= 8;
    return self;
}
} // namespace src_m6

// --- Merged from zqsp_findcone.cpp ---
namespace src_m7 {
namespace
{
using ScriptBinding::Value;
using ScriptBinding::VM;
using ScriptBinding::SQTypeTag;
struct Entity { void** methods; };
struct Player { byte pad[0x2240]; byte* data; };
struct Weapon { byte pad[0x1ab0]; float range, angle; };
struct Vector { float x, y, z; };
struct Hit
{
    Entity* entity;
    Vector position;
    int index;
    bool visible;
    Vector normal;
    int group;
};
struct Hits { Hit values[10]; s64 count; };
// The shared cone query leaves argument slot nine unused.
struct Unused {};
extern "C"
{
    extern SQTypeTag EntityTag_141F30CF0;
    // Keep the generic type-tag argument available to other bindings under LTCG.
    __declspec(dllexport) void* CastMeleeObject(VM* vm, const Value* object, SQTypeTag* tag)
    {
        return ScriptBinding::CastType(vm, object, tag);
    }
    extern u32 TypeOffset_1423880E0;
    extern int Type_142395008, Entity_142395048, Position_142394F98, Index_142394FB8;
    extern int Visible_142395028, Normal_142394FD8, Group_142394F78;
    void Warn_1408DDB70(const char*, ...);
    void Eye_140858710(Player*, Vector*, bool);
    void Aim_140858E70(Player*, Vector*);
    void ConeQuery_1408B8C80(Vector*, Vector*, float, float, Player**, int, u32, int, Unused, void*, Hits*);
    // Forward all live arguments while allowing LTCG to omit the unused slot.
    static DECOMP_NOINLINE void Find_1408B8C80(Vector* start, Vector* dir, float range, float angle,
        Player** ignore, int n, u32 mask, int group, Unused, void* filter, Hits* hits)
    {
        ConeQuery_1408B8C80(start, dir, range, angle, ignore, n, mask, group, {}, filter, hits);
    }
    __declspec(dllexport) void DispatchMeleeCone(Vector* start, Vector* dir, float range, float angle,
        Player** ignore, int n, u32 mask, int group, void* filter, Hits* hits)
    {
        Find_1408B8C80(start, dir, range, angle, ignore, n, mask, group, {}, filter, hits);
        _ReadWriteBarrier();
    }
    void Array_141062040(VM*, int);
    void Table_141063280(VM*, int);
    void PushEntity_1405A8EB0(VM*, Entity*);
    void Field_1410633B0(VM*, int);
    void Vector_141061D30(VM*, Vector*);
    void Integer_141061C70(VM*, int);
    void Bool_141061CD0(VM*, bool);
    void Append_1410621F0(VM*, int);
}
}

static FORCEINLINE int Query(Player* player, Vector& eye, Vector& aim, float range, float angle, VM* vm)
{
    Player* ignore = player;
    Hits hits;
    hits.count = 0;
    Find_1408B8C80(&eye, &aim, range, angle * 0.017453292f,
                   &ignore, 1, 0x46404033, 2, {}, nullptr, &hits);
    Array_141062040(vm, 0);
    s64 count = hits.count;
    for (int i = 0; i < count; ++i)
    {
        Hit& hit = hits.values[i];
        Table_141063280(vm, Type_142395008);
        PushEntity_1405A8EB0(vm, hit.entity);
        Field_1410633B0(vm, Entity_142395048);
        Vector_141061D30(vm, &hit.position);
        Field_1410633B0(vm, Position_142394F98);
        Integer_141061C70(vm, hit.index);
        Field_1410633B0(vm, Index_142394FB8);
        Bool_141061CD0(vm, hit.visible);
        Field_1410633B0(vm, Visible_142395028);
        Vector_141061D30(vm, &hit.normal);
        Field_1410633B0(vm, Normal_142394FD8);
        Integer_141061C70(vm, hit.group);
        Field_1410633B0(vm, Group_142394F78);
        Append_1410621F0(vm, -2);
    }
    return 1;
}

// @decomp va=0x1408ba1e0 symbol=FindMeleeTargets_1408BA1E0 status=cleaned name=Client_PlayerMelee_FindVisibleEntitiesInCone subsys=client_entities
extern "C" DECOMP_NOINLINE int FindMeleeTargets_1408BA1E0(VM* vm)
{
    const char* name = "Client_PlayerMelee_FindVisibleEntitiesInCone";
    if (vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54) != 3)
    {
        Warn_1408DDB70("%s: Expected two arguments (titanPlayer, meleeWeapon)", name);
        return -1;
    }
    union { Value arg; Vector aim; };
    arg = vm->args[1];
    Entity* entity = static_cast<Entity*>(ScriptBinding::CastType(vm, &arg, &EntityTag_141F30CF0));
    Player* player = entity ? reinterpret_cast<Player* (*)(Entity*)>(entity->methods[0x550 / 8])(entity) : nullptr;
    if (!player)
    {
        Warn_1408DDB70("%s: titanPlayer parameter is not a player entity or null", name);
        return -1;
    }
    int type = *reinterpret_cast<int*>(player->data + TypeOffset_1423880E0);
    if (type != 1 && type != 3)
    {
        Warn_1408DDB70("%s: titanPlayer parameter is not a titan", name);
        return -1;
    }
    arg = vm->args[2];
    entity = static_cast<Entity*>(ScriptBinding::CastType(vm, &arg, &EntityTag_141F30CF0));
    Weapon* weapon = entity ? reinterpret_cast<Weapon* (*)(Entity*)>(entity->methods[0x608 / 8])(entity) : nullptr;
    if (!weapon)
    {
        Warn_1408DDB70("%s: meleeWeapon parameter is not a weapon or null", name);
        return -1;
    }
    Vector eye;
    Eye_140858710(player, &eye, true);
    Aim_140858E70(player, &aim);
    return Query(player, eye, aim, weapon->range, weapon->angle, vm);
}
} // namespace src_m7
