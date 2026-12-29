#include <cstring>
// Find a registered material or build it from a patched material definition.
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

struct Storage
{
    int* data;
    s64 capacity, grow;
    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = GetAllocator_140462930();
                g_Allocator_14D40B538->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
    FORCEINLINE ~Storage() { Purge(); }
};
struct Files : Storage
{
    int count;
    FORCEINLINE Files()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setzero_si128());
        grow = 0;
        count = 0;
    }
    FORCEINLINE ~Files()
    {
        count = 0;
        Purge();
    }
};
struct Source
{
    virtual const char* Name() = 0;
    virtual bool Procedural() = 0;
};
struct Material
{
    struct Methods
    {
        void* reserved[12];
        void (*AddRef)(Material*);
        void* slots[123];
        void (*Init)(Material*, bool, void*, void*, Files*);
    }* methods;
};
extern "C" Material* FindMaterial_1403B6BE0(void*, const char*, bool, bool);
extern "C" bool Load_1403AFF80(KeyValues*, KeyValues*, const char*, void*, Files*);
extern "C" void Merge_140478020(KeyValues*, KeyValues*, int);
extern "C" Material* CreateMaterial_1403AB4E0(const char*, bool, int, KeyValues*);
extern "C" void RegisterMaterial_1403B20E0(void*, Material*);
}

// @decomp va=0x1403bf090 symbol=FindPatchedMaterial_1403BF090 status=cleaned name=FindPatchedMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Material* FindPatchedMaterial_1403BF090(byte* self, const char* name, Source* source, KeyValues* overrides)
{
    bool procedural = source->Procedural();
    Material* material = FindMaterial_1403B6BE0(self + 0x3d0, name, procedural, true);
    if (!material)
    {
        Files files;
        KeyValues* values = new KeyValues("vmt");
        KeyValues* patches = new KeyValues("vmt_patches");
        _addcarry_u64(0, reinterpret_cast<u64>(patches), 0, reinterpret_cast<u64*>(&patches));
        if (!Load_1403AFF80(values, patches, source->Name(), nullptr, &files))
        {
            delete values;
            delete patches;
        }
        else
        {
            if (overrides)
                Merge_140478020(values, overrides, 1);
            Material* created = CreateMaterial_1403AB4E0(name, procedural, 10, values);
            created->methods->AddRef(created);
            RegisterMaterial_1403B20E0(self + 0x3d0, created);
            created->methods->Init(created, procedural, nullptr, nullptr, &files);
            material = created;
            delete patches;
        }
    }
    return material;
}

