// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_instance.h"
#include "vscript/script_numeric.h"

// --- Merged from sw4_datatable_message_large.cpp ---
namespace src_u0 {
// Server script validate data table.

namespace DataTableMessage
{
struct RecipientFilter
{
    virtual ~RecipientFilter() {}
    virtual bool IsReliable() const = 0;
    virtual bool IsBroadcast() const = 0;
    virtual bool IsInitMessage() const = 0;
    virtual int GetRecipientCount() const = 0;
    virtual int GetRecipientIndex(int) const = 0;
    virtual bool IsRecipientReliable(int) const = 0;
};

struct NetMessage
{
    virtual ~NetMessage() {}
    virtual void SetChannel(void*) = 0;
    virtual void SetReliable(bool) = 0;
    virtual bool Process() = 0;
    virtual bool ReadFromBuffer(void*) = 0;
    virtual bool WriteToBuffer(void*) = 0;
    virtual bool IsReliable() const = 0;
};

struct ClientSlot
{
    byte pad[0x3b0];
    int signonState;
    byte reserved[0x4a4c0 - 0x3b4];
};

extern "C" byte g_SignonBuffer_16073AEF0[];
extern "C" ClientSlot g_Clients_16073B200[];
extern "C" int g_MaxClients_16073B1BC;
extern "C" bool WriteMessage_140350F50(NetMessage*, void*);
extern "C" void Warning_140295820(const char*, ...);
extern "C" bool SendMessage_140302BC0(ClientSlot*, NetMessage*, bool, bool, bool);

static DECOMP_NOINLINE void SV_BroadcastMessage_140312760(void*, NetMessage* message, RecipientFilter* filter)
{
    if (filter->IsInitMessage())
    {
        if (!WriteMessage_140350F50(message, g_SignonBuffer_16073AEF0))
            Warning_140295820("SV_BroadcastMessage: Init message would overflow signon buffer!\n");
        return;
    }

    message->SetReliable(filter->IsReliable());
    int count = filter->GetRecipientCount();
    for (int i = 0; i < count; ++i)
    {
        int slot = filter->GetRecipientIndex(i) - 1;
        if (slot < 0 || slot >= g_MaxClients_16073B1BC)
            continue;
        ClientSlot* client = &g_Clients_16073B200[slot];
        if (client->signonState < 3)
            continue;
        if (!SendMessage_140302BC0(client, message, filter->IsRecipientReliable(i), false, false))
            message->IsReliable();
    }
}

struct Message
{
    void* table;
    int group;
    bool reliable;
    void* channel;
    void* reserved;
    u64 id;
    char path[512];
};
struct SingleRecipient { void* table; int player; bool reliable; };
extern byte messageMethods_141344490[], filterMethods_141348D78[];
extern u64 AlignedKey_14046CD60(const char*);
extern u64 UnalignedKey_14046CD70(const char*);
extern byte* FindAsset_140442170(u64);
extern void Error_1408DDB70(const char*, ...);

static FORCEINLINE bool HasPrefix(const char* path)
{
    const char* prefix = "datatable/";
    intptr_t delta = intptr_t(path) - intptr_t(prefix);
    size_t n = 10;
    while (n--)
    {
        int a = prefix[delta];
        int b = *prefix++;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b)
                return false;
        }
        if (!a)
            break;
    }
    return true;
}

static FORCEINLINE void CopyPath(char* buffer, const char* name)
{
    size_t i = 0;
    while ((buffer[i] = name[i]) != 0)
    {
        if (++i == 512)
        {
            buffer[511] = 0;
            char* last = buffer + 510;
            u32 count = 0;
            while ((static_cast<byte>(*(last - count)) & 0xc0) == 0x80)
                ++count;
            char* lead = last - count;
            if (count != ((0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3))
                *lead = 0;
            break;
        }
    }
}

}
using namespace DataTableMessage;

// @decomp va=0x140e49040 symbol=Script_ValidateDataTable_140E49040 status=cleaned name=Script_ValidateDataTable subsys=server_and_world
extern "C" DECOMP_NOINLINE void Script_ValidateDataTable_140E49040(byte* player, const char* name)
{
    using IsPlayer = bool (*)(byte*);
    if (!player || !(*reinterpret_cast<IsPlayer**>(player))[93](player))
    {
        Error_1408DDB70("%s has no player", "Script_ValidateDataTable");
        return;
    }
    Message message;
    message.group = 0;
    message.reliable = true;
    message.channel = nullptr;
    message.id = 0;
    message.path[0] = 0;
    message.table = messageMethods_141344490;
    if (HasPrefix(name))
    {
        auto key = ((uintptr_t(name) & 3) ? UnalignedKey_14046CD70 : AlignedKey_14046CD60)(name);
        if (key)
        {
            if (byte* asset = FindAsset_140442170(key))
            {
                CopyPath(message.path, name);
                message.id = *reinterpret_cast<u64*>(asset + 0x18);
                SingleRecipient filter;
                filter.table = filterMethods_141348D78;
                filter.player = *reinterpret_cast<short*>(player + 0x58);
                filter.reliable = true;
                SV_BroadcastMessage_140312760(nullptr, reinterpret_cast<NetMessage*>(&message),
                                              reinterpret_cast<RecipientFilter*>(&filter));
                return;
            }
        }
    }
    Error_1408DDB70("ValidateDataTable: Could not find data table %s", name);
}
} // namespace src_u0

// --- Merged from sw4_linked_entities_large.cpp ---
namespace src_u1 {
// Server get linked entities.

namespace LinkedEntities
{
using namespace ScriptBinding;
extern byte names_1657893A8[];
extern const char* Intern_14047BD30(void*, const char*);
struct Entry { const char* key; byte* first; };
struct Bucket
{
    Entry* data;
    s64 capacity, grow;
    int count;
};
struct Table
{
    Bucket* buckets;
    s64 capacity, grow;
    u32 count;
    byte reserved[6];
    bool powerOfTwo;
    u32 mask;
};
extern Table entities_165C55790;
extern u32 mix_141314AA0[256];

static DECOMP_NOINLINE bool Lookup_140D87200(Table*, const Entry& search, int* bucket, int* offset)
{
    Table* map = &entities_165C55790;
    uintptr_t key = reinterpret_cast<uintptr_t>(search.key ? search.key : "");
    u32 low = u32(key), high = u32(key >> 32);
    u32 hash = mix_141314AA0[byte(low >> 8)];
    hash = mix_141314AA0[hash ^ byte(low >> 24)];
    hash = mix_141314AA0[hash ^ byte(low >> 16)];
    hash = mix_141314AA0[hash ^ byte(low >> 8)];
    hash = mix_141314AA0[hash ^ byte(low)];
    hash = mix_141314AA0[hash ^ byte(high >> 24)];
    hash = mix_141314AA0[hash ^ byte(high >> 16)];
    hash = mix_141314AA0[hash ^ byte(high >> 8)];
    hash = (hash << 8) | mix_141314AA0[hash ^ byte(high)];
    *bucket = map->powerOfTwo ? hash & map->mask : hash % map->count;
    const Bucket& items = map->buckets[*bucket];
    int i = 0;
    while (i < items.count && items.data[i].key != search.key)
        ++i;
    if (i == items.count)
        return false;
    *offset = i;
    return true;
}

static FORCEINLINE byte* Lookup(const char* key)
{
    key = key && *key ? key : nullptr;
    Entry search = { key };
    int bucket, offset = 0;
    if (!Lookup_140D87200(&entities_165C55790, search, &bucket, &offset))
        return nullptr;
    u32 index = (u32(bucket) << 16) | offset;
    if (index == ~0u)
        return nullptr;
    return entities_165C55790.buckets[index >> 16].data[u16(index)].first;
}

extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE const char* Name(VM* vm, int index)
{
    const char* result = nullptr;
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
    }
    else
        result = arg.stringObject + 0x40;
    return result;
}
}
using namespace LinkedEntities;


// @decomp va=0x140e46f20 symbol=GetLinkedEntities_140E46F20 status=cleaned name=GetLinkedEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetLinkedEntities_140E46F20(VM* vm)
{
    const char* name = Name(vm, 1);
    NewArray_141062040(vm, 0);
    const char* key = Intern_14047BD30(names_1657893A8, name);
    byte* entity = Lookup(key);
    while (entity)
    {
        if (!(u8(*reinterpret_cast<u32*>(entity + 0xd8) >> 6) & 1))
        {
            Value* instance = GetInstance_140B5EB70(entity);
            if (!instance)
                continue;
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
        entity = *reinterpret_cast<byte**>(entity + 0x588);
    }
    return 1;
}
} // namespace src_u1

// --- Merged from sw4_map_script_large.cpp ---
namespace src_u2 {
// Server CVScriptServerGameSystem helper: server map init.

namespace ServerMap
{
using namespace ScriptNumeric;
struct System
{
    byte pad[0x18];
    float time;
    bool active, pending;
};
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad1[0x70 - 0x14];
    int loadType;
};
struct Script
{
    void* methods;
    VM* vm;
    byte pad[0x28];
    int context;
};
struct Callback { Value value; int flags; };
struct Entry
{
    const char* name;
    const char* signature;
    bool enabled;
    Callback* callback;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};
extern Globals* globals_14D4EC368;
extern Script* script_14D4EA680;
extern Allocator* allocator_14D40B538;
extern Allocator* CreateAllocator_140462930();
extern bool restricted_14D4EBF1A;
extern int Lookup_141063F90(VM*, const char*, Value*, const char*);
extern Value* Resolve_14105AAD0(Value*, VM*, const char*, void*);
extern void Release_140B34440(byte*, Value*);
extern Value null_142348B20;

static DECOMP_NOINLINE void Bind_140C6FC90(Script*, Entry* entries, int count)
{
    auto script = script_14D4EA680;
    const bool restricted = restricted_14D4EBF1A && script->context != 2;
    for (int i = 0; i < count; ++i)
    {
        Entry& entry = entries[i];
        Callback* callback = nullptr;
        if (!restricted || entry.enabled)
        {
            VM* vm = script->vm;
            Value value;
            if (Lookup_141063F90(vm, entry.name, &value, entry.signature) < 0)
            {
                Value result;
                value = *Resolve_14105AAD0(&result, vm, entry.name, nullptr);
                if (value.type != 0x8000100)
                {
                    if (value.type & 0x8000000)
                        Release_140B34440(reinterpret_cast<byte*>(vm->shared) + 0x4050, &value);
                    value = null_142348B20;
                }
            }
            if (value.type != 0x1000001)
            {
                if (!allocator_14D40B538)
                    allocator_14D40B538 = CreateAllocator_140462930();
                callback = static_cast<Callback*>(allocator_14D40B538->Allocate(sizeof(Callback)));
                callback->value = value;
                callback->flags = 0;
            }
        }
        entry.callback = callback;
    }
}

struct Context { byte pad[0x14]; float time; };
extern Context* contexts_14131FFD0[];
extern Entry common_141725BC0[54], server_141729030[82];
extern u64 state_1695075D8;
extern byte buffer_169509820[8000];
struct Settings { int values[5]; };
struct Group { Settings settings; byte pad[0x108 - 20]; };
extern Group groups_1695091F0[5];
extern Settings defaults_16950CFC0[5];
extern void* Clear_14119FFD0(void*, int, size_t);
extern void* Find_141055900(Script*, const char*, const char*, bool);
extern void Warning_140464C60(const char*, ...);
extern bool Run_1410559F0(Script*, const char*);
extern int registration_1427B6928;
struct Manager
{
    struct Methods
    {
        void* pad[56];
        void (*Finish)(Manager*, int, bool);
        void* reserved;
        void (*Begin)(Manager*, int, bool);
    }* methods;
};
extern Manager* manager_14D40B328;
}
using namespace ServerMap;

// @decomp va=0x140e51750 symbol=ServerMapInit_140E51750 status=cleaned name=CVScriptServerGameSystem::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerMapInit_140E51750(System* self)
{
    self->time = -3.402823466e38f;
    self->active = false;
    self->pending = false;
    auto script = script_14D4EA680;
    auto index = *reinterpret_cast<int*>(reinterpret_cast<byte*>(script->vm->shared) + 0x4430);
    contexts_14131FFD0[index]->time = globals_14D4EC368->time;
    if (globals_14D4EC368->loadType == 1)
    {
        Bind_140C6FC90(script, common_141725BC0, 54);
        Bind_140C6FC90(script, server_141729030, 82);
        return;
    }

    state_1695075D8 = 0;
    Clear_14119FFD0(buffer_169509820, 0, sizeof(buffer_169509820));
    Clear_14119FFD0(groups_1695091F0, 0, sizeof(groups_1695091F0));
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            groups_1695091F0[i].settings.values[j] = defaults_16950CFC0[i].values[j];

    if (Find_141055900(script, "ClientCodeCallback_MapSpawn", "void functionref()", false))
        Warning_140464C60("Found ClientCodeCallback_MapSpawn in server script. Did you mean CodeCallback_MapSpawn?");
    Run_1410559F0(script_14D4EA680, "CodeCallback_PreMapInit");
    bool spawned = Run_1410559F0(script_14D4EA680, "CodeCallback_MapSpawn");
    if (spawned)
    {
        Run_1410559F0(script_14D4EA680, "CodeCallback_MapInit");
        Run_1410559F0(script_14D4EA680, "CodeCallback_MyScriptInit");
        Run_1410559F0(script_14D4EA680, "CodeCallback_MatchSettingsLocked");
    }
    if (registration_1427B6928 == 2)
        registration_1427B6928 = 4;
    if (spawned)
    {
        Bind_140C6FC90(script_14D4EA680, common_141725BC0, 54);
        Bind_140C6FC90(script_14D4EA680, server_141729030, 82);
    }
    manager_14D40B328->methods->Begin(manager_14D40B328, 1, true);
    manager_14D40B328->methods->Finish(manager_14D40B328, 1, true);
}
} // namespace src_u2

// --- Merged from sw4_script_names_large.cpp ---
namespace src_u3 {
// Server get ent array by script name.

namespace ScriptNames
{
using namespace ScriptBinding;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern byte lock_14271F1C8[];
extern u8* entities_14271F1F0[];
extern s64 count_14279F1F0;
static DECOMP_NOINLINE u8* FindByScriptName_140B87050(void*, const char* name, int* index)
{
    EnterCriticalSection(lock_14271F1C8);
    u8* result = nullptr;
    for (int i = *index + 1; i < count_14279F1F0; ++i)
    {
        u8* entity = entities_14271F1F0[i];
        if (!strncmp(name, reinterpret_cast<const char*>(entity + 0x248), 260))
        {
            *index = i;
            result = entity;
            break;
        }
    }
    LeaveCriticalSection(lock_14271F1C8);
    return result;
}
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE const char* Name(VM* vm, int index)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name{};
        name.tag = 0x1000001;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return nullptr;
    }
    return arg.stringObject + 0x40;
}
static FORCEINLINE void Append(VM* vm, u8* entity)
{
    Value* instance = GetInstance_140B5EB70(entity);
    if (!instance)
        return;
    Value value = *instance;
    RefCounted* object = value.object;
    u32 refs = value.type & 0x08000000;
    if (refs)
        ++object->refs;
    const u32 index = vm->top++;
    Value* slot = vm->stack + index;
    if (refs)
        ++object->refs;
    ReplaceSlot(*slot, value);
    if (refs && !--object->refs)
        object->Release();
    Append_1410621F0(vm, -2);
}
}
using namespace ScriptNames;

// @decomp va=0x140e46620 symbol=GetEntArrayByScriptName_140E46620 status=cleaned name=GetEntArrayByScriptName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetEntArrayByScriptName_140E46620(VM* vm)
{
    auto name = Name(vm, 1);
    if (!name || !*name)
    {
        Error_1408DDB70("GetEntArrayByScriptName: Empty or null string given.\n");
        return 0;
    }
    NewArray_141062040(vm, 0);
    int index = -1;
    while (auto entity = FindByScriptName_140B87050(entities_14271F1F0, name, &index))
    {
        if (!(u8(*reinterpret_cast<u32*>(entity + 0xd8) >> 6) & 1))
            Append(vm, entity);
    }
    return 1;
}
} // namespace src_u3
