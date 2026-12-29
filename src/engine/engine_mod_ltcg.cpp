// @decomp-flags /Oi-
// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Buffer
{
    ~Buffer();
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

FORCEINLINE Buffer::~Buffer()
{
    if (grow >= 0)
    {
        if (data)
        {
            Memory()->Free(data);
            data = nullptr;
        }
        capacity = 0;
    }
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

struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* reserved;
        const char* (*GetName)(KeySystem*, int);
        void* slots[5];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    const char* narrowValue;
    const wchar_t* wideValue;
    union
    {
        void* data;
        int integer;
        float real;
    };
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE static void operator delete(void* storage)
    {
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, storage);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }

};
extern "C"
{
    bool KeyValues_LoadText(void*, const char*, const char*, void*, const char*, void*, int);
    void Release_140473210(KeyValues*);
    void* Open_1411B2A54(const char*, const char*);
    int Seek_1411BD364(void*, long, int);
    long Tell_1411BD0E0(void*);
    size_t Read_1411BD5EC(void*, size_t, size_t, void*);
    int Close_1411B2AE4(void*);
}
struct Bytes
{
    char* data;
    s64 capacity, grow;
    int count;

    FORCEINLINE void Clear()
    {
        if (grow >= 0)
        {
            if (data)
            {
                Memory()->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
    FORCEINLINE ~Bytes()
    {
        count = 0;
        Clear();
        // The underlying storage destructor checks ownership again after purge.
        if (grow >= 0 && _mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)data)))
            Memory()->Free(data);
    }
};
extern "C" __declspec(noalias) void Grow_1401E1080(Bytes*, int);
}

// KeyValues_LoadText discards the path and evaluator. Preserve its LTCG calling convention.
static DECOMP_NOINLINE bool Load_1404763C0(void* root, const char* name, const char* text, void* fs, const char*, void*, int flags)
{
    return KeyValues_LoadText(root, name, text, fs, nullptr, nullptr, flags);
}

extern "C" __declspec(dllexport) bool ReadKeysLoadFileText(void* root, const char* name, const char* text, void* fs, int flags)
{
    return Load_1404763C0(root, name, text, fs, nullptr, nullptr, flags);
}

// @decomp va=0x140448830 symbol=ReadKeyValuesFile_140448830 status=cleaned name=KeyValues__ReadKeyValuesFile subsys=engine_core
extern "C" DECOMP_NOINLINE KeyValues* ReadKeyValuesFile_140448830(FileSystem* fs, const char* name)
{
    Bytes chars;
    chars.grow = 0;
    chars.data = nullptr;
    chars.capacity = 0;
    chars.count = 0;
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

    const char* text;
    if (fs)
    {
        ++fs;
        if (!fs->table->Read(fs, name, "NONE", &buffer, 0, 0, nullptr))
            return nullptr;
        text = reinterpret_cast<const char*>(buffer.data);
    }
    else
    {
        void* file = Open_1411B2A54(name, "rb");
        if (!file)
            return nullptr;
        Seek_1411BD364(file, 0, 2);
        int length32 = Tell_1411BD0E0(file);
        chars.count = 0;
        _ReadWriteBarrier();
        int size = length32 + 1;
        if (size)
        {
            Grow_1401E1080(&chars, size);
            ptrdiff_t move = chars.count - size;
            if (move > 0 && size > 0)
                memmove(chars.data + size, chars.data, move);
        }
        Seek_1411BD364(file, 0, 0);
        ptrdiff_t length = chars.count - 1;
        Read_1411BD5EC(chars.data, 1, length, file);
        Close_1411B2AE4(file);
        chars.data[length] = 0;
        text = chars.data;
    }
    KeyValues* root = new KeyValues("");
    if (!Load_1404763C0(root, name, text, nullptr, nullptr, nullptr, 3))
    {
        if (root)
        {
            Release_140473210(root);
            KeyValues::operator delete(root);
        }
        return nullptr;
    }
    return root;
}
