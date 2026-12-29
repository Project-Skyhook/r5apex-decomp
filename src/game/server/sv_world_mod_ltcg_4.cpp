// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_instance.h"
#include <cstring>

// --- Merged from zqnt_golsched.cpp ---
namespace src_m0 {
struct IMemAllocSchedules
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static IMemAllocSchedules* g_pMemAlloc;
extern "C" IMemAllocSchedules* CreateGlobalMemAlloc();

static FORCEINLINE IMemAllocSchedules* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
    {
        nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
    }
    else
    {
        if (!nAllocationCount)
            nAllocationCount = (31 + nBytesItem) / nBytesItem;
        while (nAllocationCount < nNewSize)
            nAllocationCount *= 2;
    }
    return nAllocationCount;
}

template <typename T>
struct CUtlMem
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

};

template <typename T>
struct CUtlVec
{
    CUtlMem<T> m_Memory; // +0x00
    s32 m_Size;             // +0x18

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow((s64)(elem + 1));
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }

};

namespace GoliathSchedules
{
struct NPC;
using Action = int (*)(NPC*);
extern int ThrowPhysicsObject_140D70FB0(NPC*);
extern int ChargeAttack_140D71070(NPC*);
extern int Reposition_140D71150(NPC*);
extern int Block_140D711F0(NPC*);
struct Binding { Action action; void* object; int flags; };
struct Entry { void* links; const char* name; };
struct StringPool
{
    void* comparator;
    Entry* entries;
    u16 capacity;
    char gap[0x26 - 0x12];
    u16 last;
};
struct Class { const char* name; void* schedules; };
extern Class* g_Classes_165DB00D8;
extern CUtlVec<Binding> g_Actions_165C56290;
extern StringPool g_Pool_1657893A8;
extern int g_Index_141728114;
extern int AddClass_140D855A0();
extern u16 Find_140480FF0(StringPool*, const char**);
extern u16* Links_140481D30(StringPool*, u16);
extern const char* Intern_14047BDA0(StringPool*, const char*);
extern void Insert_1401B4CB0(void*, const char*, int*);
static __declspec(noinline) int AddAction_140D85750(void*, const Binding& action)
{
    return g_Actions_165C56290.AddToTail(action);
}
inline const char* Lookup(const char* name)
{
    u16 index = Find_140480FF0(&g_Pool_1657893A8, &name);
    if (index < g_Pool_1657893A8.capacity && index <= g_Pool_1657893A8.last &&
        *Links_140481D30(&g_Pool_1657893A8, index) != index)
    {
        const char* result = (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_Pool_1657893A8.entries[index].name));
        return result && *result ? result : nullptr;
    }
    return nullptr;
}
__forceinline void Bind(Class& type, const char* name, Action action)
{
    Binding binding;
    binding.action = action;
    binding.object = nullptr;
    binding.flags = 0;
    Binding copy = binding;
    int index = AddAction_140D85750(&g_Actions_165C56290, copy);
    Intern_14047BDA0(&g_Pool_1657893A8, name);
    int value = index;
    Insert_1401B4CB0(type.schedules, name, &value);
}
}
using namespace GoliathSchedules;

// @decomp va=0x140d70b40 symbol=RegisterGoliathSchedules status=cleaned name=RegisterGoliathSchedules subsys=server_and_world
extern "C" void RegisterGoliathSchedules()
{
    g_Actions_165C56290.m_Size = 0;
    g_Index_141728114 = AddClass_140D855A0();
    Class& type = g_Classes_165DB00D8[g_Index_141728114];
    const char* registered = Lookup("CNPC_Goliath");
    type.name = registered;
    if (!registered)
    {
        const char* name = Intern_14047BDA0(&g_Pool_1657893A8, "CNPC_Goliath");
        type.name = name && *name ? name : nullptr;
    }
    Bind(type, "SelectSchedule_ThrowPhysicsObject", ThrowPhysicsObject_140D70FB0);
    Bind(type, "SelectSchedule_ChargeAttack", ChargeAttack_140D71070);
    Bind(type, "SelectSchedule_Reposition", Reposition_140D71150);
    Bind(type, "SelectSchedule_Block", Block_140D711F0);
}
} // namespace src_m0

// --- Merged from zqnt_initfollow.cpp ---
namespace src_m1 {
namespace PhysicsFollowers
{
struct Slot { byte* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct Handle
{
    unsigned value;
    byte* Get() const
    {
        unsigned v;
        _addcarry_u32(0, value, 0, &v);
        if (v == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[u16(v)];
        return slot.serial == (v >> 16) ? slot.entity : nullptr;
    }
};
struct Follower { int bone; Handle handle; };
struct List { Follower* elements; s64 capacity, grow; int count; };
struct Studio { void* pad; byte* header; };
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
struct Prop
{
    byte pad[0x12f0];
    bool disabled;
    byte gap[7];
    int count;
    List list;
};
template<typename T>
static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}
extern Studio* GetStudio_140B38A40(byte*);
extern void Grow_1401EE690(List*, int);
extern void SetSolidFlags_140B72A90(byte*, int);
extern void InitPhysics_140B5D9A0(byte*, int);
extern byte* modelInfo_14D4EC360;
extern void LockStudio_140B4F170(byte*);
extern bool GetSolid_140BD5E70(byte*, byte*, byte*, int);
extern int Compare_140466D30(const char*, const char*);
extern void MatrixAngles_14042AAA0(const Matrix&, Vector&);
extern byte* Factory_140E36520();
extern short preferredIndex_141725748;
extern void Register_140D37B30(Slot*, byte*);
extern void Setup_140D7B790(byte*, byte*, const char*, byte*, int, const Vector&, const Vector&);
extern void Error_1408DDB70(const char*, ...);

static DECOMP_NOINLINE bool CreateFollower_140D7AB20(Prop*, byte* entity, Follower* follower, int bone)
{
    using Lookup = byte* (*)(byte*, int);
    auto& studio = Field<Studio*>(entity, 0xfd8);
    short model = Field<short>(entity, 0xde);
    if (!studio && (*reinterpret_cast<Lookup**>(modelInfo_14D4EC360))[1](modelInfo_14D4EC360, model))
        LockStudio_140B4F170(entity);

    byte* header = studio->header;
    byte* info = header + Field<int>(header, 0xa4) + 0xb8 * bone;
    byte* collision = (*reinterpret_cast<Lookup**>(modelInfo_14D4EC360))[5](modelInfo_14D4EC360, model);
    byte solid[0x630];
    if (!collision || !GetSolid_140BD5E70(solid, entity, collision, Field<int>(info, 0xa0)) ||
        Compare_140466D30(reinterpret_cast<char*>(info + Field<int>(info, 0)), reinterpret_cast<char*>(solid)))
        return false;
    follower->bone = bone;
    Matrix matrix;
    using GetMatrix = void (*)(byte*, int, Matrix&);
    (*reinterpret_cast<GetMatrix**>(entity))[285](entity, bone, matrix);
    Vector angles;
    MatrixAngles_14042AAA0(matrix, angles);
    Vector origin = {matrix.m[0][3], matrix.m[1][3], matrix.m[2][3]};
    const char* name = Field<const char*>(entity, 0x68);
    byte* factory = Factory_140E36520();
    using Create = byte* (*)(byte*, const char*);
    byte* networkable = (*reinterpret_cast<Create**>(factory))[1](factory, "phys_bone_follower");
    preferredIndex_141725748 = -1;
    byte* child = nullptr;
    if (networkable)
    {
        child = Field<byte*>(networkable, 8);
        Register_140D37B30(slots_14241F1A8, child);
        if (child)
            Setup_140D7B790(child, entity, name ? name : "", solid, follower->bone, origin, angles);
    }
    follower->handle.value = child ? Field<u32>(child, 8) : ~0u;
    if (byte* result = follower->handle.Get())
    {
        auto& flags = Field<u32>(result, 0x230);
        flags = (flags & ~0x2000000u) | (Field<u32>(entity, 0x230) & 0x2000000u);
        return true;
    }
    Error_1408DDB70("CreatePhysicsFollower failed to create follower");
    return false;
}
static FORCEINLINE void AddFlags(byte* entity, int flags)
{
    byte* collision = entity + 0x328;
    SetSolidFlags_140B72A90(collision, Field<int>(collision, 0x28) | flags);
}
}
using namespace PhysicsFollowers;

// @decomp va=0x140df8d50 symbol=InitFollowers_140DF8D50 status=cleaned name=InitFollowers subsys=server_and_world
extern "C" DECOMP_NOINLINE bool InitFollowers_140DF8D50(byte* entity)
{
    if (entity[0x354] == 6)
    {
        Prop* self = reinterpret_cast<Prop*>(entity);
        if (!self->disabled && !self->count)
        {
            Studio* studio = GetStudio_140B38A40(entity);
            if (studio && studio->header)
            {
                byte* header = studio->header;
                int* bones = reinterpret_cast<int*>(header + Field<int>(header, 0x1ec));
                for (int i = 0; i < Field<int>(header, 0x1e8); ++i)
                {
                    int bone = bones[i];
                    ++self->count;
                    int index = self->list.count;
                    Grow_1401EE690(&self->list, 1);
                    self->list.elements[index].handle.value = ~0u;
                    CreateFollower_140D7AB20(self, entity, self->list.elements + index, bone);
                }
            }
        }
        if (self->count)
        {
            if (entity[0x350] & 4)
            {
                for (int i = 0; i < self->count; ++i)
                {
                    Follower* follower = i >= 0 && i < self->count ? self->list.elements + i : nullptr;
                    if (byte* child = follower->handle.Get())
                        AddFlags(child, 4);
                }
            }
            AddFlags(entity, 4);
            AddFlags(entity, 3);
        }
        else
        {
            using Init = void (*)(byte*);
            (*reinterpret_cast<Init**>(entity))[174](entity);
            InitPhysics_140B5D9A0(entity, 0);
        }
    }
    return true;
}
} // namespace src_m1

// --- Merged from zqnt_navactive.cpp ---
namespace src_m2 {
namespace
{
struct Record
{
    void* data[3];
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

static DECOMP_NOINLINE bool IsRecordAfterIterator_140F3F4E0(void*, const Record* record, const Iterator& iterator)
{
    Block* block = iterator.block;
    if (!block || iterator.index < 0 || iterator.index >= block->count)
        return false;

    const Record* first = block->records;
    if (record >= first && record < first + block->count)
        return reinterpret_cast<intptr_t>(record) > reinterpret_cast<intptr_t>(block->records + iterator.index);

    for (block = block->next; block; block = block->next)
    {
        const Record* blockFirst = block->records;
        if (record >= blockFirst && record < blockFirst + block->count)
            return true;
    }
    return false;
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
};
}

extern "C" __declspec(align(16)) Store g_Store_165DB16A0;

// @decomp va=0x140f375d0 symbol=ClearGlobalStore_140F375D0 status=cleaned name=ClearGlobalStore subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearGlobalStore_140F375D0()
{
    Store* self = &g_Store_165DB16A0;
    if (self->end == Iterator())
        return;
    for (Iterator it = Iterator::First(self->head);
         !(it == Iterator()); it = it.Next())
    {
        if (it.Valid())
        {
            u64 pos;
            _addcarry_u64(0, 0, it.index, &pos);
            Record* record = &it.block->records[pos];
            if (record && !IsRecordAfterIterator_140F3F4E0(self, record, self->end) &&
                (record->prev != record || record->next == record))
            {
                it.block->records[pos].prev = record;
                it.block->records[pos].next = self->free;
                self->free = record;
            }
        }
        if (it == self->end)
            break;
    }
    self->first = nullptr;
    self->last = nullptr;
    self->count = 0;
}
} // namespace src_m2

// --- Merged from zqnt_navstore.cpp ---
namespace src_m3 {
namespace
{
struct Record
{
    void* data[6];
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

extern "C" DECOMP_NOINLINE bool IsRecordAfterIterator_1403DE1A0(void*, const Record* record, const Iterator& iterator)
{
    Block* block = iterator.block;
    if (!block || iterator.index < 0 || iterator.index >= block->count)
        return false;

    const Record* first = block->records;
    if (record >= first && record < first + block->count)
        return reinterpret_cast<intptr_t>(record) > reinterpret_cast<intptr_t>(block->records + iterator.index);

    for (block = block->next; block; block = block->next)
    {
        const Record* blockFirst = block->records;
        if (record >= blockFirst && record < blockFirst + block->count)
            return true;
    }
    return false;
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
};
}

// @decomp va=0x140f37000 symbol=ClearStore_140F37000 status=cleaned name=ClearStore subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearStore_140F37000(Store* self)
{
    if (self->end == Iterator())
        return;
    for (Iterator it = Iterator::First(self->head); !(it == Iterator()); it = it.Next())
    {
        if (it.Valid())
        {
            Record* record = &it.block->records[it.index];
            if (record && !IsRecordAfterIterator_1403DE1A0(self, record, self->end) &&
                (record->prev != record || record->next == record))
            {
                it.block->records[it.index].prev = record;
                it.block->records[it.index].next = self->free;
                self->free = record;
            }
        }
        alignas(16) Iterator end = self->end;
        if (it == end)
            break;
    }
    self->first = nullptr;
    self->last = nullptr;
    self->count = 0;
}
} // namespace src_m3

// --- Merged from zqnt_offhand.cpp ---
namespace src_m4 {
namespace
{
using namespace ScriptBinding;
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
struct WeaponInfo;
struct Entity;
extern WeaponInfo* Lookup_140C72F60(const char*);
extern bool Mods_140C77A30(VM*, int, WeaponInfo*, unsigned*);
struct Globals { byte pad[0x3c]; int mode; };
struct WeaponData
{
    byte pad[0x1e8];
    u16 index;
    byte gap[0xf70 - 0x1ea];
    int fireMode;
    byte tail[0x1150 - 0xf74];
};
extern Globals* globals_14D4EC368;
extern void ApplyMods_140C76CE0(unsigned, WeaponInfo*, WeaponData*, bool, bool, int);
extern int GiveOffhand_140CDA4E0(Entity*, const char*, int, unsigned);

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<int*>(vm->pad + 0x54);
}
}

// @decomp va=0x140cda680 symbol=ScriptGiveOffhand_140CDA680 status=cleaned name=ScriptGiveOffhand subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptGiveOffhand_140CDA680(Entity* self, VM* vm)
{
    const char* name = Name(vm, 1);
    int index = -1;
    const Value& arg = vm->args[2];
    if (arg.type & 0x04000000)
        index = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    if (!name || !*name)
    {
        Error_1408DDB70("Null string for weapon name");
        return 0;
    }
    WeaponInfo* info = Lookup_140C72F60(name);
    if (!info)
    {
        Error_1408DDB70("Can't find weapon [%s]. It may need to be precached.\n", name);
        return 0;
    }
    unsigned mods = 0;
    if (Count(vm) >= 4)
    {
        if (vm->args[3].type != 0x08000040)
        {
            Error_1408DDB70("Argument must be array of mod names.");
            return 0;
        }
        if (!Mods_140C77A30(vm, 4, info, &mods))
            Error_1408DDB70("Error calculating bitfield for mods on weapon '%s'. See console log for details.", name);
    }

    unsigned bits = mods;
    WeaponData data;
    data.index = 0xffff;
    ApplyMods_140C76CE0(bits, info, &data, globals_14D4EC368->mode == 3, globals_14D4EC368->mode == 2, 0);
    if (unsigned(data.fireMode - 1) > 4)
    {
        Error_1408DDB70("Weapon [%s] does not have an offhand fire mode", name);
        return 0;
    }
    if (unsigned(index) <= 5)
    {
        int result = GiveOffhand_140CDA4E0(self, name, index, bits);
        if (result)
        {
            const char* label = (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)name));
            if (result == 2)
                Error_1408DDB70("Unable to give offhand weapon [%s] - Slot #%d already has a weapon.", label, index);
            else
            {
                const char* message;
                _addcarry_u64(0, 0, (u64)"Unable to give offhand weapon [%s] - This weapon is already equipped in another slot.", reinterpret_cast<u64*>(&message));
                if (result != 1)
                    _addcarry_u64(0, 0, (u64)"Unable to give offhand weapon [%s].", reinterpret_cast<u64*>(&message));
                Error_1408DDB70(message, label);
            }
        }
    }
    else
        Error_1408DDB70("Invalid offhand index [%d].  Range is [0, %d]", index, 5);
    return 0;
}
} // namespace src_m4

// --- Merged from zqnt_serverattach.cpp ---
namespace src_m5 {
namespace ServerAttachmentLookup
{
struct Context;
struct Models;
struct Cache;
struct Allocator;
struct ModelMethods
{
    void* pad;
    void* (*Find)(Models*, int);
    void* gap[34];
    u16 (*GetHandle)(Models*, void*);
};
struct Models { ModelMethods* methods; };
struct CacheMethods
{
    void* pad[13];
    void* (*GetHeader)(Cache*, u16, int);
    void* gap[30];
    void (*Release)(Cache*, Context*);
};
struct Cache { CacheMethods* methods; };
struct AllocationMethods
{
    void* pad[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocationMethods* methods; };
extern "C" Models* g_models_14D4EC360;
extern "C" Cache* g_cache_14D40B328;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Init_14033D8B0(Context*, int, void*, Cache*);
extern "C" bool Valid_14033D9C0(Context*);
extern "C" void Release_14033F180(int, void*);

struct Header
{
    u8 pad[0xf4];
    int attachmentCount;
    int attachmentOffset;
};
struct Attachment
{
    int name;
    u8 pad[56];
};
struct Memory
{
    void* data;
    u64 count;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->methods->Free(g_allocator_14D40B538, data);
            data = nullptr;
        }
        count = 0;
    }

    FORCEINLINE ~Memory() { Purge(); }
};
struct alignas(16) Context
{
    void* pad;
    Header* header;
    void* aux;
    Memory items;
    int size;
    int gap;
    int local;
    int gap2;
    int* storage;
    u8 pad3[0x800];
    void* extra;
    void* pad4;
    void* block;
    u8 pad5[16];
    Cache* cache;
    void* cacheData;
    void* link;
    u16 handle;
    u16 gap6;
    int type;

    FORCEINLINE Context()
    {
        items.data = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&items.count), _mm_setzero_si128());
        size = 0;
        local = 0;
        storage = &local;
        cache = nullptr;
        cacheData = nullptr;
        link = nullptr;
        handle = 0xffff;
        extra = nullptr;
    }

    FORCEINLINE ~Context()
    {
        Release_14033F180(type, block);
        block = nullptr;
        if (cache)
            cache->methods->Release(cache, this);
        size = 0;
        items.Purge();
    }
};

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
}
using namespace ServerAttachmentLookup;


// @decomp va=0x140c76330 symbol=ResolveServerAttachment_140C76330 status=cleaned name=ResolveServerAttachment subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ResolveServerAttachment_140C76330(int index, const char* name, int* result)
{
    void* model = g_models_14D4EC360->methods->Find(g_models_14D4EC360, index);
    if (!model)
        return false;

    u16 handle = g_models_14D4EC360->methods->GetHandle(g_models_14D4EC360, model);
    void* header = g_cache_14D40B328->methods->GetHeader(g_cache_14D40B328, handle, 0);
    Context context;
    Init_14033D8B0(&context, 1, header, g_cache_14D40B328);
    int resultIndex = -1;
    if (Valid_14033D9C0(&context))
    {
        volatile Header* record = context.header;
        int i = 0;
        const int count = record->attachmentCount;
        _ReadWriteBarrier();
        if (count > 0)
        {
            const auto* attachment = reinterpret_cast<const Attachment*>(
                reinterpret_cast<const byte*>(const_cast<Header*>(record)) + record->attachmentOffset);
            do
            {
                const auto* attachmentName = reinterpret_cast<const char*>(attachment) + attachment->name;
                if (!Compare_140466D30(name, attachmentName))
                {
                    resultIndex = i;
                    break;
                }
                ++i;
                ++attachment;
            } while (i < count);
        }
    }
    if (resultIndex < 0)
        return false;
    *result = resultIndex + 1;
    return true;
}
} // namespace src_m5

// --- Merged from zqnt_sweepent.cpp ---
namespace src_m6 {
namespace PhysicsSweep
{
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
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Collideable
{
    struct Methods { void* pad[0xa8/8]; int (*Group)(Collideable*); };
    Methods* methods;
};
struct Entity
{
    struct Methods
    {
        void* pad[0x368/8];
        bool (*UseFilter)(Entity*);
        void* gap[(0x5d0-0x370)/8];
        int (*SolidMask)(Entity*);
    };
    Methods* methods;
    void* reserved;
    Collideable* collision;
    char gap[0x310-0x18];
    Handle parent;
    char gap2[0x350-0x314];
    unsigned flags;
    unsigned char solid;
    char gap3[0x1208-0x355];
    int group;
    char gap4[0x2408-0x120c];
    Handle* ignored;
    char gap5[0x2468-0x2410];
    __int64 count;
};
inline bool IsTrigger(unsigned flags)
{
    unsigned bits = flags >> 5;
    _ReadWriteBarrier();
    return bits & 1;
}
struct List { Entity** data; char pad[0xa0-8]; __int64 count; };
struct Filter
{
    void* methods;
    char pad[0x20];
    List list;
    char gap[0x18];
    int group;
    int flags;
    void* context;
};
struct Vector { float x, y, z; };
struct Surface { const char* name; int index, flags; };
struct Trace
{
    char pad[0x30];
    float fraction;
    char gap[12];
    Surface surface;
    int hitGroup;
    char gap2[0x180-0x54];
};
struct EngineTrace
{
    struct Methods
    {
        void* pad[8];
        void (*Sweep)(EngineTrace*, Collideable*, const Vector&, const Vector&, int, Filter*, Trace*);
    };
    Methods* methods;
};
extern EngineTrace* g_Trace_14D4EC380;
extern Surface g_Surface_14131BA60;
extern void* g_FilterMethods_1414EB420[];
extern char g_Context_165C55B90;
extern void Init_140C41730(Filter*, Entity*, int);
extern void Grow_1408FE730(List*);
extern bool Test_140C41F70(Entity*, const Vector&, const Vector&, int, Filter*, Trace*);
extern void Copy_140220BF0(Trace*, Trace*);
extern void Destroy_140716530(Filter*);
extern void Sweep_140C421D0(Entity*, const Vector&, const Vector&, int, Trace*);
}
using namespace PhysicsSweep;

// @decomp va=0x140d7d830 symbol=PhysicsSweepEntity status=cleaned name=PhysicsSweepEntity subsys=server_and_world
extern "C" void PhysicsSweepEntity(Entity* self, const Vector& start, const Vector& end, Trace* result)
{
    int mask = self->methods->SolidMask(self);
    if (!self->solid || (self->flags & 0x44) || IsTrigger(self->flags))
    {
        unsigned handle = self->parent.value;
        if (handle != ~0u)
        {
            Entry& entry = g_Entries_14241F1A8[(unsigned short)handle];
            unsigned serial;
            _addcarry_u32(0, 0, handle >> 16, &serial);
            if (entry.serial == serial && entry.entity)
            {
                std::memset(result, 0, sizeof(*result));
                result->surface = g_Surface_14131BA60;
                result->fraction = 1;
                result->hitGroup = 0;
                return;
            }
        }
        mask &= ~0x2000000;
    }
    if (self->methods->UseFilter(self))
    {
        Filter filter;
        Init_140C41730(&filter, self, self->collision->methods->Group(self->collision));
        filter.methods = g_FilterMethods_1414EB420;
        filter.group = self->group;
        for (int i = 0; i < self->count; ++i)
        {
            if (Entity* entity = self->ignored[i].Get())
            {
                auto index = filter.list.count;
                Grow_1408FE730(&filter.list);
                filter.list.data[index] = entity;
            }
        }
        filter.flags = 0;
        filter.context = &g_Context_165C55B90;
        if (!Test_140C41F70(self, start, end, mask, &filter, result))
        {
            Trace trace;
            g_Trace_14D4EC380->methods->Sweep(g_Trace_14D4EC380, self->collision, start, end, mask, &filter, &trace);
            Copy_140220BF0(result, &trace);
        }
        Destroy_140716530(&filter);
    }
    else
        Sweep_140C421D0(self, start, end, mask, result);
}
} // namespace src_m6

// --- Merged from zqnt_titansoul.cpp ---
namespace src_m7 {
namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[0x2f8 / 8];
        bool (*IsTitanSoul)(Entity*);
        void* gap[(0x480 - 0x300) / 8];
        Entity* (*GetTitanSoul)(Entity*);
        void* gap2[(0xbb0 - 0x488) / 8];
        void (*SoulChanged)(Entity*, void*);
    }* methods;
    unsigned handle;
    byte pad[0x58 - 12];
    short index;
    byte gap[0xd00 - 0x5a];
    unsigned titan;
    byte gap2[0x1770 - 0xd04];
    unsigned soul;
};

struct Slot
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct Flags { byte pad[0x40]; short entries[0x10000]; };
struct Globals { byte pad[0x78]; Flags* flags; };

extern "C" Slot g_slots_14241F1A8[];
extern "C" Globals* g_globals_14D4EC368;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void SetTitan_140D0FDF0(unsigned*, Entity*);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle != 0xffffffff)
    {
        Slot& slot = g_slots_14241F1A8[u16(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}
}

// @decomp va=0x140cd7c80 symbol=SetTitanSoul_140CD7C80 status=cleaned name=SetTitanSoul subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTitanSoul_140CD7C80(Entity* self, Entity* soul)
{
    self = (Entity*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self));
    if (soul && !soul->methods->IsTitanSoul(soul))
    {
        Error_1408DDB70("titanSoul is not a titan soul.");
        return;
    }

    Entity* old = self->methods->GetTitanSoul(self);
    if (soul)
    {
        if (old)
        {
            Error_1408DDB70("Titan already has a soul.");
            return;
        }
        if (Entity* owner = Resolve(soul->titan))
            SetTitanSoul_140CD7C80(owner, nullptr);
    }
    else
    {
        if (!old)
            return;
        if (Resolve(old->titan))
        {
            if (old->index != -1)
                _InterlockedOr16(&g_globals_14D4EC368->flags->entries[old->index], 0x200);
            old->titan = 0xffffffff;
        }
    }

    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(Resolve(self->soul)), &address);
    Entity* current = reinterpret_cast<Entity*>(address);
    if (current != soul)
    {
        self->methods->SoulChanged(self, &self->soul);
        if (soul)
            self->soul = soul->handle;
        else
            self->soul = 0xffffffff;
    }
    if (soul)
        SetTitan_140D0FDF0(&soul->titan, self);
}
} // namespace src_m7
