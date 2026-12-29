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

struct Material {
    struct Methods {
        void* slots[13];
        void (*Release)(Material*);
        void* slots14[68];
        void (*Refresh)(Material*);
    }* methods;
};
struct Texture {
    struct Methods {
        void* slots[15];
        void (*Release)(Texture*, int);
    }* methods;
};
struct MaterialSystem {
    struct Methods {
        void* slots[101];
        Material* (*CreateMaterial)(MaterialSystem*, const char*, int, KeyValues*);
        void* slots102[11];
        Texture* (*CreateTexture)(MaterialSystem*, const char*, int, int, int, int, int);
    }* methods;
};
struct TextureEntry {
    byte pad[0x10];
    Material* material;
    byte pad2[0x14];
    int width, height;
    int reserved;
    byte flags;
};
extern "C" int textureCounter_1696CCD38;
extern "C" MaterialSystem* materials_14D40B320;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Bind_140539A40(TextureEntry*, Material*);
extern "C" void Update_140539980(TextureEntry*, int, int, const void*, int, int, int);
static FORCEINLINE void SetFlag(KeyValues* keys, const char* name)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        *reinterpret_cast<int*>(&key->data) = 1;
        *reinterpret_cast<byte*>(&key->type) = 2;
    }
}
}

// @decomp va=0x1405396d0 symbol=VGuiTexture_Upload_1405396D0 status=cleaned name=vgui::Texture::Upload subsys=vgui_and_input
extern "C" void VGuiTexture_Upload_1405396D0(TextureEntry* self, const void* data, int width, int height, int format, int filter)
{
    if (!(self->flags & 1))
        return;
    if (!self->material)
    {
        char name[64];
        Format_14047CBE0(name, sizeof(name), "__vgui_texture_%d", textureCounter_1696CCD38);
        ++textureCounter_1696CCD38;
        auto system = materials_14D40B320;
        auto texture = system->methods->CreateTexture(system, name, 4, width, height, format, 0xc0b0c + (filter == 2));
        auto keys = new KeyValues("Basic");
        SetFlag(keys, "$vertexcolor");
        SetFlag(keys, "$vertexalpha");
        SetFlag(keys, "$ignorez");
        SetFlag(keys, "$no_fullbright");
        SetFlag(keys, "$translucent");
        if (auto key = FindKey_1404744E0(keys, "$basetexture", true))
            SetString_140474FD0(key, name);
        system = materials_14D40B320;
        auto material = system->methods->CreateMaterial(system, name, 0, keys);
        material->methods->Refresh(material);
        texture->methods->Release(texture, -1);
        Bind_140539A40(self, material);
        self->height = height;
        self->width = width;
        material->methods->Release(material);
    }
    Update_140539980(self, 0, 0, data, width, height, format);
}
