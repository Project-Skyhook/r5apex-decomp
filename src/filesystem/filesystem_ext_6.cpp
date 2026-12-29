// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include "tier1/utl_tree_ops.h"

// --- Merged from fr1_zip_get_entry.cpp ---
namespace src_u0 {
// Source Engine filesystem: CZip::vfunc_4 (Zip_GetEntry) implementation.

namespace
{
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
    byte storage[0x60];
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

struct Entry
{
    u16 symbol;
    int size;
    void* data;
    u64 storage;
    int storedSize;
    u64 offset;
    u64 extra;
};

struct Node
{
    byte links[16];
    Entry entry;
};

struct Directory
{
    void* compare;
    Node* nodes;
};

struct Zip
{
    byte reserved[0x18];
    Directory directory;
};

struct ZipOutput
{
    byte reserved[0x29];
    u8 flags;
};

extern "C" void NormalizeCase_1411C1878(char*);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" const char g_EmptyPath_141324120[];
extern "C" void InitSymbols_14047FDC0();
extern "C" Symbols* g_Symbols_14D40E7D0;
extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(Lock*);
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" int ZipTree_Find_392850(void*, const Entry*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void CopyZipEntry_14047EC90(ZipOutput*, const void*, s64);
extern "C" void CopyZipText_1403909C0(const void*, int, ZipOutput*);

FORCEINLINE void FreeEntry(Entry& entry)
{
    void* data = entry.data;
    if (data)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            data = entry.data;
            _ReadWriteBarrier();
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, data);
    }
}
}

// @decomp va=0x140392140 symbol=Zip_GetEntry_140392140 status=cleaned name=CZip::vfunc_4 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Zip_GetEntry_140392140(Zip* zip, const char* name, bool asText, ZipOutput* out)
{
    char path[512];
    std::strncpy(path, name, sizeof(path));
    path[sizeof(path) - 1] = 0;
    NormalizeCase_1411C1878(path);

    Entry key;
    key.symbol = 0xffff;
    InitSymbol_14047FE40(&key.symbol, g_EmptyPath_141324120);
    key.size = 0;
    key.data = nullptr;
    key.storage = 0;
    key.storedSize = 0;
    key.offset = 0;
    key.extra = 0;

    InitSymbols_14047FDC0();
    Symbols* symbols = g_Symbols_14D40E7D0;
    Lock& lock = symbols->lock;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
    u16 symbol;
    FindSymbol_140480280(symbols, &symbol, path);
    u16 value = symbol;
    lock.word = 0;
    key.symbol = value;

    int index = ZipTree_Find_392850(&zip->directory, &key);
    if (index == -1)
    {
        FreeEntry(key);
        return false;
    }

    Entry& entry = zip->directory.nodes[index].entry;
    if (asText)
    {
        out->flags = (out->flags & ~4) | 1;
        CopyZipText_1403909C0(entry.data, entry.size, out);
    }
    else
    {
        out->flags &= ~5;
        CopyZipEntry_14047EC90(out, entry.data, entry.size);
    }
    FreeEntry(key);
    return true;
}
} // namespace src_u0

// --- Merged from fr1_zip_pack_delete.cpp ---
namespace src_u1 {
// Source Engine filesystem: CZipPackFile::vfunc_0 (ZipPack_Delete) implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct ZipPack
{
    const void* methods;
    byte reserved[0xd8];
    void* entries;
    size_t capacity;
    ptrdiff_t growth;
    int count;
    byte reservedFC[0x24];
    void* header;
    byte reserved128[0x20];
    byte firstTree[0x50];
    byte secondTree[0x50];
    byte reserved1E8[8];
    void* mappedFile;
};

extern "C" const void* g_ZipPackVTable_141356038[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
extern "C" void ClearTree_14047C140(void*);
extern "C" void DestroyTree_14047C010(void*);
extern "C" void DestroyPack_14037E130(ZipPack*);
extern "C" void FreeStorage_14117FCF0(void*, size_t);

FORCEINLINE void Free(void*& ptr)
{
    void* allocation = ptr;
    if (allocation)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = InitAllocator_140462930();
            allocation = ptr;
            _ReadWriteBarrier();
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, allocation);
    }
}
FORCEINLINE void Purge(ZipPack* pack)
{
    if (pack->growth >= 0)
    {
        if (pack->entries)
        {
            Free(pack->entries);
            pack->entries = nullptr;
        }
        pack->capacity = 0;
    }
}
}

// @decomp va=0x140381ae0 symbol=ZipPack_Delete_140381AE0 status=cleaned name=CZipPackFile::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE ZipPack* ZipPack_Delete_140381AE0(ZipPack* pack, unsigned flags)
{
    pack->methods = g_ZipPackVTable_141356038;
    if (pack->header)
    {
        if (!pack->mappedFile)
            Free(pack->header);
        pack->header = nullptr;
    }
    ClearTree_14047C140(pack->firstTree);
    ClearTree_14047C140(pack->secondTree);
    DestroyTree_14047C010(pack->secondTree);
    DestroyTree_14047C010(pack->firstTree);
    pack->count = 0;
    Purge(pack);
    Purge(pack);
    DestroyPack_14037E130(pack);
    if (flags & 1)
        FreeStorage_14117FCF0(pack, sizeof(*pack));
    return pack;
}
} // namespace src_u1

// --- Merged from fr1_zip_pack_name.cpp ---
namespace src_u2 {
// Source Engine filesystem: CZipPackFile::vfunc_6 (ZipPack_GetName) implementation.

namespace
{
struct ZipEntry
{
    byte metadata[16];
    u32 symbol;
};

struct ZipNameTable
{
    struct Methods
    {
        void* reserved[42];
        void (*CopyName)(ZipNameTable*, const u32*, char*, ptrdiff_t);
    }* methods;
};

struct ZipPack
{
    byte reserved[0xD8];
    ZipNameTable* names;
    ZipEntry* entries;
};
}

// @decomp va=0x140380db0 symbol=ZipPack_GetName_140380DB0 status=cleaned name=CZipPackFile::vfunc_6 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ZipPack_GetName_140380DB0(ZipPack* pack, int entry, char* name, ptrdiff_t capacity)
{
    if (entry >= 0)
    {
        ZipNameTable* names = pack->names;
        names->methods->CopyName(names, &pack->entries[entry].symbol, name, capacity);
        return true;
    }

    std::strncpy(name, "unknown", capacity);
    if (capacity > 0)
        name[capacity - 1] = 0;
    return false;
}
} // namespace src_u2

// --- Merged from fr1_zip_read_entry.cpp ---
namespace src_u3 {
// Source Engine filesystem: Zip_ReadEntry implementation.

namespace
{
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
    byte storage[0x60];
    Lock lock;
};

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

struct Entry
{
    u16 symbol;
    int size;
    void* data;
    u64 storage;
    int storedSize;
    u64 offset;
    u64 fileOffset;
};

struct Node
{
    byte links[16];
    Entry entry;
};

struct Directory
{
    void* compare;
    Node* nodes;
};

struct Zip
{
    byte reserved[0x10];
    Directory directory;
};

struct ZipOutput
{
    byte reserved[0x29];
    u8 flags;
};

extern "C" void NormalizeCase_1411C1878(char*);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" const char g_EmptyPath_141324120[];
extern "C" void InitSymbols_14047FDC0();
extern "C" Symbols* g_Symbols_14D40E7D0;
extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(Lock*);
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" int ZipTree_Find_392850(void*, const Entry*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void CopyZipEntry_14047EC90(ZipOutput*, const void*, s64);
extern "C" void CopyZipText_1403909C0(const void*, int, ZipOutput*);
extern "C" __declspec(dllimport) u32 SetFilePointer(intptr_t, s32, s32*, u32);
extern "C" __declspec(dllimport) u32 GetLastError();
extern "C" __declspec(dllimport) int ReadFile(intptr_t, void*, u32, u32*, void*);

union FileOffset
{
    u64 value;
    struct
    {
        s32 low;
        s32 high;
    } words;
};

FORCEINLINE void Free(void* data)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    allocator->methods->Free(allocator, data);
}

FORCEINLINE void FreeEntry(Entry& entry)
{
    void* data = entry.data;
    if (data)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            data = entry.data;
            _ReadWriteBarrier();
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, data);
    }
}
}

// @decomp va=0x140390f70 symbol=Zip_ReadEntry_140390F70 status=cleaned name=Zip_ReadEntry subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Zip_ReadEntry_140390F70(Zip* zip, intptr_t file, const char* name, bool asText, ZipOutput* out)
{
    char path[512];
    std::strncpy(path, name, sizeof(path));
    path[sizeof(path) - 1] = 0;
    NormalizeCase_1411C1878(path);

    Entry key;
    key.symbol = 0xffff;
    InitSymbol_14047FE40(&key.symbol, g_EmptyPath_141324120);
    key.size = 0;
    key.data = nullptr;
    key.storage = 0;
    key.storedSize = 0;
    key.offset = 0;
    key.fileOffset = 0;

    InitSymbols_14047FDC0();
    Symbols* symbols = g_Symbols_14D40E7D0;
    Lock& lock = symbols->lock;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
    u16 symbol;
    FindSymbol_140480280(symbols, &symbol, path);
    u16 value = symbol;
    lock.word = 0;
    key.symbol = value;

    int index = ZipTree_Find_392850(&zip->directory, &key);
    bool found;
    if (index != -1)
    {
        const Entry& entry = zip->directory.nodes[index].entry;
        Allocator* allocator = g_Allocator_14D40B538;
        size_t bytes = entry.size;
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            g_Allocator_14D40B538 = allocator;
        }
        void* data = allocator->methods->Allocate(allocator, bytes);

        FileOffset position;
        position.value = entry.fileOffset;
        position.words.low = SetFilePointer(file, position.words.low, &position.words.high, 0);
        if (position.words.low == -1)
            GetLastError();

        u32 count = entry.size;
        u32 read;
        if (ReadFile(file, data, count, &read, nullptr) && read == count)
        {
            if (asText)
            {
                out->flags = (out->flags & ~4) | 1;
                CopyZipText_1403909C0(data, entry.size, out);
            }
            else
            {
                out->flags &= ~5;
                CopyZipEntry_14047EC90(out, data, entry.size);
            }
            Free(data);
            found = true;
            goto done;
        }
        Free(data);
    }
    found = false;
done:
    FreeEntry(key);
    return found;
}
} // namespace src_u3

// --- Merged from fr1_zip_release_header.cpp ---
namespace src_u4 {
// Source Engine filesystem: CZipPackFile::vfunc_8 (ZipPack_ReleaseHeader) implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct ZipPack
{
    byte reserved[0x120];
    void* header;
    byte reserved128[0xc8];
    void* mappedFile;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
}

// @decomp va=0x140381080 symbol=ZipPack_ReleaseHeader_140381080 status=cleaned name=CZipPackFile::vfunc_8 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ZipPack_ReleaseHeader_140381080(ZipPack* pack)
{
    void* allocation = pack->header;
    if (allocation)
    {
        if (!pack->mappedFile)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = InitAllocator_140462930();
                allocation = pack->header;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, allocation);
        }
        pack->header = nullptr;
    }
}
} // namespace src_u4

// --- Merged from fr1_zip_tree_unlink_large.cpp ---
namespace src_u5 {
// Source Engine filesystem: ZipTree_Unlink implementation.

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 64>;
using Node = UtlTree::RBNode<int, 64>;
extern "C" Node* Links_140392C90(Tree*, int);
extern "C" void Rebalance_140393400(Tree*, int);

static FORCEINLINE void Replace(Tree* tree, int node, int replacement)
{
    if (node != tree->m_Root)
    {
        if (Links_140392C90(tree, Links_140392C90(tree, node)->m_Parent)->m_Left == node)
            tree->m_pElements[Links_140392C90(tree, node)->m_Parent].m_Left = replacement;
        else
            tree->m_pElements[Links_140392C90(tree, node)->m_Parent].m_Right = replacement;
    }
    else
        tree->m_Root = replacement;
}
}

// @decomp va=0x140392d20 symbol=ZipTree_Unlink_140392D20 status=cleaned name=ZipTree_Unlink subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ZipTree_Unlink_140392D20(Tree* tree, int node)
{
    if (node == -1)
        return;
    int next;
    if (Links_140392C90(tree, node)->m_Left == -1 || Links_140392C90(tree, node)->m_Right == -1)
        next = node;
    else
    {
        next = Links_140392C90(tree, node)->m_Right;
        while (Links_140392C90(tree, next)->m_Left != -1)
            next = Links_140392C90(tree, next)->m_Left;
    }

    int child = Links_140392C90(tree, next)->m_Left != -1 ?
        Links_140392C90(tree, next)->m_Left : Links_140392C90(tree, next)->m_Right;
    if (child != -1)
    {
        int parent = Links_140392C90(tree, next)->m_Parent;
        tree->m_pElements[child].m_Parent = parent;
    }
    Replace(tree, next, child);

    int color = Links_140392C90(tree, next)->m_Tag;
    if (next != node)
    {
        int parent = Links_140392C90(tree, node)->m_Parent;
        tree->m_pElements[next].m_Parent = parent;
        int right = Links_140392C90(tree, node)->m_Right;
        tree->m_pElements[next].m_Right = right;
        int left = Links_140392C90(tree, node)->m_Left;
        tree->m_pElements[next].m_Left = left;
        Replace(tree, node, next);
        if (Links_140392C90(tree, next)->m_Left != -1)
            tree->m_pElements[Links_140392C90(tree, next)->m_Left].m_Parent = next;
        if (Links_140392C90(tree, next)->m_Right != -1)
            tree->m_pElements[Links_140392C90(tree, next)->m_Right].m_Parent = next;
        int tag = Links_140392C90(tree, node)->m_Tag;
        tree->m_pElements[next].m_Tag = tag;
    }
    if (child != -1 && color == 1)
        Rebalance_140393400(tree, child);
}
} // namespace src_u5
