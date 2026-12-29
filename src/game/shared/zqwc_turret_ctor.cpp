// Turret: constructs a client turret entity and allocates its tracking slot.
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Vector { float x, y, z; };
struct Entry
{
    byte* entity;
    u16 prev, next;
};

struct TurretList
{
    Entry* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, free, count, allocated, last;

    FORCEINLINE bool Contains(u16 i) const
    {
        if (i >= capacity || i > last)
            return false;
        return nodes[i].prev != i;
    }

    FORCEINLINE void Append(u16 i, byte* entity)
    {
        if (i == 0xffff)
            return;
        if (Contains(i))
        {
            Entry* old = &nodes[i];
            if (old->prev != 0xffff)
                nodes[old->prev].next = old->next;
            else
                head = old->next;
            if (old->next != 0xffff)
                nodes[old->next].prev = old->prev;
            else
                tail = old->prev;
            old->prev = old->next = i;
            --count;
        }

        Entry* node = &nodes[i];
        node->next = 0xffff;
        u16 prev = tail;
        node->prev = tail;
        tail = i;
        if (prev == 0xffff)
            head = i;
        else
            nodes[prev].next = i;
        ++count;
        nodes[i].entity = entity;
    }
};

extern "C" TurretList g_Turrets_14233F328;
extern "C" u16 AllocateEntry_140A1E290(TurretList*);
extern "C" void BaseCtor_140602440(byte*);
extern "C" const Vector g_Default_167215070;
extern "C" byte g_VTable_1414B1000[], g_VTable_1414B1ED0[], g_VTable_1414AFE18[], g_VTable_1414ACE88[], g_VTable_1414AB2F8[];

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}
}

// @decomp va=0x1409f9750 symbol=TurretCtor_1409F9750 status=cleaned name=TurretCtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* TurretCtor_1409F9750(byte* self)
{
    BaseCtor_140602440(self);
    Field<byte*>(self, 0) = g_VTable_1414B1000;
    Field<byte*>(self, 0x10) = g_VTable_1414B1ED0;
    Field<byte*>(self, 0x18) = g_VTable_1414AFE18;
    Field<byte*>(self, 0x20) = g_VTable_1414ACE88;
    Field<byte*>(self, 0x28) = g_VTable_1414AB2F8;
    Field<u64>(self, 0x1880) = 0;
    Field<int>(self, 0x1888) = 0;
    Field<u64>(self, 0x188c) = ~0ull;
    Field<u64>(self, 0x1894) = ~0ull;
    Field<int>(self, 0x189c) = 0;
    Field<Vector>(self, 0x18a0) = g_Default_167215070;
    self[0x780] = 1;
    Field<float>(self, 0x18ac) = FLT_MAX;
    Field<float>(self, 0x18b0) = FLT_MAX;
    self[0xff0] = 1;
    g_Turrets_14233F328.Append(AllocateEntry_140A1E290(&g_Turrets_14233F328), self);
    return self;
}
