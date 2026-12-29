// @decomp-ltcg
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
    FORCEINLINE ~Path()
    {
        if (grow >= 0 && data)
        {
            Allocator* memory = Memory();
            memory->Free(data);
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

extern "C" {
static DECOMP_NOINLINE bool ExpandPatch_1403AFC50(void*, KeyValues* result, KeyValues** out, KeyValues* base, const char* pathId, Files* files)
{
    if (files)
    {
        files->count = 0;
        if (files->grow >= 0)
        {
            if (files->data)
            {
                Allocator* memory = Memory();
                memory->Free(files->data);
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
        memset(&path, 0, sizeof(path));
        Assign_14047FA30(&path, include, strlen(include) + 1);
        if (current->child)
        {
            delete current->child;
            current->child = nullptr;
        }
        *reinterpret_cast<byte*>(&current->type) = 0;
        if (!Load_140473670(current, g_Files_14D40B390 ? &g_Files_14D40B390->base : nullptr, path.count ? path.data : "", pathId, nullptr))
        {
            delete current;
            return false;
        }
        if (files)
        {
            int handle = g_Files_14D40B390->methods->Find(g_Files_14D40B390, path.count ? path.data : "");
            int slot = files->count;
            Grow_140225F70(files, 1);
            files->data[slot] = handle;
        }
        ++i;
    }
    if (out)
        *out = current;
    else
        delete current;
    return true;
}

}
extern "C" __declspec(dllexport) DECOMP_NOINLINE bool Material_ExpandPatch(KeyValues* result, KeyValues** out,
    KeyValues* base, const char* pathId, Files* files)
{
    return ExpandPatch_1403AFC50(nullptr, result, out, base, pathId, files);
}
namespace
{
struct Material
{
    byte gap[0x1c];
    u16 name;
    byte gap2[8];
    union { u16 flags; struct { u16 pad : 7; u16 absolute : 1; }; };
    byte gap3[0x110];
    KeyValues* values;
};
extern "C" void Clear_1403ADD50(Material*);
extern "C" void InitSymbols_14047FDC0();
extern "C" void* g_Symbols_14D40E7D0;
extern "C" const char* Resolve_14033D690(void*, u16*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void ApplyPatch_1403AF780(KeyValues*, KeyValues*);
extern "C" void Reload_1403AB3C0(Material*);
extern "C" int g_Mode_14171A9B4;
extern "C" bool g_Enabled_14D3F143C;
}

// @decomp va=0x1403ab9c0 symbol=SetPatch_1403AB9C0 status=cleaned name=SetPatch subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetPatch_1403AB9C0(Material* self, KeyValues* values)
{
    Clear_1403ADD50(self);
    if (self->values)
    {
        delete self->values;
        self->values = nullptr;
    }
    self->values = values ? Copy_140475760(values) : nullptr;
    if (self->values)
        self->flags |= 0x40;
    const char* name;
    {
        u16 symbol = self->name;
        InitSymbols_14047FDC0();
        name = Resolve_14033D690(g_Symbols_14D40E7D0, &symbol);
    }
    if (!*name)
        return;
    char filename[260];
    const char* pathId = "GAME";
    bool absolute = self->absolute;
    if (!absolute)
        Format_14047CBE0(filename, sizeof(filename), "materials/%s.vmt", name);
    else
    {
        Format_14047CBE0(filename, sizeof(filename), "%s.vmt", name);
        if (name[0] == '/' && name[1] == '/' && name[2] != '/')
            pathId = nullptr;
    }

    KeyValues* source = new KeyValues("vmt");
    if (Load_140473670(source, g_Files_14D40B390 ? &g_Files_14D40B390->base : nullptr, filename, pathId, nullptr)
        && !Compare_140466D30(Name(source), "patch"))
    {
        KeyValues* patch = new KeyValues("vmt_patch");
        if (ExpandPatch_1403AFC50(self, patch, nullptr, source, pathId, nullptr))
            ApplyPatch_1403AF780(self->values, patch);
        delete patch;
    }
    delete source;
    if (g_Mode_14171A9B4 < 2 && g_Enabled_14D3F143C)
        Reload_1403AB3C0(self);
}
