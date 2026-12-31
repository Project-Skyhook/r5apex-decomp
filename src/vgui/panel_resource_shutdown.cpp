#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"

namespace
{
struct Secondary;
struct Primary
{
    struct Methods
    {
        void* pad[12];
        void (*AddRef)(Primary*);
        void (*Stop)(Primary*);
        void* pad70[77];
        void (*Release)(Primary*);
        void* pad2E0[7];
        u16 (*FindVar)(Primary*, const char*, int, int);
        void* pad320[6];
        Secondary* (*GetVar)(Primary*, u16);
    }* methods;
};
struct Secondary
{
    struct Methods
    {
        void* pad[14];
        void (*SetValue)(Secondary*, int);
        void (*Select)(Secondary*, int);
        void (*Reset)(Secondary*, int, bool);
        void* pad88[13];
        void (*Release)(Secondary*);
    }* methods;
};
struct Owner
{
    struct Methods { void (*Destroy)(Owner*, int); }* methods;
};
struct Resources
{
    float s0, t0, s1, t1;
    Primary* primary;
    Secondary* secondary;
    byte pad20[4];
    int width, height;
    byte pad2C[12];
    u32 flags;
    Owner* owner;
    u16 prev, next;
    byte pad4C[4];
};
static_assert(sizeof(Resources) == 80, "Texture entry size");

struct TexturePool
{
    Resources* m_pElems;     // +0x00
    u8          pad_08[0x10];
    u16         m_nHead;      // +0x18
    u16         m_nTail;      // +0x1A
    u16         m_nFirstFree; // +0x1C
    u16         m_nCount;     // +0x1E
    u8          pad_20[0x02];
    u16         m_nUsed;      // +0x22
};

struct TextureDictionary
{
    struct Methods
    {
        void* pad[3];
        bool (*Valid)(TextureDictionary*, int);
    }* methods;
    Resources* entries;
};
}

// @decomp va=0x140539630 symbol=PanelResources_Shutdown status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PanelResources_Shutdown(Resources* self)
{
    if (self->primary)
    {
        self->primary->methods->Stop(self->primary);
        self->primary->methods->Release(self->primary);
        self->primary = nullptr;
    }
    if (self->secondary)
    {
        self->secondary->methods->Reset(self->secondary, 0, true);
        self->secondary->methods->Select(self->secondary, -1);
        self->secondary->methods->Release(self->secondary);
        self->secondary = nullptr;
    }
    if (self->owner)
    {
        if (!(byte(self->flags >> 1) & 1))
            self->owner->methods->Destroy(self->owner, 1);
        self->owner = nullptr;
    }
}

// @decomp va=0x14053a210 symbol=TextureDictionary_SetMaterialReference status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextureDictionary_SetMaterialReference(TextureDictionary* dict, int dest, int source, Primary* material)
{
    if (!dict->methods->Valid(dict, dest) || !dict->methods->Valid(dict, source))
        return;
    auto* dst = &dict->entries[u16(dest)];
    auto* src = &dict->entries[u16(source)];
    PanelResources_Shutdown(dst);
    dst->flags |= 2;
    dst->primary = material;
    if (!material)
    {
        dst->t1 = 1.0f;
        dst->width = dst->height = 0;
        dst->s0 = dst->t0 = 0.0f;
        dst->s1 = 1.0f;
        return;
    }
    dst->width = src->width;
    dst->height = src->height;
    dst->s0 = src->s0;
    dst->t0 = src->t0;
    dst->s1 = src->s1;
    dst->t1 = src->t1;
    material->methods->AddRef(material);
    short index = dst->primary->methods->FindVar(dst->primary, "$baseTexture", 8, 0);
    if (short(index) != -1)
    {
        dst->secondary = dst->primary->methods->GetVar(dst->primary, index);
        if (dst->secondary)
        {
            dst->secondary->methods->SetValue(dst->secondary, -1);
            dst->owner = src->owner;
        }
    }
}

// @decomp va=0x14053a500 symbol=TexturePool_RemoveAll status=cleaned name=TexturePool_RemoveAll subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TexturePool_RemoveAll(TexturePool* self)
{
    if (self->m_nUsed == 0xFFFF)
        return;
    u16 cur = self->m_nHead;
    while (cur != 0xFFFF)
    {
        Resources* e = &PointerOps::ThroughSimd(self->m_pElems)[IndexOps::ThroughSimd(cur)];
        u16 next = e->next;
        PanelResources_Shutdown(e);
        e->prev = cur;
        e->next = (next == 0xFFFF) ? self->m_nFirstFree : next;
        cur = next;
    }
    if (self->m_nHead != 0xFFFF)
        self->m_nFirstFree = self->m_nHead;
    self->m_nCount = 0;
    self->m_nHead = 0xFFFF;
    self->m_nTail = 0xFFFF;
}
