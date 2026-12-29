// Weapons and combat: unlinks a weapon from tracking lists, resets effects, and destroys base state.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Node
{
    byte* object;
    u16 prev, next;
};

struct TurretList
{
    Node* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};

struct Weapon
{
    void** methods;
    u32 handle;
    byte pad[0x29e8 - 12];
    Weapon* next;
    Weapon* prev;
};

extern "C" Weapon* g_Head_14D4EE8A0;
extern "C" Weapon** g_Weapons_1427D4820;
extern "C" int g_Count_1427D4838;
extern "C" TurretList g_Turrets_1427D4028;
extern "C" TurretList g_List_1427D48D8;
extern "C" TurretList g_List_1427D4908;
extern "C" void* g_Methods_1415AA678[];
extern "C" void ResetEffects_1410105E0(Weapon*);
extern "C" void SetOwner_140FFD3D0(Weapon*, void*);
extern "C" __declspec(noalias) void Remove_140698440(TurretList*, Weapon* const*);
extern "C" void DestroyOutput_140D0D0C0(byte*);
extern "C" void BaseDtor_140CC5120(Weapon*);

static FORCEINLINE bool IsLinked(Weapon* self)
{
    return self->next || self->prev || g_Head_14D4EE8A0 == self;
}

static FORCEINLINE void RemoveFromList(Weapon* self)
{
    if (IsLinked(self))
    {
        if (self->next)
            self->next->prev = self->prev;
        if (self->prev)
            self->prev->next = self->next;
        if (g_Head_14D4EE8A0 == self)
            g_Head_14D4EE8A0 = self->next;
        self->next = nullptr;
        self->prev = nullptr;
    }
}

static FORCEINLINE void Unlink(TurretList& list, u16 index)
{
    bool linked;
    if (index < list.capacity && index <= list.last)
        linked = list.nodes[index].prev != index;
    else
        linked = false;
    if (!linked)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}
}

// @decomp va=0x140ffad20 symbol=WeaponDtor_140FFAD20 status=cleaned name=WeaponDtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponDtor_140FFAD20(Weapon* weapon)
{
    weapon->methods = g_Methods_1415AA678;
    if (IsLinked(weapon))
        RemoveFromList(weapon);
    ResetEffects_1410105E0(weapon);
    SetOwner_140FFD3D0(weapon, nullptr);
    if (weapon->handle != ~0u)
    {
        int index = -1;
        for (int i = 0; i < g_Count_1427D4838; ++i)
        {
            if (g_Weapons_1427D4820[i] == weapon)
            {
                index = i;
                break;
            }
        }
        if (index != -1 && g_Count_1427D4838 > 0)
        {
            if (index != g_Count_1427D4838 - 1)
                g_Weapons_1427D4820[index] = g_Weapons_1427D4820[g_Count_1427D4838 - 1];
            --g_Count_1427D4838;
        }
    }
    byte* self = reinterpret_cast<byte*>(weapon);
    TurretList& list = g_Turrets_1427D4028;
    u16 index = list.head;
    while (index != 0xffff)
    {
        if (list.nodes[index].object == self)
            break;
        index = list.nodes[index].next;
    }
    if (index != 0xffff)
    {
        Unlink(list, index);
        list.nodes[index].next = list.freeHead;
        list.freeHead = index;
    }
    Weapon* entry = weapon;
    Remove_140698440(&g_List_1427D48D8, &entry);
    Remove_140698440(&g_List_1427D4908, &entry);
    DestroyOutput_140D0D0C0(self + 0x2a50);
    DestroyOutput_140D0D0C0(self + 0x2a28);
    DestroyOutput_140D0D0C0(self + 0x2a00);
    *reinterpret_cast<void**>(self + 0x1528) = nullptr;
    _ReadWriteBarrier();
    *reinterpret_cast<void**>(self + 0x1500) = nullptr;
    *reinterpret_cast<void**>(self + 0x14d8) = nullptr;
    BaseDtor_140CC5120(weapon);
}


