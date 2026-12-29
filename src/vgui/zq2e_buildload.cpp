#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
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
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* slots[7];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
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

struct Panel {
    struct Methods {
        void* a[5];
        void (*Repaint)(Panel*);
        void* b[66];
        void (*Layout)(Panel*, bool, bool);
    }* methods;
};
struct Group {
    struct Methods {
        void* a[6];
        void (*Apply)(Group*, KeyValues*);
    }* methods;
    byte pad[0x70];
    char* file;
    char* path;
    byte gap[16];
    Panel* panel;
};
struct CVar {
    struct Methods {
        void* slots[16];
        byte* (*Find)(CVar*, const char*);
    }* methods;
};
extern "C" void Begin_140923A40();
extern "C" void Register_14048ECF0(Group*, const char*);
extern "C" void Reset_14048F390(Group*);
extern "C" void Destroy_140473210(KeyValues*);
extern "C" bool Load_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" void Merge_140477E90(KeyValues*, const char*);
extern "C" void Conditions_14048EB60(Group*, KeyValues*, KeyValues*);
extern "C" byte* fs_14D40B390;
extern "C" CVar* vars_14D40B348;
extern "C" byte empty_141F0A360[];
extern "C" byte invalid_141F0A3A0[];
extern "C" bool warn_1427D7D3F;
static FORCEINLINE bool Minimal()
{
    auto var = vars_14D40B348 ? vars_14D40B348->methods->Find(vars_14D40B348, "cl_hud_minmode") : empty_141F0A360;
    byte* base = var ? var + 0x40 : nullptr;
    if (base && base != invalid_141F0A3A0)
    {
        const u64 address = u64(base) + 0x2c;
        const u64 fallback = 0x6c;
        const u64 test = u64(base);
        return *reinterpret_cast<int*>(!test ? fallback : address) != 0;
    }
    if (vars_14D40B348 || warn_1427D7D3F)
        warn_1427D7D3F = false;
    return false;
}
static FORCEINLINE void Replace(char*& dest, const char* src)
{
    auto old = dest;
    Memory()->Free(old);
    auto size = strlen(src) + 1;
    dest = static_cast<char*>(Memory()->Allocate(size));
    strcpy(dest, src);
}
}

// @decomp va=0x14048e840 symbol=Build_Load_14048E840 status=cleaned name=vgui::BuildGroup::LoadControlSettings subsys=vgui_and_input
extern "C" void Build_Load_14048E840(Group* self, const char* file, const char* path, KeyValues* input, KeyValues* conditions)
{
    Begin_140923A40();
    Register_14048ECF0(self, file);
    auto settings = input;
    if (!input && *file)
    {
        settings = new KeyValues(file);
        if (Load_140473670(settings, fs_14D40B390 ? fs_14D40B390 + 8 : nullptr, file, path, nullptr))
        {
            if (Minimal())
                Merge_140477E90(settings, "_minmode");
            if (conditions && conditions->sibling)
                Conditions_14048EB60(self, settings, conditions);
        }
    }
    Replace(self->file, file);
    if (path)
        Replace(self->path, path);
    Reset_14048F390(self);
    self->methods->Apply(self, settings);
    if (self->panel)
    {
        self->panel->methods->Layout(self->panel, false, false);
        self->panel->methods->Repaint(self->panel);
    }
    if (settings != input && settings)
    {
        Destroy_140473210(settings);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, settings);
    }
}
