#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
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


extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void Assign_14047FA30(void*, const char*, size_t);
struct Material
{
    struct Table
    {
        void* pad[13];
        void (*Release)(Material*);
        void* slot;
        void (*Change)(Material*, int);
        void* gap[14];
        void (*Destroy)(Material*);
        void* gap2[51];
        void (*Refresh)(Material*);
    }* methods;
};
struct Graphics
{
    struct Table
    {
        void* pad[129];
        Material* (*Create)(Graphics*, const char*, int, int, KeyValues*);
    }* methods;
};
struct Manager
{
    struct Table
    {
        void* slot;
        void (*Release)(Manager*, int);
    }* methods;
};
extern "C" Graphics* graphics_14D40B378;
extern "C" Manager manager_141F0B080;
struct Resource
{
    Material* material;
    bool external;
    FORCEINLINE void Release()
    {
        if (material && graphics_14D40B378)
        {
            if (!external)
                material->methods->Release(material);
            material = nullptr;
        }
    }
};
extern "C" void Bind_14032C440(Resource*, Material*);
struct Paint
{
    byte pad[0x60];
    Material* active;
    Resource normal, opaque;
    int first, second;
    byte name[32];
};
static FORCEINLINE void Flag(KeyValues* keys, const char* name)
{
    if (auto entry = FindKey_1404744E0(keys, name, true))
    {
        *reinterpret_cast<int*>(&entry->data) = 1;
        *reinterpret_cast<byte*>(&entry->type) = 2;
    }
}
static FORCEINLINE KeyValues* Basic(const char* texture)
{
    auto keys = new KeyValues("Basic");
    if (auto entry = FindKey_1404744E0(keys, "$basetexture", true))
        SetString_140474FD0(entry, texture);
    Flag(keys, "$nocull");
    Flag(keys, "$nofog");
    Flag(keys, "$ignorez");
    return keys;
}
}

// @decomp va=0x14053D890 symbol=Surface_Texture_14053D890 status=cleaned name=vgui::Surface::Set3DPaintTexture subsys=vgui_and_input
extern "C" void Surface_Texture_14053D890(Paint* self, const char* texture)
{
    self->normal.Release();
    self->opaque.Release();
    char name[512];
    auto keys = Basic(texture);
    Flag(keys, "$translucent");
    Format_14047CBE0(name, sizeof(name), "VGUI_3DPaint_FullScreen_%s", texture);
    Bind_14032C440(&self->normal, graphics_14D40B378->methods->Create(graphics_14D40B378, name, 0, 10, keys));
    self->normal.material->methods->Refresh(self->normal.material);
    keys = Basic(texture);
    Format_14047CBE0(name, sizeof(name), "VGUI_3DPaint_FullScreen_IgnoreAlpha_%s", texture);
    Bind_14032C440(&self->opaque, graphics_14D40B378->methods->Create(graphics_14D40B378, name, 0, 10, keys));
    self->opaque.material->methods->Refresh(self->opaque.material);
    if (self->first != -1)
        manager_141F0B080.methods->Release(&manager_141F0B080, self->first);
    self->first = -1;
    if (self->second != -1)
        manager_141F0B080.methods->Release(&manager_141F0B080, self->second);
    self->second = -1;
    _ReadWriteBarrier();
    if (self->active && graphics_14D40B378)
    {
        self->active->methods->Change(self->active, -1);
        self->active->methods->Destroy(self->active);
        self->active = nullptr;
    }
    auto storage = self->name;
    Assign_14047FA30(storage, texture, texture ? strlen(texture) + 1 : 0);
}
