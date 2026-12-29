// Source Engine: CDataCacheSection discard notification dispatch and CDataCache::RemoveSection.

#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Notification
{
    int reason;
    const char* name;
    u64 id;
    void* data;
    u64 size;
};
struct Client
{
    struct Methods
    {
        void* reserved;
        bool (*notify)(Client*, Notification*);
    }* methods;
};
struct Resource
{
    void* data;
    u64 size;
    u64 id;
    void* section;
};
struct Manager
{
    u8 pad[0xb0];
    s64 totalBytes, totalCount;
    u8 reserved[0x40];
    bool flushing;
};
struct Section
{
    struct Methods
    {
        void (*destroy)(Section*, int);
        void* reserved;
        const char* (*name)(Section*);
        void* pad[12];
        u64 (*flush)(Section*, bool, bool);
        void* pad2[6];
        void (*remove)(Section*, u64);
    }* methods;
    void* pool;
    u64 totalBytes, totalCount;
    u8 pad[0x40];
    Client* client;
    Manager* manager;

    FORCEINLINE void subtract(u64 bytes)
    {
        totalBytes -= bytes;
        --totalCount;
        _InterlockedExchangeAdd64(&manager->totalBytes, -s64(bytes));
        _InterlockedDecrement64(&manager->totalCount);
    }
};
struct Cache
{
    u8 pad[0xe0];
    Section** sections;
    u64 reserved[2];
    int count;
};
}

extern "C" int FindSection_1401F83C0(Cache*, const char*);

// @decomp va=0x1401f70b0 symbol=NotifyDiscard_1401F70B0 status=cleaned name=CDataCacheSection::NotifyDiscard subsys=engine_core
extern "C" DECOMP_NOINLINE bool NotifyDiscard_1401F70B0(Section* self, Resource* resource, int reason)
{
    if (resource)
    {
        if (reason)
        {
            if (reason == 1 && self->manager->flushing)
                reason = 2;
            Notification note;
            note.reason = reason;
            note.name = self->methods->name(self);
            note.id = resource->id;
            note.data = resource->data;
            note.size = resource->size;
            bool accepted = self->client->methods->notify(self->client, &note);
            if (accepted)
                self->subtract(resource->size);
            return accepted;
        }
        self->methods->remove(self, resource->id);
        resource->section = nullptr;
        resource->data = nullptr;
        resource->id = 0;
        self->subtract(resource->size);
        return true;
    }
    return false;
}

// @decomp va=0x1401f75b0 symbol=DataCache_RemoveSection status=cleaned name=CDataCache::RemoveSection subsys=engine_core
extern "C" DECOMP_NOINLINE void DataCache_RemoveSection(Cache* self, const char* name, bool flush)
{
    int i = FindSection_1401F83C0(self, name);
    if (i != -1)
    {
        if (flush)
        {
            Section* section = self->sections[i];
            section->methods->flush(section, false, true);
        }
        Section* section = self->sections[i];
        if (section)
            section->methods->destroy(section, 1);
        if (self->count > 0)
        {
            if (i != self->count - 1)
                self->sections[i] = self->sections[self->count - 1];
            --self->count;
        }
    }
}
