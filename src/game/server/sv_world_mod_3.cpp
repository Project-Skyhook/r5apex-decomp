// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "vscript/script_instance.h"
#include "tier0/platform.h"
#include "vscript/script_numeric.h"

// --- Merged from zqnt_propents.cpp ---
namespace src_m0 {
namespace PropEntityArray
{
using namespace ScriptBinding;

struct Entry
{
    byte* entity;
    u32 serial;
    byte pad[36];
};
extern Entry entities_14241F1A8[];
struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = entities_14241F1A8[index()];
        return slot.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(value >> 16)) ? slot.entity : nullptr;
    }
};
struct Link
{
    int id;
    Handle handle;
};
struct Prop
{
    byte pad[0x12f8];
    int count;
    Link* links;
};

extern Value null_142348B20;

extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" int SetMember_141064490(VM*);
}
using namespace PropEntityArray;

// @decomp va=0x140df9060 symbol=GetPropEntities_140DF9060 status=cleaned name=GetPropEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetPropEntities_140DF9060(Prop* prop, VM* vm)
{
    NewArray_141062040(vm, prop->count);
    for (int i = 0; i < prop->count; ++i)
    {
        Link* link = i >= 0 && i < prop->count ? prop->links + i : nullptr;
        byte* entity = Handle{link->handle.value}.Get();
        Value key;
        key.tag = 0x05000002;
        key.object = nullptr;
        key.integer = i;
        u32 keySlot = vm->top++;
        ReplaceSlot(vm->stack[keySlot], key);
        if (entity)
        {
            Value* instance = GetInstance_140B5EB70(entity);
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
        }
        else
        {
            const u32 index = vm->top++;
            Value& slot = vm->stack[index];
            if (null_142348B20.type & 0x08000000)
                ++null_142348B20.object->refs;
            ReplaceSlot(slot, null_142348B20);
        }
        SetMember_141064490(vm);
    }
    return 1;
}
} // namespace src_m0

// --- Merged from zqnt_serverrec.cpp ---
namespace src_m1 {
namespace
{
struct MemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
};

extern "C" MemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" MemAlloc* g_pMemAlloc_14D40B538;
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* WeaponLimits_Init_140FCBA60(void*);
extern "C" void ResetServerRecord_140C73860(u8*);

template<int count>
static DECOMP_FORCEINLINE void ResetIndices(u8* data)
{
    *reinterpret_cast<u16*>(data) = 0xffff;
    ResetIndices<count - 1>(data + 8);
}

template<>
DECOMP_FORCEINLINE void ResetIndices<0>(u8*) {}
}

// @decomp va=0x140c72bc0 symbol=AllocateServerRecord_140C72BC0 status=cleaned name=AllocateServerRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* AllocateServerRecord_140C72BC0()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();

    constexpr size_t recordSize = 0x580a8;
    auto record = static_cast<u8*>(g_pMemAlloc_14D40B538->Alloc(recordSize));
    if (record)
    {
        Clear_14119FFD0(record, 0, recordSize);
        WeaponLimits_Init_140FCBA60(record + 0x33c);
        WeaponLimits_Init_140FCBA60(record + 0x4dc);
        record[0x67c] = 1;
        u8* buffer;
        _ReadWriteBarrier();
        _addcarry_u64(0, 0x570a5, reinterpret_cast<u64>(record), reinterpret_cast<u64*>(&buffer));
        _ReadWriteBarrier();
        *reinterpret_cast<u16*>(record + 0x14e8) = 0xffff;
        ResetIndices<32>(record + 0x2456);
        *reinterpret_cast<u16*>(record + 0x455e) = 0xffff;
        *reinterpret_cast<u16*>(record + 0x4568) = 0xffff;
        *reinterpret_cast<u16*>(record + 0x4572) = 0xffff;
        record[0x570a4] = 0;
        Clear_14119FFD0(buffer, 0, 0x7ff);
        record[0x578a4] = 0;
        Clear_14119FFD0(record + 0x578a5, 0, 0x7ff);
    }
    else
        record = nullptr;
    ResetServerRecord_140C73860(record);
    return record;
}
} // namespace src_m1

// --- Merged from zqnt_worldfactory.cpp ---
namespace src_m2 {
namespace WorldFactory
{
using Word = unsigned __int64;
struct CopyData { Word id; unsigned size; const void* data; };
extern "C" __declspec(dllimport) void* FindWindowA(const char*, const char*);
extern "C" __declspec(dllimport) __int64 SendMessageA(void*, unsigned, Word, __int64);

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern Allocator* allocator_14D40B538;
extern Allocator* GetAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = GetAllocator_140462930();
    return allocator_14D40B538;
}

struct Base { void* table; byte pad[0x38]; };
struct Networkable { void* methods; };
struct World : Base, Networkable { byte fields[0xc90 - 0x48]; };
extern void* Clear_14119FFD0(void*, int, size_t);
extern World* Construct_140E560D0(void*);
extern bool Init_140CE4CD0(World*, const char*);
extern void* worldTable_14154FEE0[];
extern int state_165C56478;
struct Server { byte pad[0x8021]; bool active; };
extern Server* server_141724338;
extern void Shutdown_140BCA5B0();
extern World* world_14D4ECEF8;
extern void* networks_14D4ECF00[5];
extern void DestroyNetwork_140F44320(void*);
extern void BaseDtor_140CE49C0(World*);

static FORCEINLINE void Destroy(World* entity)
{
    entity->table = worldTable_14154FEE0;
    void* wnd = FindWindowA("Worldcraft_ShellMessageWnd", "Worldcraft_ShellMessageWnd");
    if (wnd)
    {
        CopyData msg;
        msg.data = "session_end";
        msg.size = sizeof("session_end");
        msg.id = 0;
        SendMessageA(wnd, 0x4a, 0, reinterpret_cast<__int64>(&msg));
    }
    Server* server = server_141724338;
    state_165C56478 = 0;
    Shutdown_140BCA5B0();
    server->active = false;
    void** p = networks_14D4ECF00;
    world_14D4ECEF8 = nullptr;
    for (size_t count = 5; count; --count, ++p)
    {
        auto network = *p;
        if (network)
        {
            DestroyNetwork_140F44320(network);
            Memory()->Free(network);
            *p = nullptr;
        }
    }
    BaseDtor_140CE49C0(entity);
    Memory()->Free(entity);
}
}
using namespace WorldFactory;

// @decomp va=0x140e56c50 symbol=CreateWorld_140E56C50 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateWorld_140E56C50(void*, const char* name)
{
    void* storage = Memory()->Allocate(sizeof(World));
    Clear_14119FFD0(storage, 0, sizeof(World));
    auto entity = storage ? Construct_140E560D0(storage) : nullptr;
    if (!Init_140CE4CD0(entity, name))
    {
        if (!entity)
            goto empty;
        Destroy(entity);
        return nullptr;
    }
    if (!entity)
    {
empty:
        _ReadWriteBarrier();
        return nullptr;
    }
    return static_cast<Networkable*>(entity);
}
} // namespace src_m2

// --- Merged from zqrd_allocworld.cpp ---
namespace src_m3 {
namespace
{
struct Record
{
    void* data[1];
    Record* prev;
    Record* next;
};
struct Block
{
    Block* next;
    ptrdiff_t count;
    Record records[1];
};
struct Iterator
{
    Block* block;
    ptrdiff_t index;
    FORCEINLINE Iterator(Block* b = nullptr, ptrdiff_t i = -1): block(b), index(i) {}
    FORCEINLINE bool operator==(const Iterator& rhs) const
    {
        return block == rhs.block && index == rhs.index;
    }
    FORCEINLINE bool Valid() const
    {
        return block && index >= 0 && index < block->count;
    }
    FORCEINLINE static Iterator First(Block* b)
    {
        return b ? Iterator(b, 0) : Iterator();
    }
    FORCEINLINE Iterator Next() const
    {
        if (!Valid())
            return Iterator();
        if (index + 1 < block->count)
            return Iterator(block, index + 1);
        return First(block->next);
    }
};
}

namespace
{
struct Store
{
    Block* head;
    void* pad[2];
    Record* first;
    Record* last;
    Record* free;
    size_t count;
    size_t reserved;
    Iterator end;
    Record* cached;

    FORCEINLINE Iterator Next() const
    {
        return end.Valid() ? end.Next() : Iterator::First(head);
    }
};
}


extern "C" __declspec(align(16)) Store g_Store_165C559C0;
extern "C" void Expand_140D87C20(int);
extern "C" int g_RecordFailures_16981D188;
extern "C" int g_BlockFailures_16981D194;

// @decomp va=0x140d87580 symbol=AllocRecord_140D87580 status=cleaned name=AllocRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE Record* AllocRecord_140D87580()
{
    Store* self = &g_Store_165C559C0;
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_140D87C20(1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_16981D194 < 10)
                    ++g_BlockFailures_16981D194;
                return nullptr;
            }
        }
        if (reinterpret_cast<uintptr_t>(next.block) + offsetof(Block, records) + next.index * sizeof(Record) == 0)
        {
            if (g_RecordFailures_16981D188 < 10)
                ++g_RecordFailures_16981D188;
            return nullptr;
        }
        self->end = next;
        record = !self->end.Valid() ? nullptr : &self->end.block->records[self->end.index];
        ++self->reserved;
    }
    else
    {
        self->free = record->next;
    }
    record->next = record;
    record->prev = record;
    _ReadWriteBarrier();
    return record;
}
} // namespace src_m3

// --- Merged from zqsl_serverdamage.cpp ---
namespace src_m4 {
namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);


struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Engine
{
    struct Methods
    {
        void* pad[73];
        const char* (*Parse)(Engine*, const char*, char*, int);
    }* methods;
};
extern "C" FileSystem* g_FS_14D4ECC48;
extern "C" Engine* g_Engine_14D4EC388;
extern "C" int g_FlagCount_16950CFB8;
extern "C" const char* g_DamageFlags_169509720[];
extern "C" const char* g_CodeNames_1417267E0[];
extern "C" unsigned g_CodeFlags_14D4E6F60[];
extern "C" byte g_StringPool_1657893A8[];
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" void Error_140464C60(const char*, ...);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

static FORCEINLINE int Upper(int c)
{
    return (unsigned)(c - 'a') <= 25 ? c - 32 : c;
}

static FORCEINLINE bool HasCodePrefix(const char* text)
{
    size_t count = 7;
    size_t index = 0;
    do
    {
        int a = text[index], b = "CODE_DF"[index];
        count = _mm_cvtsi128_si64(_mm_cvtsi64_si128(count - 1));
        ++index;
        if (a != b)
        {
            count = _mm_cvtsi128_si64(_mm_cvtsi64_si128(count));
            a = Upper(a);
            b = Upper(b);
            if (a != b)
                return false;
        }
        if (!a)
            break;
    } while (count);
    return true;
}

static FORCEINLINE const char* Parse(const char* input, char* token)
{
    return g_Engine_14D4EC388->methods->Parse(g_Engine_14D4EC388, input, token, 128);
}
}

// @decomp va=0x140c710a0 symbol=LoadDamageFlags_140C710A0 status=cleaned name=LoadDamageFlags subsys=server_and_world
extern "C" DECOMP_NOINLINE bool LoadDamageFlags_140C710A0()
{
    const char* filename = "scripts/damage/damageFlags.txt";
    g_FlagCount_16950CFB8 = 0;
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D4ECC48 + 1;
    if (!fs->table->Read(fs, filename, "game", &buffer, 0, 0, nullptr))
        Error_140464C60("Couldn't read '%s'!\n", filename);

    char token[128];
    const char* next = Parse((const char*)buffer.data, token);
    while (next)
    {
        if (g_FlagCount_16950CFB8 == 32)
            Error_140464C60("Exceeded max %d flags in '%s'.", 32, filename);
        const char* flag = *token ? Intern_14047BDA0(g_StringPool_1657893A8, token) : nullptr;
        g_DamageFlags_169509720[g_FlagCount_16950CFB8] = flag && *flag ? flag : nullptr;
        next = Parse(next, token);
        if (HasCodePrefix(token))
        {
            int i;
            for (i = 0; i < 4; ++i)
            {
                if (!CompareType((const byte*)token, (const byte*)g_CodeNames_1417267E0[i]))
                {
                    g_CodeFlags_14D4E6F60[i] = 1u << g_FlagCount_16950CFB8;
                    goto found;
                }
            }
            Error_140464C60("Invalid code flag '%s'", token);
        found:
            next = Parse(next, token);
        }
        ++g_FlagCount_16950CFB8;
    }
    bool loaded = g_FlagCount_16950CFB8 > 0;
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
    return loaded;
}
} // namespace src_m4

// --- Merged from zqsw_140c18360.cpp ---
namespace src_m5 {
// Server: allocates a script networked variable slot with category limit checks.

struct NetworkCategory
{
    int limit[5];
    int used[5];
    byte pad[264 - 40];
};
extern "C" NetworkCategory g_Categories_1695091F0[];
extern "C" const char* g_Names_14131B428[];
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140c18360 symbol=AllocateNetVar_140C18360 status=cleaned name=AllocateNetVar subsys=server_and_world
extern "C" DECOMP_NOINLINE int AllocateNetVar_140C18360(NetworkCategory* category, int slot, const char* name)
{
    int current = category->used[slot];
    int maximum = category->limit[slot];
    if (current >= maximum)
    {
        s64 index = category - g_Categories_1695091F0;
        Error_1408DDB70("Too many script networked %s in category \"%s\" (max %d, see console for list)", name, g_Names_14131B428[index], maximum);
        return -1;
    }
    category->used[slot] = current + 1;
    return current;
}
} // namespace src_m5

// --- Merged from zqsw_140c304f0.cpp ---
namespace src_m6 {
// Server: activates an entity using the server globals context.
namespace {
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* globals_14D4EC368;
extern "C" void Activate_140CFAA40(void*);
extern "C" void Finish_140D649B0(void*);
}

// @decomp va=0x140c304f0 symbol=Activate_140C304F0 status=cleaned name=Activate subsys=server_and_world
extern "C" DECOMP_NOINLINE void Activate_140C304F0(byte* entity)
{
    Activate_140CFAA40(entity);
    _InterlockedAnd16(globals_14D4EC368->flags + 32 + *reinterpret_cast<short*>(entity + 0x58), -33);
    Finish_140D649B0(entity);
}
} // namespace src_m6

// --- Merged from zqsw_140c41260.cpp ---
namespace src_m7 {
// Server: filters entities by collision/filter group.
extern "C" byte* g_GroupTable_141724338;

// @decomp va=0x140c41260 symbol=FilterGroup_140C41260 status=cleaned name=FilterGroup subsys=server_and_world
extern "C" DECOMP_NOINLINE bool FilterGroup_140C41260(u8* self, u8* other, u32 unused, int group)
{
    if (!self)
        return true;
    typedef bool (__fastcall* Fn)(u8*, u8*, int, u32);
    if (!(*(Fn*)(*(u8**)self + 0x90))(self, other, group, unused))
        return false;
    u32 mask = *(u32*)(g_GroupTable_141724338 + (s64)group * 4 + 0x804c);
    return (mask & (1u << *(int*)(self + 0x3a4))) != 0;
}
} // namespace src_m7

// --- Merged from zqsw_140c42ef0.cpp ---
namespace src_m8 {
// Server: computes distance relative to a reference radius.
extern "C" u8* g_Reference_14D4ECEF8;
extern "C" u8* g_Globals_14D4EC368;
extern "C" float GetRadius_140C42E60(float);

// @decomp va=0x140c42ef0 symbol=DistanceFromRadius_140C42EF0 status=cleaned name=DistanceFromRadius subsys=server_and_world
extern "C" DECOMP_NOINLINE float DistanceFromRadius_140C42EF0(const float* pos)
{
    u8* p = g_Reference_14D4ECEF8;
    float dx = pos[0] - *(float*)(p + 0xb40);
    float dy = pos[1] - *(float*)(p + 0xb44);
    float d = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx)));
    return GetRadius_140C42E60(*(float*)(g_Globals_14D4EC368 + 0x28)) - d;
}
} // namespace src_m8

// --- Merged from zqsw_140c45700.cpp ---
namespace src_m9 {
// Server: reads and validates the IsTestMap boolean setting.
extern "C" int g_CurrentIndex_14D4EB690;
extern "C" u8 g_TestMap_14D4EA6CC[];
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" void Error_140464C60(const char*, ...);

struct ScriptNode { const char* name; int type; int pad; s64 val; };
struct ScriptEntry { u64 pad; ScriptNode* node; };

// @decomp va=0x140c45700 symbol=ReadTestMap_140C45700 status=cleaned name=ReadTestMap subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadTestMap_140C45700(int index, const ScriptEntry* entry)
{
    ScriptNode* node = entry->node;
    g_CurrentIndex_14D4EB690 = index;
    if (!node || Compare_1411C3A50(node->name, "IsTestMap"))
        return;
    if (node->type == 0x10)
        g_TestMap_14D4EA6CC[index] = node->val > 0;
    else
        Error_140464C60("Expected bool value for \"IsTestMap\" in \"%s\"\n", "scripts/vscripts/scripts.rson");
}
} // namespace src_m9

// --- Merged from zqsw_140c45f50.cpp ---
namespace src_m10 {
// Server: precaches a named weapon with empty/failure warnings.
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" bool Precache_140E390F0(const char*);

// @decomp va=0x140c45f50 symbol=PrecacheWeapon_140C45F50 status=cleaned name=PrecacheWeapon subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheWeapon_140C45F50(const char* name)
{
    if (!name || !name[0])
    {
        Error_1408DDB70("Null weapon name\n");
        return;
    }
    if (!Precache_140E390F0(name))
        Error_1408DDB70("Couldn't precache '%s'.\n", name);
}
} // namespace src_m10

// --- Merged from zqsw_140c45fa0.cpp ---
namespace src_m11 {
// Server: precaches a named model with empty/failure warnings.
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" int Precache_140CFDCC0(const char*);

// @decomp va=0x140c45fa0 symbol=PrecacheModel_140C45FA0 status=cleaned name=PrecacheModel subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheModel_140C45FA0(const char* name)
{
    if (!name || !name[0])
    {
        Error_1408DDB70("Empty model name.\n");
        return;
    }
    if (!Precache_140CFDCC0(name))
        Error_1408DDB70("Couldn't precache '%s'.\n", name);
}
} // namespace src_m11

// --- Merged from zqsw_140c4a830.cpp ---
namespace src_m12 {
// Server: evaluates a cone filter predicate against an entity.
extern "C" u8* g_Ignore_14D4ECEF8;
extern "C" bool Check_140BCB8C0(void*);
extern "C" void Append_1406986F0(void*, void*);

// @decomp va=0x140c4a830 symbol=ConeFilter_140C4A830 status=cleaned name=ConeFilter subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ConeFilter_140C4A830(u8* self, u8* pItem)
{
    u8* pEnt = *(u8**)(pItem + 0x60);
    if (!pEnt || pEnt == g_Ignore_14D4ECEF8 || *(int*)(pEnt + 0x5ac) != 0)
        return false;
    if (!Check_140BCB8C0(pItem))
        return false;
    Append_1406986F0(self + 0xd0, pItem + 0x60);
    return true;
}
} // namespace src_m12

// --- Merged from zqsw_140c4cbf0.cpp ---
namespace src_m13 {
// Server: validates an entity and checks its pass-through direction.
namespace {
struct Vector { float x,y,z; };
struct TraceParams
{
    u8 pad0[0x10];
    Vector start;
    float pad1;
    Vector end;
    u8 pad2[0x34];
    void* ent;
    u8 pad3[0x110];
};
extern "C" bool Check_140BCB8C0(void*);
extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140c4cbf0 symbol=CheckPassThrough_140C4CBF0 status=cleaned name=CheckPassThrough subsys=server_and_world
extern "C" bool CheckPassThrough_140C4CBF0(void *ent, const Vector *end, const Vector *start)
{
    if (!ent)
    {
        Error_1408DDB70("Must have a valid entity to check pass through direction\n");
        return false;
    }
    TraceParams p;
    p.end.x = end->x;
    p.end.y = end->y;
    p.end.z = end->z;
    p.start.x = start->x;
    p.start.y = start->y;
    p.start.z = start->z;
    p.pad1 = 0.0f;
    p.ent = ent;
    return Check_140BCB8C0(&p);
}
} // namespace src_m13

// --- Merged from zqsw_140c5ba00.cpp ---
namespace src_m14 {
// Server: stops the active timer and returns elapsed scaled duration.
extern "C" byte g_Started_168590DFB;
extern "C" u64 g_Start_165C4D130;
extern "C" double g_Scale_14D40BAC0;
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140c5ba00 symbol=StopTimer_140C5BA00 status=cleaned name=StopTimer subsys=server_and_world
extern "C" DECOMP_NOINLINE float StopTimer_140C5BA00(void) {
    if (!g_Started_168590DFB) {
        Error_1408DDB70("Timer not started.");
        return 0.0f;
    }
    u64 now = __rdtsc();
    g_Started_168590DFB = 0;
    u64 diff = now - g_Start_165C4D130;
    g_Start_165C4D130 = diff;
    return (float)((double)diff * g_Scale_14D40BAC0);
}
} // namespace src_m14

// --- Merged from zqsw_140c79c10.cpp ---
namespace src_m15 {
// Server: reads a field value from a KeyValues record.
struct FieldValue { u64 data; u32 extra; u32 flags; };
extern "C" void* FindKey_1404744E0(void*, const char*, bool);
extern "C" void Read_140C47290(void*, FieldValue*);

// @decomp va=0x140c79c10 symbol=ReadField_140C79C10 status=cleaned name=ReadField subsys=server_and_world
extern "C" DECOMP_NOINLINE FieldValue* ReadField_140C79C10(FieldValue* out, byte* self, const char* key)
{
    out->flags = 0;
    out->data = 0;
    void* entry = FindKey_1404744E0(*reinterpret_cast<void**>(self + 0x4578), key, false);
    if (entry)
        Read_140C47290(entry, out);
    return out;
}
} // namespace src_m15

// --- Merged from zqsw_140c8dea0.cpp ---
namespace src_m16 {
// Server: clears and destroys a server map container.
namespace {
struct Allocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930(void);

static FORCEINLINE void Purge(void** ppMem, s64* pAllocCnt, s64 growSize)
{
    if (growSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            Allocator* a = g_Allocator_14D40B538;
            if (!a)
            {
                a = CreateAllocator_140462930();
                p = *ppMem;
                g_Allocator_14D40B538 = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}
extern "C" void Clear_140C8FAD0();
extern "C" byte g_Map_142391238[];
}

// @decomp va=0x140c8dea0 symbol=DestroyMap_140C8DEA0 status=cleaned name=DestroyMap subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyMap_140C8DEA0(void)
{
    Clear_140C8FAD0();
    *(u16*)(g_Map_142391238 + 0x1c) = 0xFFFF;
    Purge((void**)g_Map_142391238, (s64*)(g_Map_142391238 + 0x08), *(s64*)(g_Map_142391238 + 0x10));
    *(u16*)(g_Map_142391238 + 0x1e) = 0xFFFF;
}
} // namespace src_m16

// --- Merged from zqsw_140d072b0.cpp ---
namespace src_m17 {
// Server: updates a networked byte field.
namespace {
struct NetworkEntity
{
    struct Methods { void* pad[0x820 / 8]; void (*Changed)(NetworkEntity*, byte*); }* methods;
};
}

// @decomp va=0x140d072b0 symbol=SetNetByte_140D072B0 status=cleaned name=SetNetByte subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetByte_140D072B0(byte* self, byte value)
{
    byte* field = self + 0x4ac;
    if (*field != value)
    {
        auto* owner = reinterpret_cast<NetworkEntity*>(field - 0x4ac);
        owner->methods->Changed(owner, field);
        *field = value;
    }
}
} // namespace src_m17

// --- Merged from zqsw_140d27390.cpp ---
namespace src_m18 {
// Server: small allocation helper.
namespace {
struct Allocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930(void);

struct Buffer { u64 prefix; int local; int* data; };
static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x140d27390 symbol=AllocateSmall_140D27390 status=cleaned name=AllocateSmall subsys=server_and_world
extern "C" DECOMP_NOINLINE void AllocateSmall_140D27390(Buffer* pThis, s32 nCount)
{
    if (nCount == 0)
        return;
    if (nCount == 1)
    {
        pThis->data = &pThis->local;
        return;
    }
    pThis->data = static_cast<s32*>(GetAllocator()->Alloc(static_cast<size_t>(nCount) * sizeof(s32)));
}
} // namespace src_m18

// --- Merged from zqsw_140d44b80.cpp ---
namespace src_m19 {
// Server: entity restore callback helper.
namespace {
struct Controller;
struct ControllerMethods { void* first; void (*SetEventHandler)(Controller*, void*); };
struct Controller { ControllerMethods* methods; };
struct Entity { byte pad[0xb38]; Controller* controller; byte handler[8]; };
extern "C" void Restore_140CF9FD0(Entity*);
}

// @decomp va=0x140d44b80 symbol=OnRestore_140D44B80 status=cleaned name=OnRestore subsys=server_and_world
extern "C" DECOMP_NOINLINE void OnRestore_140D44B80(Entity* self)
{
    Restore_140CF9FD0(self);
    if (self->controller)
        self->controller->methods->SetEventHandler(self->controller, self->handler);
}
} // namespace src_m19

// --- Merged from zqsw_140d7f560.cpp ---
namespace src_m20 {
// Server: destroys a server object and restores its vtable.
extern "C" void Destroy_140D7F5B0(void*);
extern "C" void* g_VTable_141329A98[];
extern "C" void Delete_14117FCF0(void*, size_t);

// @decomp va=0x140d7f560 symbol=Destroy_140D7F560 status=cleaned name=Destroy subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Destroy_140D7F560(byte* self, unsigned flags)
{
    Destroy_140D7F5B0(self + 0x18);
    *reinterpret_cast<void***>(self) = g_VTable_141329A98;
    if (flags & 1)
        Delete_14117FCF0(self, 0x70);
    return self;
}
} // namespace src_m20

// --- Merged from zqsw_140dc5bc0.cpp ---
namespace src_m21 {
// Server: validates entity handles and attaches an existing weapon.
namespace {
struct Player { byte base[0x1688]; byte inventory[1]; };
struct WeaponEntity
{
    struct Methods { void* reserved[0x250 / 8]; byte* (*AsWeapon)(WeaponEntity*); }* methods;
};
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" int GetSlot_140CD7A90(void*, void*);
extern "C" void Attach_140CD9BD0(void*, void*, u8, void*, u8);
extern "C" void Equip_140FFD5C0(void*, void*);
}

// @decomp va=0x140dc5bc0 symbol=GiveExistingWeapon_140DC5BC0 status=cleaned name=GiveExistingWeapon subsys=server_and_world
extern "C" DECOMP_NOINLINE void GiveExistingWeapon_140DC5BC0(Player* pActor, WeaponEntity* pEnt)
{
    if (!pEnt)
    {
        ScriptError_1408DDB70("GiveExistingWeapon: invalid ent");
        return;
    }
    u8* pWeapon = pEnt->methods->AsWeapon(pEnt);
    if (!pWeapon)
    {
        ScriptError_1408DDB70("GiveExistingWeapon: invalid weapon ent");
        return;
    }
    s32 nSlot = GetSlot_140CD7A90(pActor, *(void**)(pWeapon + 0x15A8));
    if ((u8)nSlot == 0xFFu)
    {
        ScriptError_1408DDB70("GiveExistingWeapon: player does not have room in inventory for weapon '%s'", (const char*)(pWeapon + 0x15B0));
        return;
    }
    Attach_140CD9BD0(pActor, pActor->inventory, (u8)nSlot, pWeapon, 0);
    Equip_140FFD5C0(pWeapon, pActor);
}
} // namespace src_m21

// --- Merged from zqsw_140dca450.cpp ---
namespace src_m22 {
// Server: invokes a callback if the target handle/state is valid.
namespace {
struct Entry { void* entity; u32 serial; byte pad[36]; };
extern "C" Entry g_Entries_14241F1A8[];
}

// @decomp va=0x140dca450 symbol=IfValid_140DCA450 status=cleaned name=IfValid subsys=server_and_world
extern "C" DECOMP_NOINLINE void* IfValid_140DCA450(void*, byte* self, void* result)
{
    u32 handle = *reinterpret_cast<u32*>(self + 0x6584);
    if (handle != ~0u)
    {
        Entry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16 && entry.entity)
            return result;
    }
    return nullptr;
}
} // namespace src_m22

// --- Merged from zqsw_140e6e930.cpp ---
namespace src_m23 {
// Server: script scalar conversion/query helper.
using namespace ScriptNumeric;
extern "C" int Convert_140C61770(int);

// @decomp va=0x140e6e930 symbol=ScriptScalar_140E6E930 status=cleaned name=ScriptScalar subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptScalar_140E6E930(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    byte* entity = static_cast<byte*>(receiver);
    int input = *reinterpret_cast<int*>(entity + 0x634c);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = Convert_140C61770(input);
    return Push(vm, result);
}
} // namespace src_m23
