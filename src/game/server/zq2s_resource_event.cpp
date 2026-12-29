// @decomp-ltcg
// Handle settings, layout and animation resource events.
#include "tier0/platform.h"
#include <intrin.h>

namespace ResourceEvents
{
struct Resource
{
    const char* name;
    byte pad[24];
    u32 sizeClass;
    byte gap[0x320 - 0x24];
    s64 index;
};

struct Field { byte pad[48]; Field* next; };
struct Cache { int offset, size; byte pad[8]; Cache* next; };
struct Runtime
{
    u64 key;
    Resource* layout;
    bool ready;
    int used;
    Field* fields;
    Cache* caches;
};
extern "C" Runtime layouts_14D4ED1F0[64];
extern "C" int sizes_14131FE48[];
extern "C" Resource* animations_14D4EBF50[128];
extern "C" void Settings_140FB3160(int, Resource*);
extern "C" void Animation_140CBE4F0(Resource*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void RegisterField_140FB2D00(Field*, int, Runtime*);
static DECOMP_NOINLINE void RegisterField(Field* f, int i, Runtime* data, void*, void*)
{
    RegisterField_140FB2D00(f, i, data);
}

extern "C" __declspec(dllexport) void RegisterResourceField(Field* f, int index, Runtime* data)
{
    RegisterField(f, index, data, nullptr, nullptr);
}

static FORCEINLINE Runtime* Find(u64 key)
{
    for (unsigned i = 0; i < 64; ++i)
    {
        unsigned slot = ((key & 63u) + u16(i)) & 63;
        Runtime* item = (Runtime*)((u64)layouts_14D4ED1F0 + slot*sizeof(Runtime));
        if (layouts_14D4ED1F0[slot].key == key)
            return item;
        if (!item->key)
            break;
    }
    return nullptr;
}

static FORCEINLINE Runtime* Insert(u64 key)
{
    for (unsigned i = 0; i < 64; ++i)
    {
        unsigned slot = ((key & 63u) + u16(i)) & 63;
        if (!layouts_14D4ED1F0[slot].key)
        {
            Runtime* item = &layouts_14D4ED1F0[slot];
            item->key = key;
            return item;
        }
    }
    Error_140464C60("Out of room for settings layout runtime data (increase size of s_settingsLayoutRuntimeData)");
    return nullptr;
}
}
using namespace ResourceEvents;

// @decomp va=0x140d5a250 symbol=OnResource_140D5A250 status=cleaned name=sub_140d5a250 subsys=server_and_world
extern "C" DECOMP_NOINLINE void OnResource_140D5A250(void*, int event, u32 tag, Resource* resource, void*, void*, u64 key)
{
    switch (tag)
    {
    case 0x616e6972:
        switch (event)
        {
        case 4:
            for (int i = 0; i < 128; ++i)
                if (animations_14D4EBF50[i] == resource)
                {
                    resource->index = i;
                    break;
                }
            break;
        case 8:
            if (resource == animations_14D4EBF50[int(resource->index)])
                animations_14D4EBF50[int(resource->index)] = nullptr;
            resource->index = 0xbc71b4;
            break;
        case 16:
            Animation_140CBE4F0(resource);
            break;
        }
        break;
    case 0x73746773:
        Settings_140FB3160(event, resource);
        break;
    case 0x73746c74:
        if (event == 4 || event == 16)
        {
            Runtime* item = Find(key);
            if (!item)
                item = Insert(key);
            item->used = 0;
            item->layout = resource;
            for (Field* f = item->fields; f; f = f->next)
                RegisterField(f, 0, item, nullptr, nullptr);
            for (Cache* c = item->caches; c; c = c->next)
            {
                int available = sizes_14131FE48[item->layout->sizeClass] - item->used;
                if (available < c->size)
                    Error_140464C60("Not enough extra data in settings blocks for \"%s\" cache struct; check SettingsBlockExtraDataSize", item->layout->name);
                c->offset = item->used - available;
                item->used += c->size;
            }
            item->ready = true;
        }
        break;
    }
}
