// @decomp-flags /fp:precise
// Server entity list record allocation and registration initializer.
#include <intrin.h>

namespace
{
struct ChangeList
{
    char pad[64];
    short flags[1];
};
struct Entity
{
    void* table;
    char pad[0x50];
    short index;
    char pad5a[0xb10 - 0x5a];
    int mode;
    float start, end;
    int values[6];
    int id;
    volatile int handle;
};
struct EntityList
{
    Entity** memory;
    long long capacity;
    long long growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Entity** Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Entity** Reallocate(Entity** memory, unsigned long long size) = 0;
};
}
extern "C" ChangeList** g_ChangeLists_14D4EC368;
extern "C" void* g_EntityTable_14154AB40[];
extern "C" void InitBase_140E0D910(Entity*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" EntityList g_EntityList_165D2CC10;

template<class T>
static __forceinline void Set(Entity* self, T& field, T value)
{
    if (field != value)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_ChangeLists_14D4EC368[15]->flags[self->index], 0x200);
        field = value;
    }
}

static __forceinline void Grow(EntityList& list, long long amount)
{
    if (list.growSize < 0)
        return;

    unsigned __int64 result;
    _addcarry_u64(0, amount, 0, &result);
    long long requested = result + list.capacity;
    long long capacity = list.capacity;
    if (list.growSize)
    {
        capacity = requested - 1;
        capacity -= capacity % list.growSize;
        _addcarry_u64(0, capacity, list.growSize, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 4;
        if (capacity < requested)
        {
            do { capacity *= 2; } while (capacity < requested);
            _ReadWriteBarrier();
        }
    }
    if (capacity < requested)
    {
        if (!capacity && requested < 0)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Reallocate(list.memory, list.capacity * sizeof(Entity*));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Entity*);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140e0d9c0 symbol=RegisterEntity_140E0D9C0 status=cleaned name=RegisterEntity subsys=server_and_world
extern "C" Entity* RegisterEntity_140E0D9C0(Entity* self)
{
    InitBase_140E0D910(self);
    self->table = g_EntityTable_14154AB40;
    self->start = self->end = 0;
    self->handle = -1;
    Set(self, self->mode, 0);
    Set(self, self->start, 0.0f);
    Set(self, self->end, 0.0f);
    Set(self, self->values[0], 0);
    Set(self, self->values[1], 0);
    Set(self, self->values[2], 0);
    Set(self, self->values[3], 0);
    Set(self, self->values[4], 0);
    Set(self, self->values[5], 0);
    Set(self, self->id, -1);

    EntityList& list = g_EntityList_165D2CC10;
    int index = list.count;
    long long amount = index + 1 - list.capacity;
    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    list.memory[index] = self;
    return self;
}
