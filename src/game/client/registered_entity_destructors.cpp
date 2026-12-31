#include "tier1/utlindexedlist.h"
#include "tier0/memalloc.h"
#include <string.h>
#include "tier0/pointer_bits.h"

namespace ClientEntityDestruction
{
struct Entity
{
    void* vtable[6];
};

struct EntityList
{
    Entity** entries;
    u8 pad[16];
    int count;

    FORCEINLINE int Find(Entity* item)
    {
        int index = 0;
        if (index >= count)
            return -1;
        Entity** iter = entries;
        for (; index < count; ++index, ++iter)
            if (*iter == item)
                return index;
        return -1;
    }

    FORCEINLINE void Remove(Entity* item)
    {
        int index = Find(item);
        if (index != -1 && count > 0)
        {
            if (index != count - 1)
                memcpy(&entries[index], &entries[count - 1], sizeof(Entity*));
            --count;
        }
    }
};

extern "C" void DeleteSized_1401B3280(void*, size_t);
extern "C" void DestroyAnimating_1405EB920(Entity*);
extern "C" void CleanupField_1408AD630(void*);
extern "C" void Server_BlockFree_140FB3D80(void*);

extern "C" EntityList g_Vehicles_1422D22B8;
extern "C" u8 VTable_1413ECA30[];
extern "C" u8 VTable_1413F5820[];
extern "C" u8 VTable_1413F9F20[];
extern "C" u8 VTable_1413F4F60[];
extern "C" u8 VTable_1413FB630[];

extern "C" EntityList g_Others_164C7C8E0;
extern "C" u8 VTable_1414536B8[];
extern "C" u8 VTable_141478F70[];
extern "C" u8 VTable_141455348[];
extern "C" u8 VTable_1414522B0[];
extern "C" u8 VTable_141455330[];

struct TurretListNode
{
    Entity* object;
    u16 prev;
    u16 next;
    u8 pad[4];
};

using TurretList = CUtlIndexedList<TurretListNode>;

extern "C" u8 VTable_1414B1000[];
extern "C" u8 VTable_1414B1ED0[];
extern "C" u8 VTable_1414AFE18[];
extern "C" u8 VTable_1414ACE88[];
extern "C" u8 VTable_1414AB2F8[];
extern "C" TurretList g_Turrets_14233F328;

FORCEINLINE void FreeEntity(Entity* entity, unsigned flags, size_t size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->FreeImpl(entity);
        }
        else
            DeleteSized_1401B3280(entity, size);
    }
}
}
using namespace ClientEntityDestruction;

// @decomp va=0x1406e0ab0 symbol=C_PlayerVehicle_Destroy_1406E0AB0 status=cleaned name=C_PlayerVehicle::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* C_PlayerVehicle_Destroy_1406E0AB0(Entity* self, unsigned flags)
{
    self->vtable[0] = VTable_1413ECA30;
    self->vtable[2] = VTable_1413F5820;
    self->vtable[3] = VTable_1413F9F20;
    self->vtable[4] = VTable_1413F4F60;
    self->vtable[5] = VTable_1413FB630;
    g_Vehicles_1422D22B8.Remove(self);
    Entity* object = PointerOps::ThroughCarry(self);
    CleanupField_1408AD630(reinterpret_cast<u8*>(self) + 0x1348);
    CleanupField_1408AD630(reinterpret_cast<u8*>(self) + 0x1344);
    DestroyAnimating_1405EB920(object);
    FreeEntity(self, flags, 0x13c0);
    return self;
}

// @decomp va=0x140853c30 symbol=DestroyClientEntity_140853C30 status=cleaned name=sub_140853c30 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* DestroyClientEntity_140853C30(Entity* self, unsigned flags)
{
    self->vtable[0] = VTable_1414536B8;
    self->vtable[2] = VTable_141478F70;
    self->vtable[3] = VTable_141455348;
    self->vtable[4] = VTable_1414522B0;
    self->vtable[5] = VTable_141455330;
    g_Others_164C7C8E0.Remove(self);
    Entity* object = PointerOps::ThroughCarry(self);
    CleanupField_1408AD630(reinterpret_cast<byte*>(self) + 0x1354);
    CleanupField_1408AD630(reinterpret_cast<byte*>(self) + 0x1350);
    object = PointerOps::ThroughCarry(object);
    Server_BlockFree_140FB3D80(reinterpret_cast<byte*>(self) + 0x1320);
    DestroyAnimating_1405EB920(object);
    FreeEntity(self, flags, 0x1380);
    return self;
}

// @decomp va=0x1406025f0 symbol=DestroyClientEntity_1406025F0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* DestroyClientEntity_1406025F0(Entity* self, unsigned flags)
{
    Entity* object = PointerOps::ThroughCarry(self);
    CleanupField_1408AD630(reinterpret_cast<byte*>(self) + 0x1778);
    CleanupField_1408AD630(reinterpret_cast<byte*>(self) + 0x176c);
    CleanupField_1408AD630(reinterpret_cast<byte*>(self) + 0x1768);
    DestroyAnimating_1405EB920(object);
    FreeEntity(self, flags, 0x1880);
    return self;
}

static FORCEINLINE void Unlink(TurretList& list, u16 index)
{
    bool linked;
    if (index < list.m_nAlloc && index <= list.m_LastAlloc)
        linked = list.m_pMemory[index].prev != index;
    else
        linked = false;
    if (!linked)
        return;
    TurretListNode& node = list.m_pMemory[index];
    if (node.prev != 0xFFFF)
        list.m_pMemory[node.prev].next = node.next;
    else
        list.m_Head = node.next;
    if (node.next != 0xFFFF)
        list.m_pMemory[node.next].prev = node.prev;
    else
        list.m_Tail = node.prev;
    node.prev = node.next = index;
    --list.m_NumElems;
}

// @decomp va=0x1409f9930 symbol=DestroyTurret_1409F9930 status=cleaned name=C_Turret_ScalarDeletingDtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Entity* DestroyTurret_1409F9930(Entity* self, int flags)
{
    self->vtable[0] = VTable_1414B1000;
    self->vtable[2] = VTable_1414B1ED0;
    self->vtable[3] = VTable_1414AFE18;
    self->vtable[4] = VTable_1414ACE88;
    self->vtable[5] = VTable_1414AB2F8;

    TurretList& list = g_Turrets_14233F328;
    u16 index = list.m_Head;
    while (index != 0xFFFF)
    {
        if (list.m_pMemory[index].object == self)
            break;
        index = list.m_pMemory[index].next;
    }
    if (index != 0xFFFF)
    {
        Unlink(list, index);
        list.m_pMemory[index].next = list.m_FirstFree;
        list.m_FirstFree = index;
    }

    CleanupField_1408AD630(reinterpret_cast<byte*>(self) + 0x1778);
    auto* held = PointerOps::ThroughCarry(self);
    CleanupField_1408AD630(reinterpret_cast<byte*>(self) + 0x176C);
    CleanupField_1408AD630(reinterpret_cast<byte*>(self) + 0x1768);
    DestroyAnimating_1405EB920(held);
    FreeEntity(self, flags, 0x1900);
    return self;
}
