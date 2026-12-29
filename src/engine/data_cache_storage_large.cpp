// Source Engine: CDataCacheSection capacity/add operations and CDataManager resource release.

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
struct Section;
struct Resource
{
    void* data;
    u64 size;
    u64 id;
    Section* section;
};
struct Record : Resource
{
    u64 handle;
};
struct Manager
{
    u8 pad[0xb0];
    s64 totalBytes, totalCount;
    u8 reserved[0x40];
    bool flushing;
};
struct Pool
{
    struct Methods
    {
        void (*enter)(Pool*);
        void* reserved;
        void (*leave)(Pool*);
    }* methods;
};
struct Section
{
    struct Methods
    {
        void* reserved[2];
        const char* (*name)(Section*);
        void* pad[2];
        void (*ensure)(Section*, u64, int);
        void* pad2[3];
        void* (*lock)(Section*, u64);
        void* pad3[2];
        void (*touch)(Section*, u64);
        void* pad4[3];
        u64 (*purge)(Section*, u64);
        void* pad5[3];
        void (*add)(Section*, u64, u64);
    }* methods;
    Pool* pool;
    u64 totalBytes, totalCount;
    u8 pad[0x20];
    u64 maxBytes, maxCount;
    u8 pad2[0x10];
    Client* client;
    Manager* manager;
    u8 pad3[0x10];
    void* lock;
};
struct Storage
{
    volatile int size;
    int capacity, grow, count, peak;
    u16 reserved, blocks;
    u64 pad;
    Record* head;
    u64 tail;
    u8 lock[40];
};
}

extern "C" Storage g_storage_14172FEB0;
extern "C" int g_adding_1660AB77C;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" Record* Lookup_1401F86A0(void*, u64);
extern "C" int Unlock_140471410(Pool*, u64);
extern "C" void EnsureCapacity_140471810(void*, u64);
extern "C" u64 First_1401F6C90(Section*);
extern "C" u64 Next_1401F6EF0(Section*, u64);
extern "C" bool Discard_1401F6FF0(Section*, u64, int);
extern "C" void Grow_1404795B0(Storage*);
extern "C" u16 Allocate_1404716A0(Pool*, bool);
extern "C" u64 Insert_140471790(Pool*, u16, Record*, u64);

namespace
{
struct Guard
{
    void* lock;
    Guard(void* p) : lock(p) { EnterCriticalSection(lock); }
    ~Guard() { LeaveCriticalSection(lock); }
};

FORCEINLINE Record* AllocateRecord(size_t bytes)
{
    Storage& store = g_storage_14172FEB0;
    if (bytes > size_t(store.size))
        return nullptr;
    if (!store.head)
    {
        if (!store.grow && store.blocks > 0)
            return nullptr;
        Grow_1404795B0(&store);
    }
    Record* record = store.head;
    if (record)
    {
        ++store.count;
        store.peak = store.peak > store.count ? store.peak : store.count;
        store.head = static_cast<Record*>(record->data);
    }
    return record;
}
}

// @decomp va=0x1401f6140 symbol=DataCacheSection_EnsureCapacity status=cleaned name=CDataCacheSection::EnsureCapacity subsys=engine_core
extern "C" DECOMP_NOINLINE void DataCacheSection_EnsureCapacity(Section* self, u64 bytes)
{
    if (self->maxCount != ~u64(0) || self->maxBytes != ~u64(0))
    {
        u64 projected = self->totalBytes + bytes;
        if (projected > self->maxBytes)
            self->methods->purge(self, projected - self->maxBytes);
        if (self->totalCount >= self->maxCount)
        {
            u64 remove = self->totalCount - self->maxCount + 1;
            Guard guard(self->lock);
            for (u64 h = First_1401F6C90(self); h != 0xffffffffu && remove; )
            {
                u64 next = Next_1401F6EF0(self, h);
                if (Discard_1401F6FF0(self, h, 2))
                    --remove;
                h = next;
            }
        }
    }
    EnsureCapacity_140471810(self->manager->pad + 8, bytes);
}

// @decomp va=0x1401f6280 symbol=DataCacheSection_Add status=cleaned name=CDataCacheSection::Add subsys=engine_core
extern "C" DECOMP_NOINLINE bool DataCacheSection_Add(Section* self, u64 id, void* data, u64 bytes, int flags, u64* out)
{
    self->methods->ensure(self, bytes, 1);
    Resource resource = {data, bytes, id, self};
    Pool* pool = self->pool;
    EnsureCapacity_140471810(pool, bytes);
    EnterCriticalSection(g_storage_14172FEB0.lock);
    Record* record = AllocateRecord(sizeof(Record));
    LeaveCriticalSection(g_storage_14172FEB0.lock);
    if (record)
    {
        static_cast<Resource&>(*record) = resource;
        record->handle = 0xffffffffu;
    }
    pool->methods->enter(pool);
    u16 index = Allocate_1404716A0(pool, true);
    u64 h = Insert_140471790(pool, index, record, record->size);
    pool->methods->leave(pool);

    Lookup_1401F86A0(self->manager->pad + 8, h)->handle = h;
    if (out)
        *out = h;
    self->totalBytes += bytes;
    ++self->totalCount;
    _InterlockedExchangeAdd64(&self->manager->totalBytes, bytes);
    _InterlockedIncrement64(&self->manager->totalCount);
    self->methods->add(self, id, h);
    ++g_adding_1660AB77C;
    if (flags & 1)
        self->methods->lock(self, h);
    self->methods->touch(self, h);
    Pool* unlockPool = self->pool;
    --g_adding_1660AB77C;
    Unlock_140471410(unlockPool, h);
    return true;
}

// @decomp va=0x1401f8530 symbol=DataManager_Release status=cleaned name=CDataManager::Release subsys=engine_core
extern "C" DECOMP_NOINLINE void DataManager_Release(Manager*, Record* record)
{
    Section* self = record->section;
    if (self)
    {
        Notification note;
        note.reason = self->manager->flushing ? 2 : 1;
        note.name = self->methods->name(self);
        note.id = record->id;
        note.data = record->data;
        note.size = record->size;
        if (self->client->methods->notify(self->client, &note))
        {
            u64 bytes = record->size;
            self->totalBytes -= bytes;
            --self->totalCount;
            _InterlockedExchangeAdd64(&self->manager->totalBytes, -s64(bytes));
            _InterlockedDecrement64(&self->manager->totalCount);
        }
    }
    Storage& store = g_storage_14172FEB0;
    Guard guard(store.lock);
    --store.count;
    record->data = store.head;
    store.head = record;
}
