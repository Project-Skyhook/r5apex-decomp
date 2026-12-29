// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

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

extern "C" void NormalizeCase_1411C1878(char*);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" void InitSymbols_14047FDC0();
extern "C" Symbols* g_Symbols_14D40E7D0;
extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(Lock*);
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" __declspec(dllimport) u32 SetFilePointer(intptr_t, s32, s32*, u32);
extern "C" __declspec(dllimport) u32 GetLastError();

union FileOffset
{
    u64 value;
    struct
    {
        u32 low;
        s32 high;
    } words;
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
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

extern "C" int Zip_InsertEntry_140392750(void*, const Entry*);

static FORCEINLINE u64 Seek(intptr_t file, u64 pos, u32 origin)
{
    FileOffset offset;
    offset.value = pos;
    offset.words.low = SetFilePointer(file, offset.words.low, &offset.words.high, origin);
    if (offset.words.low == 0xffffffffu && GetLastError())
        offset.value = u64(-1);
    return offset.value;
}

struct Node { u64 links[2]; Entry entry; };
struct Directory { size_t flags; Node* nodes; byte pad[48]; };
struct Archive { byte storage[16]; Directory directory; intptr_t file; };
extern "C" __declspec(dllimport) int WriteFile(intptr_t, const void*, u32, u32*, void*);
extern "C" int Zip_FindEntry_140392850(Directory*, Entry*);

extern "C" {
static DECOMP_NOINLINE void Zip_Convert_140390AF0(char* out, const char* data, int, int size)
{
    const char* end = data + size;
    for (; data < end; ++data)
    {
        if (*data == 10)
        {
            *out++ = 13;
            *out++ = 10;
        }
        else
            *out++ = *data;
    }
}
}

static FORCEINLINE void Store(Archive* zip, Entry& entry)
{
    if (zip->file != -1)
    {
        entry.offset = Seek(zip->file, 0, 1);
        u32 written;
        WriteFile(zip->file, entry.data, entry.size, &written, nullptr);
        Memory()->Free(entry.data);
        entry.data = nullptr;
    }
}

}

// @decomp va=0x140390b40 symbol=Zip_Add_140390B40 status=cleaned name=Zip_Add subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Zip_Add_140390B40(Archive* zip, const char* name, const char* data, int size, bool text)
{
    char path[512];
    strcpy(path, name);
    NormalizeCase_1411C1878(path);
    int bytes = size;
    if (text)
    {
        const char* p = data;
        bytes = 0;
        for (; p < data + size; ++p)
            bytes += 1 + (*p == 10);
    }

    Entry key;
    key.symbol = u16(-1);
    InitSymbol_14047FE40(&key.symbol, "");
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

    int index = Zip_FindEntry_140392850(&zip->directory, &key);
    if (index != -1)
    {
        Entry& entry = zip->directory.nodes[index].entry;
        if (entry.data)
            Memory()->Free(entry.data);
        if (text)
        {
            entry.data = Memory()->Alloc(bytes);
            char* out = static_cast<char*>(entry.data);
            size_t i = 0;
            size_t n = data <= data + size ? size_t(size) : 0;
            for (; i < n; ++i)
            {
                if (data[i] == 10)
                {
                    *out++ = 13;
                    *out++ = 10;
                }
                else
                    *out++ = data[i];
            }
        }
        else
        {
            entry.data = Memory()->Alloc(size);
            memcpy(entry.data, data, size);
            bytes = size;
        }
        entry.size = bytes;
        Store(zip, entry);
    }
    else
    {
        key.size = bytes;
        if (bytes > 0)
        {
            if (text)
            {
                key.data = Memory()->Alloc(bytes);
                Zip_Convert_140390AF0(static_cast<char*>(key.data), data, bytes, size);
            }
            else
            {
                key.data = Memory()->Alloc(size);
                memcpy(key.data, data, size);
            }
            Store(zip, key);
        }
        else
            key.data = nullptr;
        Zip_InsertEntry_140392750(&zip->directory, &key);
    }
    if (key.data)
        Memory()->Free(key.data);
}
