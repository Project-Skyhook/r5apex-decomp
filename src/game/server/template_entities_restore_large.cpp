// Server CTemplate_SaveRestoreBlockHandler template entity restore routine.
#include <intrin.h>
#include <string.h>

namespace
{
struct Entity
{
    char* name;
    void* data;
    char pad[8];
    int size;
    void* next;
    void* extra;
};
struct Restore
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void ReadFields(Entity*, void*) = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual short ReadShort() = 0;
    virtual int ReadInt() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void ReadBytes(void*, int, int) = 0;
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
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" EntityList g_EntityList_165D2D4C0;

extern "C" int g_TemplateIndex_14D4ECC70;
extern "C" char g_TemplateMap_14172A250[];
extern "C" void ClearEntities_140E1B3A0();
extern "C" void ClearStorage_140E7D130();

static __forceinline void* Allocate(unsigned long long size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538->Allocate(size);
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

// @decomp va=0x140e1b5f0 symbol=RestoreTemplates_140E1B5F0 status=cleaned name=CTemplate_SaveRestoreBlockHandler::vfunc_7 subsys=server_and_world
extern "C" void RestoreTemplates_140E1B5F0(char* self, Restore* restore)
{
    if (!self[8])
        return;
    EntityList& list = g_EntityList_165D2D4C0;
    ClearEntities_140E1B3A0();
    list.count = 0;
    ClearStorage_140E7D130();
    g_TemplateIndex_14D4ECC70 = restore->ReadInt();
    int count = restore->ReadShort();

    while (count)
    {
        --count;
        Entity* item = static_cast<Entity*>(Allocate(sizeof(Entity)));
        restore->ReadFields(item, g_TemplateMap_14172A250);
        char buffer[2048];
        restore->ReadBytes(buffer, sizeof(buffer), 0);
        char* name = static_cast<char*>(Allocate(strlen(buffer) + 1));
        if (name)
            strcpy(name, buffer);
        item->name = name;
        item->data = Allocate(item->size);
        restore->ReadBytes(item->data, item->size, 0);
        item->next = nullptr;

        int index = list.count;
        long long amount = index + 1 - list.capacity;
        if (amount > 0)
            Grow(list, amount);
        ++list.count;
        list.memory[index] = item;
    }
}
