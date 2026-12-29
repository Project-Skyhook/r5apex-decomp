// @decomp-ltcg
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
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

struct KeyValues
{
    unsigned symbol;
    byte reserved[0x24];
    byte type, unused;
    u16 symbolHigh;
    int extra;
    KeyValues* peer;
    KeyValues* child;
};
struct System
{
    struct Methods
    {
        void* slots[4];
        const char* (*Name)(System*, unsigned);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[52];
        int (*Texture)(Surface*, bool);
    }* methods;
};
extern "C" System keys_141F105C0;
extern "C" Surface* surface_14D410958;
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* String_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Compare_140466D30(const char*, const char*);
struct Scheme;
struct Border
{
    struct Methods
    {
        void* slots[6];
        void (*Apply)(Border*, Scheme*, KeyValues*);
        void* slot7;
        void (*SetName)(Border*, const char*);
    }* methods;
};
extern "C" Border::Methods border_141399490, image_141398A20, scalable_141398E30;
struct ImageBorder : Border
{
    byte reserved[0x10];
    void* name;
    int mode, texture;
    byte pad[8];
    void* image;
    byte tail[8];
};
struct ScalableBorder : Border
{
    int insets[4];
    void* name;
    int mode;
    int offsets[4];
    int texture;
    byte reserved[8];
    void* image;
    byte flags;
    byte color[4];
};
struct PlainBorder : Border
{
    int insets[4];
    void* name;
    u64 lines[8];
    int type;
};
struct Entry
{
    Border* border;
    int symbol;
    bool alias;
};
struct Scheme
{
    struct Methods
    {
        void* slots[2];
        Border* (*GetBorder)(Scheme*, const char*);
    }* methods;
    byte reserved[0x48];
    KeyValues* settings;
    byte gap[0x20];
    Entry* data;
    s64 capacity, grow;
    int count;
    Border* base;
    KeyValues* borders;

    template<bool alias> static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            if (!alias)
            {
                return prior - prior % nGrowSize + nGrowSize;
            }
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    template<bool alias> FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc<alias>(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Entry*& storage = data;
        if (storage)
            data = static_cast<Entry*>(Memory()->Reallocate(storage, capacity * sizeof(Entry)));
        else
        {
            size_t bytes = nNew * sizeof(Entry);
            data = static_cast<Entry*>(Memory()->Allocate(bytes));
        }
    }

    template<bool alias> FORCEINLINE int Append()
    {
        int index = count;
        s64 needed = index + 1;
        if (needed - capacity > 0)
            EnsureCapacity<alias>(needed);
        ++count;
        return index;
    }
};
static FORCEINLINE Border* Build(KeyValues* key)
{
    Border* result = nullptr;
    const char* kind = String_140474AE0(key, "bordertype", nullptr);
    if (kind && *kind)
    {
        if (!Compare_140466D30(kind, "image"))
        {
            auto border = static_cast<ImageBorder*>(Memory()->Allocate(sizeof(ImageBorder)));
            if (border)
            {
                border->methods = &image_141398A20;
                border->name = nullptr;
                border->mode = 1;
                border->image = nullptr;
                border->texture = surface_14D410958->methods->Texture(surface_14D410958, false);
            }
            else
                border = nullptr;
            result = border;
        }
        else if (!Compare_140466D30(kind, "scalable_image"))
        {
            auto border = static_cast<ScalableBorder*>(Memory()->Allocate(sizeof(ScalableBorder)));
            if (border)
            {
                border->methods = &scalable_141398E30;
                border->color[0] = 0;
                border->color[1] = 0;
                border->color[2] = 0;
                border->color[3] = 0;
                border->insets[0] = 0;
                border->insets[1] = 0;
                border->insets[2] = 0;
                border->insets[3] = 0;
                border->name = nullptr;
                border->mode = 1;
                border->offsets[0] = 0;
                border->offsets[1] = 0;
                border->offsets[2] = 0;
                border->offsets[3] = 0;
                border->image = nullptr;
                border->texture = surface_14D410958->methods->Texture(surface_14D410958, false);
            }
            else
                border = nullptr;
            result = border;
        }
        else
            kind = nullptr;
    }
    if (!kind || !*kind)
    {
        auto border = static_cast<PlainBorder*>(Memory()->Allocate(sizeof(PlainBorder)));
        if (border)
        {
            border->methods = &border_141399490;
            border->insets[0] = 0;
            border->insets[1] = 0;
            border->insets[2] = 0;
            border->insets[3] = 0;
            border->name = nullptr;
            border->type = 0;
            memset(border->lines, 0, sizeof(border->lines));
        }
        else
            border = nullptr;
        result = border;
    }
    return result;
}
}

// @decomp va=0x140526780 symbol=LoadBorders_140526780 status=cleaned name=vgui::Scheme::LoadBorders subsys=vgui_and_input
extern "C" void LoadBorders_140526780(Scheme* self)
{
    self->borders = Find_1404744E0(self->settings, "Borders", true);
    for (auto key = self->borders ? self->borders->child : nullptr; key; key = key->peer)
    {
        if (key->type == 1)
            continue;
        int index = self->Append<false>();
        auto border = Build(key);
        unsigned symbol = (key->symbolHigh << 8) | (key->symbol >> 24);
        const char* name = keys_141F105C0.methods->Name(&keys_141F105C0, symbol);
        border->methods->SetName(border, name);
        border->methods->Apply(border, self, key);
        self->data[index].border = border;
        self->data[index].alias = false;
        self->data[index].symbol = key->symbol & 0xffffff;
    }
    for (auto key = self->borders ? self->borders->child : nullptr; key; key = key->peer)
    {
        if (key->type != 1)
            continue;
        auto border = self->methods->GetBorder(self, String_140474AE0(key, nullptr, ""));
        int index = self->Append<true>();
        self->data[index].border = border;
        self->data[index].alias = true;
        self->data[index].symbol = key->symbol & 0xffffff;
    }
    self->base = self->methods->GetBorder(self, "BaseBorder");
}
