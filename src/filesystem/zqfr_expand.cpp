#include <cstring>
// Resolve material patch includes and retain referenced file identifiers.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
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

    FORCEINLINE ~KeyValues();
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void ClearKeyValues_140473210(KeyValues*);
FORCEINLINE KeyValues::~KeyValues()
{
    ClearKeyValues_140473210(this);
}

struct Allocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Free(void*);
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct FileSystem
{
    struct Methods
    {
        void* slots[41];
        int (*Find)(FileSystem*, const char*);
    }* methods;
    void* base;
};
extern "C" FileSystem* g_Files_14D40B390;
struct Files
{
    int* data;
    s64 capacity, grow;
    int count;
};
struct Path
{
    char* data;
    s64 capacity, grow, count;
    FORCEINLINE void Release(char* text)
    {
        if (grow >= 0 && text)
        {
            if (!g_Allocator_14D40B538) g_Allocator_14D40B538 = GetAllocator_140462930();
            g_Allocator_14D40B538->Free(text);
        }
    }
};

extern "C" void Reset_1404759D0(KeyValues*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" KeyValues* Copy_140475760(KeyValues*);
extern "C" void Extract_1403AFA40(KeyValues*, KeyValues*);
extern "C" const char* ReadString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void Assign_14047FA30(Path*, const char*, size_t);
extern "C" bool Load_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" void Grow_140225F70(Files*, int);
static FORCEINLINE const char* Name(KeyValues* kv)
{
    return kv ? g_KeySystem_141F105C0.methods->GetName(&g_KeySystem_141F105C0,
        reinterpret_cast<byte*>(&kv->keyName)[3] | (reinterpret_cast<u16*>(&kv->type)[1] << 8)) : "";
}
}

// @decomp va=0x1403afc50 symbol=ExpandPatch_1403AFC50 status=cleaned name=ExpandPatch subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ExpandPatch_1403AFC50(void*, KeyValues* result, KeyValues** out, KeyValues* base, const char* pathId, Files* __restrict files)
{
    if (files)
    {
        files->count = 0;
        if (files->grow >= 0)
        {
            if (files->data)
            {
                if (!g_Allocator_14D40B538) g_Allocator_14D40B538 = GetAllocator_140462930();
                g_Allocator_14D40B538->Free(files->data);
                files->data = nullptr;
            }
            files->capacity = 0;
        }
    }
    Reset_1404759D0(result);
    if (Compare_140466D30(Name(base), "patch"))
    {
        if (out)
            *out = nullptr;
        return true;
    }
    KeyValues* current = Copy_140475760(base);
    for (int i = 0; i < 10;)
    {
        if (Compare_140466D30(Name(current), "patch"))
            break;
        Extract_1403AFA40(current, result);
        const char* include = ReadString_140474AE0(current, "include", "");
        if (!include)
            break;
        Path path;
        _mm_storeu_si128((__m128i*)&path,_mm_setzero_si128());
        _mm_storeu_si128((__m128i*)&path.grow,_mm_castps_si128(_mm_setzero_ps()));
        Assign_14047FA30(&path, include, strlen(include) + 1);
        delete current->child;
        current->child = nullptr;
        *reinterpret_cast<byte*>(&current->type) = 0;
        void* fs = g_Files_14D40B390 ? &g_Files_14D40B390->base : nullptr;
        s64 length = path.count;
        char* text = path.data;
        if (!Load_140473670(current, fs, length ? text : "", pathId, nullptr))
        {
            delete current;
            path.Release(text);
            return false;
        }
        if (files)
        {
            _addcarry_u64(0,u64(length),0,(u64*)&length);
            int handle = g_Files_14D40B390->methods->Find(g_Files_14D40B390, length ? text : "");
            int slot = files->count;
            Grow_140225F70(files, 1);
            files->data[slot] = handle;
        }
        ++i;
        path.Release(text);
    }
    if (out)
        *out = current;
    else
        delete current;
    return true;
}


