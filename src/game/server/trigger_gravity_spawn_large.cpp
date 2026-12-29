// Server CTriggerPointGravity spawn handler.
#include <intrin.h>

namespace
{
typedef unsigned __int64 Flags;
struct Entity
{
    void (**table)(Entity*, Flags*);
    char pad[0x30];
    void (*touch)(Entity*, Entity*);
    char pad40[0xcb0 - 0x40];
    Flags flags;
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
extern "C" void SpawnTrigger_140E31BC0(Entity*);
extern "C" void GravityTouch_140E363D0(Entity*, Entity*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" EntityList g_EntityList_165C56440;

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

static __forceinline void ClearFlags(Flags* flags, Flags mask)
{
    Flags value = *flags & ~mask;
    if (*flags != value)
    {
        Entity* owner = reinterpret_cast<Entity*>(reinterpret_cast<char*>(flags) - 0xcb0);
        owner->table[284](owner, flags);
        *flags = value;
    }
}

// @decomp va=0x140e35eb0 symbol=SpawnGravity_140E35EB0 status=cleaned name=CTriggerPointGravity::SpawnGravity subsys=server_and_world
extern "C" void SpawnGravity_140E35EB0(Entity* self)
{
    SpawnTrigger_140E31BC0(self);
    self->touch = GravityTouch_140E363D0;
    EntityList& list = g_EntityList_165C56440;
    int index = list.count;
    long long amount = index + 1 - list.capacity;
    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    list.memory[index] = self;

    Flags* flags = &self->flags;
    ClearFlags(flags, 7);
    ClearFlags(flags, 0x10010);
}
