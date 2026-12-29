// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include <cwchar>

// --- Merged from zq2p_append.cpp ---
namespace src_m0 {
namespace
{
struct Record { unsigned values[5]; };
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

struct RecordStorage
{
    Record* m_pMemory;       // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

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

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(Record));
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

        VectorAllocator* allocator = g_pMemAlloc_14D40B538;
        m_nAllocationCount = nNew;
        auto* existing = m_pMemory;
        if (existing)
        {
            auto memory = existing;
            s64 size = nNew;
            allocator = reinterpret_cast<VectorAllocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(allocator))));
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                size = m_nAllocationCount;
                memory = m_pMemory;
                g_pMemAlloc_14D40B538 = allocator;
            }
            m_pMemory = (Record*)allocator->Realloc(memory, size * sizeof(Record));
        }
        else
        {
            size_t nBytes = nNew * sizeof(Record);
            allocator = reinterpret_cast<VectorAllocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(allocator))));
            if (!allocator)
                g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
            m_pMemory = (Record*)allocator->Alloc(nBytes);
        }
    }
};

struct RecordVector
{
    RecordStorage m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    byte reserved[12];
    bool enabled;

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n), m_Memory.m_pMemory + index, remaining * sizeof(Record));
    }

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

}

// @decomp va=0x14038d2a0 symbol=AppendSearchEntry_14038D2A0 status=cleaned name=AppendSearchEntry subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int AppendSearchEntry_14038D2A0(RecordVector* self, const Record* record)
{
    self->enabled = true;
    int index = self->m_Size;
    self->Shift(index, 1);

    auto* out = &self->m_Memory.m_pMemory[index];
    __m128 head = _mm_loadu_ps(reinterpret_cast<const float*>(record));
    unsigned tail = record->values[4];
    _mm_storeu_ps(reinterpret_cast<float*>(out), head);
    out->values[4] = tail;
    return index;
}
} // namespace src_m0

// --- Merged from zq2p_decompress_lzma.cpp ---
namespace src_m1 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* unused;
        void* (*Allocate)(Allocator*, size_t);
        void* reserved[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

#pragma pack(push, 1)
struct LzmaHeader
{
    u32 ident;
    u32 uncompressedSize;
    u32 compressedSize;
    byte properties[5];
    byte payload[1];
};
#pragma pack(pop)

struct DecoderState
{
    u32 literalBits;
    u32 positionBits;
    u32 positionStates;
    u32* probabilities;
};
}

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" int DecodeLzmaStream_14037D1A0(DecoderState*, const byte*, u32, u32*, byte*, u32, u32*);

namespace
{
FORCEINLINE Allocator* GetAllocator()
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc();
        g_Allocator_14D40B538 = allocator;
    }
    return allocator;
}

FORCEINLINE void* Allocate(size_t size)
{
    Allocator* allocator = GetAllocator();
    return allocator->methods->Allocate(allocator, size);
}

FORCEINLINE void Free(void* p)
{
    Allocator* allocator = GetAllocator();
    allocator->methods->Free(allocator, p);
}
}

// @decomp va=0x14037cfa0 symbol=DecompressLzma_14037CFA0 status=cleaned name=DecompressLzma subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool DecompressLzma_14037CFA0(const LzmaHeader* __restrict header, byte** __restrict output, u32* size, bool mode)
{
    u32 consumed;
    *output = nullptr;
    *size = 0;
    if (header->ident != 0x414d5a4c)
        return false;

    byte properties = header->properties[0];
    if (properties >= 225)
        return false;
    DecoderState state;
    // The Win64 argument home slot occupies eight bytes. The decoder
    // reuses the fourth slot for the output count after the mode is no longer needed.
    u32* written = reinterpret_cast<u32*>(&mode);
    state.positionStates = 0;
    while (properties >= 45)
    {
        properties -= 45;
        ++state.positionStates;
    }

    state.positionBits = 0;
    while (properties >= 9)
    {
        properties -= 9;
        ++state.positionBits;
    }
    state.literalBits = properties;
    const unsigned positionBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(state.positionBits));
    const unsigned literalBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(properties));
    const size_t allocationSize = sizeof(u32) * (0x736 + (0x300 << (positionBits + literalBits)));
    auto* probs = static_cast<u32*>(Allocate(allocationSize));
    state.probabilities = probs;
    if (!state.probabilities)
        return false;

    byte* buffer = static_cast<byte*>(Allocate(header->uncompressedSize));
    if (!buffer)
        return false;

    const int result = DecodeLzmaStream_14037D1A0(&state, header->payload, header->compressedSize,
        &consumed, buffer, header->uncompressedSize, written);
    Free(probs);
    if (result == 0 && header->uncompressedSize == *written)
    {
        *size = header->uncompressedSize;
        *output = buffer;
        return true;
    }
    Free(buffer);
    return false;
}
} // namespace src_m1

// --- Merged from zq2p_large_node.cpp ---
namespace src_m2 {
// Allocates a red-black tree node, growing pool storage when empty.

namespace
{
using Index = long long;
struct Node
{
    Index left, right, parent, tag;
    long long value[2];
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

    bool Valid(const Iterator& it) const { return size_t(it.index) < size_t(capacity); }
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

static __forceinline void Grow(Tree& list, long long capacity)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = capacity + 1;
    if (step)
    {
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        if (capacity >= requested)
            goto allocate;
        do { capacity *= 2; } while (capacity < requested);
    }
    _ReadWriteBarrier();
    if (capacity < requested)
    {
        if (!capacity && requested < 0)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }

allocate:
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        list.capacity = capacity;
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
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140363030 symbol=NewTreeNode_140363030 status=cleaned name=NewTreeNode subsys=files_and_rpak
extern "C" Index NewTreeNode_140363030(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        long long limit = _mm_cvtsi128_si64(_mm_cvtsi64_si128(tree->capacity));
        if (size_t(it.index) >= size_t(limit))
        {
            Grow(*tree, limit);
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
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m2

// --- Merged from zq2p_localize_construct.cpp ---
namespace src_m3 {
namespace
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

struct Token
{
    byte links[16];
    int offset;
    byte reserved[12];
};
struct Localize
{
    byte pad[0x50];
    Token* tokens;
    byte pad58[0x48];
    wchar_t* values;
};

extern "C" const wchar_t* GetWString_140474C80(void*, const char*, const wchar_t*);
extern "C" wchar_t* Copy_1411BC214(wchar_t*, const wchar_t*, size_t);
extern "C" const wchar_t* FindChar_14119F178(const wchar_t*, wchar_t);
}

// @decomp va=0x1403a65d0 symbol=Localize_ConstructString_1403A65D0 status=cleaned name=Localize::ConstructString subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Localize_ConstructString_1403A65D0(Localize* self, wchar_t* output, int bytes, u32 index, void* params)
{
    if (bytes < 1)
        return;
    *output = 0;
    int remaining = bytes / sizeof(wchar_t);
    const wchar_t* format = index == 0xffffffff ? nullptr : self->values + self->tokens[index].offset;
    if (!format)
    {
        Copy_1411BC214(output, L"[unknown string]", bytes / sizeof(wchar_t));
        return;
    }
    for (; *format && remaining > 0;)
    {
        const wchar_t* next;
        if (format[0] == L'%')
        {
            if (format[1] == L's')
            {
                if (format[2] >= L'0' && format[2] <= L'9')
                    goto literal;
            }
            else if (format[1] == L'%')
            {
                ++format;
                goto literal;
            }
            if (params)
            {
                const wchar_t* start = reinterpret_cast<const wchar_t*>(ByteOffset(u64(format + 1)));
                const wchar_t* end = FindChar_14119F178(start, L'%');
                if (end && *end == L'%')
                {
                    char key[32];
                    char* dst = key;
                    while (start < end && dst < key + sizeof(key) - 1)
                        *dst++ = char(*start++);
                    *dst = 0;
                    const wchar_t* text = GetWString_140474C80(params, key, L"[unknown]");
                    ptrdiff_t len = wcslen(text);
                    if (len > remaining)
                        len = remaining;
                    Copy_1411BC214(output, text, len);
                    output += len;
                    remaining -= int(len);
                    next = end;
                    goto advance;
                }
            }
        }
literal:
        *output++ = *format;
        --remaining;
        next = format;
advance:
        format = next + 1;
    }
    *output = 0;
}
} // namespace src_m3

// --- Merged from zq2p_tree.cpp ---
namespace src_m4 {
// File system balanced tree node allocation helper.

namespace
{
using Index = unsigned short;
struct Node
{
    Index left, right, parent, tag;
    void* key;
    Index value;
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

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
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
            capacity = 2;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= 0xffff)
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
        long long size = list.capacity;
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
        unsigned long long size = list.capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x1403b2b50 symbol=NewTreeNode_1403B2B50 status=cleaned name=NewTreeNode subsys=files_and_rpak
extern "C" Index NewTreeNode_1403B2B50(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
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

    tree->memory[index].value = -1;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m4

// --- Merged from zq2p_zip_remove.cpp ---
namespace src_m5 {
namespace
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

struct Record
{
    u16 symbol;
    int length;
    void* data;
    u64 offset;
    int type;
    u64 user;
    u64 owner;
};

struct Node
{
    int left;
    int right;
    int parent;
    int color;
    Record record;
};

struct Directory
{
    bool (*less)(const Record*, const Record*);
    Node* nodes;
    byte reserved[16];
    int root;
    int count;
    int firstFree;
};

struct Zip
{
    byte reserved[16];
    Directory directory;
};

union Lock
{
    struct
    {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};

struct Symbols
{
    byte reserved[0x60];
    Lock lock;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
}

extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" const char g_EmptyPath_141324120[];
extern "C" void GlobalTable47f_InitOnce_w6e();
extern "C" Symbols* g_Symbols_14D40E7D0;
extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(Lock*);
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" int ZipTree_Find_392850(Directory*, const Record*);
extern "C" Record* FileRecord_Copy_38F480(Record*, const Record*);
extern "C" void ZipTree_Unlink_140392D20(Directory*, int);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

namespace
{
FORCEINLINE void Release(Record& record)
{
    void* data = record.data;
    if (data)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            data = record.data;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, data);
    }
}
}

// @decomp va=0x1403911e0 symbol=Zip_RemoveFile_1403911E0 status=cleaned name=Zip_RemoveFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Zip_RemoveFile_1403911E0(Zip* zip, const char* name)
{
    Record key;
    key.symbol = 0xffff;
    InitSymbol_14047FE40(&key.symbol, g_EmptyPath_141324120);
    key.length = 0;
    key.data = nullptr;
    key.offset = 0;
    key.type = 0;
    key.user = 0;
    key.owner = 0;

    GlobalTable47f_InitOnce_w6e();
    Symbols* symbols = g_Symbols_14D40E7D0;
    Lock& lock = symbols->lock;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
    u16 symbol;
    FindSymbol_140480280(symbols, &symbol, name);
    u16 value = symbol;
    lock.word = 0;
    key.symbol = value;

    Directory& tree = zip->directory;
    int index = ZipTree_Find_392850(&tree, &key);
    if (index != -1)
    {
        Record copy;
        FileRecord_Copy_38F480(&copy, &tree.nodes[index].record);
        index = ZipTree_Find_392850(&tree, &copy);
        if (index != -1)
        {
            ZipTree_Unlink_140392D20(&tree, index);
            const u64 nodes = reinterpret_cast<u64>(tree.nodes);
            const u64 offset = ByteOffset(s64(index) * sizeof(Node));
            void* data = reinterpret_cast<Node*>(ByteOffset(nodes) + offset)->record.data;
            if (data)
            {
                Allocator* allocator = g_Allocator_14D40B538;
                if (!allocator)
                {
                    allocator = CreateGlobalMemAlloc();
                    data = reinterpret_cast<Node*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(nodes)) + offset)->record.data;
                    g_Allocator_14D40B538 = allocator;
                }
                allocator->methods->Free(allocator, data);
            }
            byte* current = reinterpret_cast<byte*>(tree.nodes);
            reinterpret_cast<Node*>(current + offset)->left = index;
            reinterpret_cast<Node*>(reinterpret_cast<byte*>(tree.nodes) + offset)->right = tree.firstFree;
            --tree.count;
            tree.firstFree = index;
        }
        Release(copy);
    }
    Release(key);
}
} // namespace src_m5
