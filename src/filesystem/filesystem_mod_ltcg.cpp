// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <cstring>
#include <new>

// --- Merged from zq2p_material_callback.cpp ---
namespace src_m0 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}

static FORCEINLINE u64 CallbackAddress(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

static FORCEINLINE u32 Index(u32 value)
{
    u32 result;
    _addcarry_u32(0, value, 0, &result);
    return result;
}

using Callback = void (*)(void*);
struct CallbackEntry
{
    Callback callback;
    void* context;
};

struct MaterialSystem
{
    byte reserved[0x960];
    CallbackEntry* callbacks;
    ptrdiff_t capacity;
    ptrdiff_t growth;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize - prior % nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (growth < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, growth, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;

        CallbackEntry*& storage = callbacks;
        if (storage)
            callbacks = static_cast<CallbackEntry*>(Memory()->Reallocate(storage, capacity * sizeof(CallbackEntry)));
        else
        {
            size_t bytes = nNew * sizeof(CallbackEntry);
            callbacks = static_cast<CallbackEntry*>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x1403bddd0 symbol=MaterialSystem_AddCallback_1403BDDD0 status=cleaned name=CMaterialSystem::AddCallback subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool MaterialSystem_AddCallback_1403BDDD0(MaterialSystem* material, Callback callback, void* context)
{
    CallbackEntry entry;
    material = reinterpret_cast<MaterialSystem*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(material))));
    entry.callback = callback;
    entry.context = context;
    Callback check = reinterpret_cast<Callback>(CallbackAddress(reinterpret_cast<u64>(callback)));
    int index = 0;
    _ReadWriteBarrier();
    const int count = material->count;
    if (count > 0)
    {
        ptrdiff_t extent = count;
        ptrdiff_t visited = index;
        const CallbackEntry* current = material->callbacks;
        do
        {
            if (current->callback == check && current->context == entry.context)
                goto found;
            index = Index(index) + 1;
            ++visited;
            ++current;
        } while (visited < extent);
    }
append:
    if (static_cast<ptrdiff_t>(count + 1) - material->capacity > 0)
        material->EnsureCapacity(static_cast<ptrdiff_t>(count + 1));
    ++material->count;
    material->callbacks[count] = entry;
    return true;
found:
    if (index == -1)
        goto append;
    return false;
}
} // namespace src_m0

// --- Merged from zq2p_symbol_node.cpp ---
namespace src_m1 {
// Allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = unsigned;
struct Node
{
    Index left, right, parent, tag;
    void* first;
    unsigned short symbol;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= 0xffffffffLL)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x1403a6be0 symbol=NewTreeNode_1403a6be0 status=cleaned name=NewTreeNode subsys=files_and_rpak
extern "C" Index NewTreeNode_1403a6be0(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    auto offset = _mm_cvtsi128_si32(_mm_cvtsi32_si128(index));

    const_cast<Node* volatile&>(tree->memory)[unsigned(offset)].symbol = 0xffff;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m1

// --- Merged from zq2p_zip_node.cpp ---
namespace src_m2 {
// Allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    unsigned short name;
    int size;
    void* data;
    unsigned long long storage;
    int type;
    unsigned long long offset, extra;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" void InitSymbol_14047FE40(unsigned short*, const char*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140392ab0 symbol=NewTreeNode_140392AB0 status=cleaned name=NewTreeNode subsys=files_and_rpak
extern "C" Index NewTreeNode_140392AB0(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    _ReadWriteBarrier();
    Node& entry = tree->memory[index];
    unsigned short invalid = 0xffff;
    auto* name = &reinterpret_cast<Node*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(&entry))))->name;
    entry.name = invalid;
    InitSymbol_14047FE40(name, "");
    entry.size = 0;
    entry.data = nullptr;
    entry.storage = 0;
    entry.type = 0;
    entry.offset = 0;
    entry.extra = 0;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m2

// --- Merged from zqfr_apply_material.cpp ---
namespace src_m3 {
// Material system: applies KeyValues parameters from a source material definition to a destination.

namespace MaterialValueTree
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
    virtual int Symbol(const char*, bool);
    virtual const char* Name(int);
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetSymbol(int*, const char*, bool);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    void* string;
    void* wideString;
    void* value;
    byte reserved[8];
    union
    {
        int flags;
        struct { signed char type; byte options; u16 nameHigh; };
    };
    Key* peer;
    static FORCEINLINE Key* Next(Key* key) { return key ? key->peer : nullptr; }
    Key* child;
    Key* chain;
    void* data;


    FORCEINLINE const char* Name()
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->Name((nameHigh << 8) | nameLow);
    }
};
}
using namespace MaterialValueTree;
extern "C" {
Key* FindKey_1404744E0(Key*, const char*, bool);
float KeyValues_GetFloat_140474A20(Key*, const char*, float);
int ParseInteger_1411ADD80(void*);
int ParseWideInteger_1411ADD54(void*);
const char* GetString_140474AE0(Key*, const char*, const char*);
void SetString_140474FD0(Key*, const char*);
}

static FORCEINLINE int ReadInt(Key* value)
{
    if (!value) return 0;
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->string);
        case 3:
            return static_cast<int>(*reinterpret_cast<float*>(&value->value));
        case 5:
            return ParseWideInteger_1411ADD54(value->wideString);
        case 7:
            return 0;
        default:
            return *reinterpret_cast<int*>(&value->value);
    }
}


static FORCEINLINE Key* FindSection(Key* key)
{
    while (key && key->type != 0)
        key = key->peer;
    return key;
}

// @decomp va=0x1403af490 symbol=ApplyMaterialValues_1403AF490 status=cleaned name=ApplyMaterialValues subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ApplyMaterialValues_1403AF490(Key* dest, Key* source, bool replace)
{
    for (Key* key = source ? source->child : nullptr; key; key = Key::Next(key))
    {
        if (replace && !FindKey_1404744E0(dest, key->Name(), false))
            continue;

        switch (key ? key->type : 0)
        {
            case 1:
            {
                const char* name = key->Name();
                const char* value = GetString_140474AE0(key, nullptr, "");
                if (Key* node = FindKey_1404744E0(dest, name, true))
                    SetString_140474FD0(node, value);
                break;
            }
            case 2:
            {
                int value = ReadInt(key);
                if (Key* node = FindKey_1404744E0(dest, key->Name(), true))
                {
                    *reinterpret_cast<int*>(&node->value) = value;
                    node->type = 2;
                }
                break;
            }
            case 3:
            {
                const char* name = key->Name();
                float value = KeyValues_GetFloat_140474A20(key, nullptr, 0);
                if (Key* node = FindKey_1404744E0(dest, name, true))
                {
                    *reinterpret_cast<float*>(&node->value) = value;
                    node->type = 3;
                }
                break;
            }
            case 4:
            {
                void* value = key->type != 4 ? nullptr : key->value;
                if (Key* node = FindKey_1404744E0(dest, key->Name(), true))
                {
                    node->value = value;
                    node->type = 4;
                }
                break;
            }
        }
    }
    if (replace)
    {
        for (Key* section = FindSection(dest ? dest->child : nullptr); section; section = FindSection(Key::Next(section)))
        {
            Key* patch = FindKey_1404744E0(source, section ? section->Name() : "", false);
            if (patch && !patch->type)
                ApplyMaterialValues_1403AF490(section, patch, replace);
        }
    }
}
} // namespace src_m3

// --- Merged from zqfr_baseline.cpp ---
namespace src_m4 {
// Persistence: reads persistence baseline data fields from a network bit reader.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct PersistenceBitReader
{
    void* vtable;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE int One()
    {
        int result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word = bits == 32 ? 0 : word >> bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};

extern "C" {
static DECOMP_NOINLINE bool BitRead_ReadString(PersistenceBitReader* reader, char* output, int capacity, bool, int* length)
{
    bool truncated = false;
    int count = 0;
    while (char c = char(reader->Read(8)))
    {
        if (count < capacity - 1)
            output[count++] = c;
        else
            truncated = true;
    }
    output[count] = 0;
    if (length)
        *length = count;
    return !reader->overflow && !truncated;
}

}
// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadPersistenceString(PersistenceBitReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}

namespace
{
struct Field
{
    const char* name;
    int type;
    byte pad[0x1c];
    int length;
};
struct Entry
{
    Field* field;
    size_t offset;
    size_t index;
    size_t flags;
};
struct Schema { Entry entries[16000]; size_t count; };
extern "C" Schema g_Schema_1635172E8;
extern "C" byte g_ReaderTable_141354010[];
extern "C" void Error_140464C60(const char*, ...);
}

// @decomp va=0x140361300 symbol=ReceivePersistenceBaseline_140361300 status=cleaned name=ReceivePersistenceBaseline subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ReceivePersistenceBaseline_140361300(PersistenceBitReader* reader, byte* data)
{
    reader->vtable = g_ReaderTable_141354010;
    for (size_t i = 0; i < g_Schema_1635172E8.count; ++i)
    {
        auto& entry = g_Schema_1635172E8.entries[i];
        auto field = entry.field;
        switch (field->type)
        {
        case 0:
            data[entry.offset] = byte(reader->One());
            break;
        case 1:
            *reinterpret_cast<u32*>(data + entry.offset) = reader->Read(32);
            break;
        case 2:
        {
            union { u32 bits; float value; } number;
            number.bits = reader->Read(32);
            *reinterpret_cast<float*>(data + entry.offset) = number.value;
            break;
        }
        case 3:
            if (!BitRead_ReadString(reader, reinterpret_cast<char*>(data + entry.offset), field->length, false, nullptr))
            {
                Error_140464C60("PersistenceRecieveBaseline() error receiving string for item #%llu (\"%s\").", i, entry.field->name);
                return false;
            }
            break;
        case 4:
            data[entry.offset] = byte(reader->Read(8));
            break;
        default:
            return false;
        }
    }
    return true;
}
} // namespace src_m4

// --- Merged from zqfr_copy_material.cpp ---
namespace src_m5 {
// Material system: copies material parameter KeyValues between definitions.

namespace CopyValueTree
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
    virtual int Symbol(const char*, bool);
    virtual const char* Name(int);
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetSymbol(int*, const char*, bool);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    void* string;
    void* wideString;
    void* value;
    byte reserved[8];
    union
    {
        int flags;
        struct { signed char type; byte options; u16 nameHigh; };
    };
    Key* peer;
    static FORCEINLINE Key* Next(Key* key) { return key ? key->peer : nullptr; }
    Key* child;
    Key* chain;
    void* data;


    FORCEINLINE const char* Name()
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->Name((nameHigh << 8) | nameLow);
    }
};
}
using namespace CopyValueTree;
extern "C" {
Key* FindKey_1404744E0(Key*, const char*, bool);
float KeyValues_GetFloat_140474A20(Key*, const char*, float);
int KeyValues_GetInt(Key*, const char*, int);
const char* GetString_140474AE0(Key*, const char*, const char*);
void SetString_140474FD0(Key*, const char*);
}

static FORCEINLINE Key* FindValue(Key* key)
{
    while (key && key->type == 0)
        key = key->peer;
    return key;
}

// @decomp va=0x1403af800 symbol=CopyMaterialValues_1403AF800 status=cleaned name=CopyMaterialValues subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CopyMaterialValues_1403AF800(Key* source, Key* dest)
{
    for (Key* key = FindValue(source ? source->child : nullptr); key; key = FindValue(Key::Next(key)))
    {
        switch (key ? key->type : 0)
        {
            case 1:
            {
                const char* name = key ? key->Name() : "";
                const char* value = GetString_140474AE0(key, nullptr, "");
                if (Key* node = FindKey_1404744E0(dest, name, true))
                    SetString_140474FD0(node, value);
                break;
            }
            case 2:
            {
                const char* name = key ? key->Name() : "";
                int value = KeyValues_GetInt(key, nullptr, 0);
                if (Key* node = FindKey_1404744E0(dest, name, true))
                {
                    *reinterpret_cast<int*>(&node->value) = value;
                    node->type = 2;
                }
                break;
            }
            case 3:
            {
                const char* name = key ? key->Name() : "";
                float value = KeyValues_GetFloat_140474A20(key, nullptr, 0);
                if (Key* node = FindKey_1404744E0(dest, name, true))
                {
                    *reinterpret_cast<float*>(&node->value) = value;
                    node->type = 3;
                }
                break;
            }
            case 4:
            {
                void* value = key && key->type == 4 ? key->value : nullptr;
                if (Key* node = FindKey_1404744E0(dest, key ? key->Name() : "", true))
                {
                    node->value = value;
                    node->type = 4;
                }
                break;
            }
        }
    }
}
} // namespace src_m5

// --- Merged from zqfr_material_settings.cpp ---
namespace src_m6 {
// Material system: refreshes material LOD settings and queues render-thread updates.

namespace
{
struct Texture
{
    void** methods;
};
struct Links
{
    u16 left;
    u16 right;
    u16 parent;
    u16 tag;
};
struct Node
{
    u64 key;
    Texture* texture;
    Links links;
};
struct TextureTree
{
    void* less;
    Node* nodes;
    u8 reserved[16];
    u16 root;
    u16 size;
};

struct MaterialSystem
{
    u8 prefix[0x3d0];
    TextureTree textures;
    u8 pad[0x940 - 0x3d0 - sizeof(TextureTree)];
    void (**callbacks)();
    u8 pad2[16];
    int count;
};
struct CommandBuffer
{
    u64 reserved;
    u8* data;
    u32 offset;
};
extern "C" Links* TreeLinks_1403B2D20(TextureTree*, u16);
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Commit_1403DF1B0(u32);
extern "C" void IssueQueuedCall_140223EB0(CommandBuffer*);
extern "C" void SetClampedRenderLod_140414280(int);
extern "C" int g_Lod_1635A6508;
extern "C" volatile float g_Distance_1635A650C;
extern "C" volatile float g_Scale_1635A6510;
extern "C" u32 g_RenderFlags_1635A651C;
extern "C" void Play_1403CBA80(CommandBuffer*);
extern "C" void Exec_1404142F0(bool, float, float);

static DECOMP_NOINLINE void QueuedRender_PushBoolFloatFloat(void*, bool flag, float a, float b)
{
    struct Cmd
    {
        void (*execute)(bool, float, float);
        bool flag;
        u8 pad[3];
        float a;
        float b;
        u32 reserved;
    };
    CommandBuffer* buffer = Reserve_1403DE660(Play_1403CBA80, sizeof(Cmd), 7);
    auto cmd = reinterpret_cast<Cmd*>(buffer->data + buffer->offset);
    std::memset(&cmd->flag, 0, 16);
    cmd->execute = Exec_1404142F0;
    cmd->a = a;
    cmd->b = b;
    cmd->flag = flag;
    Commit_1403DF1B0(sizeof(Cmd));
}

FORCEINLINE u16 Leftmost(TextureTree* tree, u16 index)
{
    while (TreeLinks_1403B2D20(tree, index)->left != 0xffff)
        index = TreeLinks_1403B2D20(tree, index)->left;
    return index;
}

FORCEINLINE u16 NextTexture(TextureTree* tree, u16 index)
{
    const u16 right = TreeLinks_1403B2D20(tree, index)->right;
    const auto* links = TreeLinks_1403B2D20(tree, index);
    if (right != 0xffff)
        return Leftmost(tree, links->right);

    u16 parent = links->parent;
    while (TreeLinks_1403B2D20(tree, TreeLinks_1403B2D20(tree, index)->parent)->right == index)
    {
        index = parent;
        if (index == 0xffff)
            break;
        parent = TreeLinks_1403B2D20(tree, index)->parent;
    }
    return parent;
}
}

// @decomp va=0x1403be010 symbol=RefreshMaterialSettings_1403BE010 status=cleaned name=RefreshMaterialSettings subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RefreshMaterialSettings_1403BE010(MaterialSystem* self)
{
    auto* tree = &self->textures;
    for (u16 index = Leftmost(tree, tree->root); index != 0xffff; index = NextTexture(tree, index))
    {
        auto* material = self->textures.nodes[index].texture;
        if (material)
            reinterpret_cast<void (*)(Texture*)>(material->methods[0x4a8 / 8])(material);
    }

    struct Command { void (*execute)(int); int lod; int pad; };
    int lod = g_Lod_1635A6508;
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660(IssueQueuedCall_140223EB0, size, size - 9);
    u64 address;
    _addcarry_u64(0, buffer->offset, u64(buffer->data), &address);
    auto command = reinterpret_cast<Command*>(address);
    std::memset(&command->lod, 0, sizeof(u64));
    command->execute = SetClampedRenderLod_140414280;
    command->lod = lod;
    Commit_1403DF1B0(sizeof(Command));

    QueuedRender_PushBoolFloatFloat(self, (g_RenderFlags_1635A651C >> 26) & 1, g_Distance_1635A650C, g_Scale_1635A6510);
    for (int i = 0; i < self->count; ++i)
    {
        auto base = _mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(self->callbacks)));
        reinterpret_cast<void (**)()>(base)[i]();
    }
}
} // namespace src_m6

// --- Merged from zqfr_persistence.cpp ---
namespace src_m7 {
// Persistence: reads and parses a versioned persistence schema definition.

namespace
{
struct Reader
{
    void* table;
    bool overflow;
};
extern "C" {
extern byte g_ReaderTable_141353F18[];
extern bool g_Loaded_14C198A98;
extern u64 g_Version_163514D48;
extern int g_Count_163597658;
extern bool g_Changed_141718563;
extern u64 g_Entries_167110C28;
extern u64 g_Capacity_167110C20;
extern byte g_Compressed_167140C30[];
extern u64 g_Size_14C198A90;

int Format_14047CBE0(char*, size_t, const char*, ...);
char* FormatString_256_14029A4D0(char*, const char*, ...);
void ReadBits_14047A470(Reader*, void*, int);
int Decompress_14114DFC0(char*, unsigned*, byte*, unsigned, int, int);

void Error_140464C60(const char*, ...);
}
FORCEINLINE void FormatVersion(char* dest, u64 version)
{
    dest[0] = 0;
    if (!version)
        Format_14047CBE0(dest, 128, "INVALID-%d", int(version));
    else if (version <= 0xffff)
        Format_14047CBE0(dest, 128, "LEGACY-%d", int(version));
    else
        Format_14047CBE0(dest, 128, "DG-%016llX", version);
}
}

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
    byte swapFlags;
};

static FORCEINLINE bool CheckGet(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE void Skip(Buffer* b, ptrdiff_t n, ptrdiff_t capacity)
{
    u64 base;
    _subborrow_u64(0, b->get, capacity, &base);
    b->get = base + n - 1;
    ptrdiff_t pos = b->get;
    if (pos > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (pos + 1 <= b->offset || pos + 1 > b->offset + b->capacity)
        b->getOverflow(b, -1);
}

extern "C" ptrdiff_t PeekLineLength_14047E0E0(Buffer*);

static FORCEINLINE void Get(Buffer* b, void* output, ptrdiff_t size)
{
    if (size > 0 && CheckGet(b, size))
    {
        memcpy(output, b->data + (b->get - b->offset), size);
        b->get += size;
    }
}

static FORCEINLINE void GetLine(Buffer* b, char* output, ptrdiff_t capacity)
{
    if (b->error)
    {
        *output = 0;
        return;
    }
    ptrdiff_t n = PeekLineLength_14047E0E0(b);
    if (!n)
    {
        *output = 0;
        b->error |= 2;
    }
    else if (n <= capacity)
    {
        Get(b, output, n - 1);
        output[n - 1] = 0;
    }
    else
    {
        Get(b, output, capacity - 1);
        output[capacity - 1] = 0;
        Skip(b, n, capacity);
    }
}

struct Field
{
    const char* name;
    int type;
    size_t offset;
    s64 count;
    size_t stride;
    size_t definition;
};

struct Definition
{
    const char* name;
    size_t base, size;
    Field* fields;
    size_t capacity;
    size_t count;
};

struct Entry
{
    Field* field;
    size_t offset;
    size_t index;
    size_t flags;
};

struct Key { size_t offset, index; };
struct Node
{
    size_t left, right, parent, color;
    Key key;
};
struct Tree
{
    bool (*less)(const Key&, const Key&);
    Node* nodes;
    size_t capacity, grow, root, count;
};
struct Schema
{
    Field fields[2000];
    size_t fieldCount;
    byte pad17708[0x20710 - 0x17708];
    unsigned scriptVersion;
    u64 version;
    size_t dataSize;
    byte pad20728[0x22530 - 0x20728];
    Definition definitions[40];
    size_t definitionCount;
    Entry entries[16000];
    size_t count;
    byte pad9fcc0[0xa26c0 - 0x9fcc0];
    byte names[0xa2f80 - 0xa26c0];
    Tree offsets;
};
static_assert(offsetof(Schema, offsets) == 0xa2f80, "Schema layout");
struct Allocator { void** methods; };

extern "C" {
extern Schema g_Schema_1634F4630;
extern Allocator* g_Allocator_14D40B538;
Allocator* CreateGlobalMemAlloc();
void ClearOffsets_1403629A0(Tree*);
void ClearNames_140362D00(void*);
void PurgeTree_140362EA0(void*);
bool NoGet_1401F9930(Buffer*, ptrdiff_t);
bool PutOverflow_14047F000(Buffer*, ptrdiff_t);
bool EatComment_14047DD40(Buffer*);
bool ParseLine_14035E960(char*, Schema*, Buffer*, Definition*, size_t*, size_t*);
bool BuildIndexes_14035E6B0(Schema*, Definition*, size_t, Field**, size_t, size_t);
Node* TreeLinks_1403631E0(Tree*, size_t);
size_t AllocateNode_140363030(Tree*);
void Tree_InsertRebalance_1403633B0(Tree*, size_t);
}

static FORCEINLINE void InsertOffset(Tree* tree, const Key& key)
{
    size_t current = tree->root;
    size_t parent = size_t(-1);
    bool left = false;
    while (current != size_t(-1))
    {
        parent = current;
        bool less = tree->less(key, tree->nodes[current].key);
        auto links = TreeLinks_1403631E0(tree, current);
        if (less)
        {
            current = links->left;
            left = true;
        }
        else
        {
            current = links->right;
            left = false;
        }
    }
    size_t index = AllocateNode_140363030(tree);
    auto& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = size_t(-1);
    node.color = 0;
    if (parent == size_t(-1))
        tree->root = index;
    else if (left)
        tree->nodes[parent].left = index;
    else
        tree->nodes[parent].right = index;
    Tree_InsertRebalance_1403633B0(tree, index);
    ++tree->count;
    tree->nodes[index].key = key;
}

struct TextBuffer : Buffer
{
    ~TextBuffer()
    {
        if (grow >= 0 && data)
        {
            auto alloc = g_Allocator_14D40B538;
            if (!alloc)
                g_Allocator_14D40B538 = alloc = CreateGlobalMemAlloc();
            reinterpret_cast<void (*)(Allocator*, void*)>(alloc->methods[5])(alloc, data);
        }
    }
};

extern "C" {
static DECOMP_NOINLINE bool Parse_14035F1B0(char* source, size_t size, void*, Schema* schema, u64 version)
{
    memset(schema, 0, offsetof(Schema, pad9fcc0));
    ClearOffsets_1403629A0(&schema->offsets);
    auto root = schema->definitions;
    root->name = "";
    root->base = 0;
    schema->definitionCount = 1;
    ClearNames_140362D00(schema->names);
    PurgeTree_140362EA0(schema->names);
    Field fields[180];
    root->fields = fields;
    root->capacity = 180;
    schema->version = version;
    {
        TextBuffer buffer;
        buffer.data = reinterpret_cast<byte*>(source);
        buffer.capacity = size;
        buffer.grow = -1;
        buffer.get = 0;
        buffer.put = buffer.maxPut = size;
        buffer.error = 0;
        buffer.flags = 9;
        buffer.tabs = 0;
        buffer.offset = 0;
        buffer.getOverflow = NoGet_1401F9930;
        buffer.putOverflow = PutOverflow_14047F000;
        buffer.swapFlags = 0;
        size_t position = 0, depth = 0;
        while (buffer.maxPut != buffer.get)
        {
            if ((buffer.flags & 1) && !buffer.error)
            {
                while (CheckGet(&buffer, 1))
                {
                    byte c = buffer.data[buffer.get - buffer.offset];
                    if ((c < 9 || c > 13) && c != ' ')
                        break;
                    ++buffer.get;
                }
            }
            if (buffer.maxPut == buffer.get)
                break;
            if (EatComment_14047DD40(&buffer))
                continue;
            if (buffer.maxPut == buffer.get)
                break;
            if (buffer.error)
            {
                Error_140464C60("Read buffer has gone invalid before buffer.GetLine()");
                return false;
            }
            char line[128];
            GetLine(&buffer, line, sizeof(line));
            if (buffer.error)
            {
                Error_140464C60("Read buffer has gone invalid inside of buffer.GetLine()");
                return false;
            }
            if (!*line)
                break;
            if (!ParseLine_14035E960(line, schema, &buffer, root, &position, &depth))
                return false;
        }
    }

    size_t count = root->count;
    if (schema->fieldCount + count > 2000)
        Error_140464C60("Hit PDATA_MAX_ITEMS_DEFS limit of %llu items.", size_t(2000));
    root->fields = schema->fields + schema->fieldCount;
    schema->fieldCount += count;
    root->capacity = count;
    memcpy(root->fields, fields, sizeof(Field) * count);
    schema->dataSize = root->size;
    if (root->size > 0x18000)
    {
        Error_140464C60("Datadef requires %llu bytes, max allowed by code is only %llu.\n", root->size, size_t(0x18000));
        return false;
    }
    Field* path[20];
    if (!BuildIndexes_14035E6B0(schema, root, 0, path, 0, 20))
    {
        Error_140464C60("Problem building datadef indexes.\n");
        return false;
    }
    for (size_t i = 0; i < schema->count; ++i)
        InsertOffset(&schema->offsets, {schema->entries[i].offset, i});
    if (!schema->scriptVersion)
    {
        if (schema->version > 0xffff)
        {
            Error_140464C60("No $SCRIPT_VERSION specified (in non-legacy pdef).");
            return false;
        }
        schema->scriptVersion = unsigned(schema->version);
    }
    return true;
}
}
}

// Parse a definition supplied directly by the caller without decompressing it.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ParsePersistenceSource(char* text, size_t length, Schema* schema, u64 version)
{
    return Parse_14035F1B0(text, length, nullptr, schema, version);
}

// @decomp va=0x140360c90 symbol=ReadPersistenceDefinition_140360C90 status=cleaned name=ReadPersistenceDefinition subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ReadPersistenceDefinition_140360C90(Reader* reader, size_t length, u64 version)
{
    reader->table = g_ReaderTable_141353F18;
    if (g_Loaded_14C198A98)
    {
        if (version == g_Version_163514D48)
            return true;
        char incoming[128], current[128], message[256];
        FormatVersion(incoming, version);
        FormatVersion(current, g_Version_163514D48);
        FormatString_256_14029A4D0(message, "loaded version %s doesn't match incoming version %s", current, incoming);
        g_Loaded_14C198A98 = false;
        g_Count_163597658 = 0;
        g_Changed_141718563 = true;
        g_Entries_167110C28 = 0;
        g_Capacity_167110C20 = 0;
    }
    char source[0x28000];
    if (length > sizeof(source))
        return false;
    ReadBits_14047A470(reader, g_Compressed_167140C30, int(length * 8));
    if (reader->overflow)
        return false;
    g_Size_14C198A90 = length;
    unsigned size = sizeof(source);
    int result = Decompress_14114DFC0(source, &size, g_Compressed_167140C30, unsigned(length), 1, 0);
    if (result < 0)
        Error_140464C60("BZ2 error %d decompressing pdef source from server.\n", result);
    if (!Parse_14035F1B0(source, size, nullptr, &g_Schema_1634F4630, version))
        Error_140464C60("Error parsing persistent data definition file received from server.\n");
    g_Loaded_14C198A98 = true;
    return true;
}
} // namespace src_m7
