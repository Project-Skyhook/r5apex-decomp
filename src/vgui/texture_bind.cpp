#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include <intrin.h>
#include <string.h>
#include <cassert>
#include "tier0/platform.h"

namespace
{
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
struct Backing;
struct Texture {
    struct Methods {
        void* slots[14];
        void (*AddRef)(Texture*, int);
        void* slots15;
        void (*SetBacking)(Texture*, Backing*, bool);
        void* slots17[6];
        int (*Format)(Texture*);
    }* methods;
};
struct Material {
    struct Methods {
        void* slots[5];
        int (*Width)(Material*);
        int (*Height)(Material*);
        void* slots7[5];
        void (*AddRef)(Material*);
        void* slots13[72];
        void (*Refresh)(Material*);
        void* slots86[13];
        u16 (*Find)(Material*, const char*, int, int);
        void* slots100[6];
        Texture* (*GetTexture)(Material*, u16);
    }* methods;
};
struct Entry {
    float s0, t0, s1, t1;
    Material* material;
    Texture* texture;
    int reserved;
    int width, height;
    byte pad[12];
    byte flags;
    byte pad2[7];
    Backing* backing;
    u16 prev, next;
};
static_assert(sizeof(Entry) == 80, "Texture entry size");
extern "C" void* materials_14D40B320;
extern "C" void PanelResources_Shutdown(Entry*);
extern "C" void* methods_141399CB0[];
extern "C" int MemoryRequired_1401BFCD0(int, int, int, int, int, int*);
struct Backing {
    void** methods;
    void* pixels;
    short width, height;
    int format;

    static FORCEINLINE void* operator new(size_t bytes)
    {
        return Memory()->Allocate(bytes);
    }

    FORCEINLINE Backing(int w, int h, int fmt)
        : methods(methods_141399CB0)
    {
        format = fmt;
        width = short(w);
        height = short(h);
        union { size_t bytes; u64 byteCount; };
        bytes = MemoryRequired_1401BFCD0(width, height, 1, 1, fmt, nullptr);
        u64 size;
        _addcarry_u64(0, bytes, 0, &size);
        pixels = Memory()->Allocate(bytes);
        assert(pixels);
        memset(pixels, 0, size);
    }
};
}

// @decomp va=0x140539a40 symbol=Entry_SetMaterial_140539A40 status=cleaned name=vgui::Texture::Bind subsys=vgui_and_input
extern "C" void Entry_SetMaterial_140539A40(Entry* selfInput, void* materialInput)
{
    auto* material = static_cast<Material*>(materialInput);
    Entry* self = PointerOps::ThroughSimd(selfInput);
    if (!materials_14D40B320)
        return;
    PanelResources_Shutdown(self);
    self->material = material;
    if (!material)
    {
        self->width = self->height = 0;
        self->s0 = self->t0 = 0;
        self->s1 = self->t1 = 1.0f;
        return;
    }
    material->methods->AddRef(material);
    self->material->methods->Refresh(self->material);
    self->width = self->material->methods->Width(self->material);
    self->height = self->material->methods->Height(self->material);
    self->s0 = self->t0 = 0;
    self->s1 = 1.0f;
    self->t1 = 1.0f;
    if (self->flags & 1)
    {
        u16 id = self->material->methods->Find(self->material, "$baseTexture", 8, 0);
        if (short(id) != -1)
        {
            self->texture = self->material->methods->GetTexture(self->material, id);
            if (self->texture)
            {
                self->texture->methods->AddRef(self->texture, -1);
                int format = self->texture->methods->Format(self->texture);
                int h = self->height;
                int w = self->width;
                if (!self->backing)
                    self->backing = new Backing(w, h, format);
                self->texture->methods->SetBacking(self->texture, self->backing, true);
            }
        }
    }
}
