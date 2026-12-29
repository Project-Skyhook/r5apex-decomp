// @decomp-ltcg
// Handle settings, layout and effect resource events.
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientResourceEvents
{
struct Part { byte data[0x1a0]; };
struct Effect { const char* name; Part* parts; u64 count; byte pad[16]; };
struct Manager { byte pad[0x100]; void* system; };
extern "C" Manager* manager_14D4E6D68;
extern "C" void RegisterPart_140B107C0(void*, Effect*, Part*);
struct Resource
{
    union { const char* name; Effect* effects; };
    u64 count;
    byte pad[16];
    u32 sizeClass;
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
extern "C" void Settings_1409EEC70(int, Resource*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void RegisterField_140FB2D00(Field*, int, Runtime*);
static DECOMP_NOINLINE void RegisterFieldStub_140FB2D00(Field* f, int i, Runtime* data, void*, void*)
{
    RegisterField_140FB2D00(f, i, data);
}

extern "C" __declspec(dllexport) void RegisterClientResourceField(Field* f, int index, Runtime* data)
{
    RegisterFieldStub_140FB2D00(f, index, data, nullptr, nullptr);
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
using namespace ClientResourceEvents;

// @decomp va=0x1405c2ef0 symbol=OnResource_1405C2EF0 status=cleaned name=OnClientResource subsys=client_entities
extern "C" DECOMP_NOINLINE void OnResource_1405C2EF0(void*, int event, u32 tag, Resource* resource, void*, void*, u64 key)
{
    switch (tag)
    {
    case 0x65666374:
        if (event == 16)
        {
            for (u64 i = 0; i != resource->count; ++i)
            {
                Effect* effect = resource->effects + i;
                Manager* manager = manager_14D4E6D68;
                u64 count = effect->count;
                for (u64 j = 0; j != count; ++j)
                    RegisterPart_140B107C0(manager->system, effect, effect->parts + j);
            }
        }
        break;
    case 0x73746773:
        Settings_1409EEC70(event, resource);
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
                RegisterFieldStub_140FB2D00(f, 0, item, nullptr, nullptr);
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
