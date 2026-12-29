// Turret: initializes a server turret entity and inserts it into the turret list.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <float.h>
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

struct Globals
{
    byte pad[0x78];
    short* flags;
};

extern "C" Globals* g_Globals_14D4EC368;
extern "C" void* g_TurretTable_1415A4978[];
extern "C" TurretList g_Turrets_1427CFF18;
extern "C" void BaseInit_140CD4970(byte*);
extern "C" u16 Allocate_140FE4840(TurretList*);
struct Vector { float x, y, z; };
extern "C" Vector g_Default_167215070;

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<volatile short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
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

template<class T>
static FORCEINLINE T& Field(byte* self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

// @decomp va=0x140fbc8a0 symbol=TurretInit_140FBC8A0 status=cleaned name=TurretInit subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* TurretInit_140FBC8A0(byte* self)
{
    BaseInit_140CD4970(self);
    Field<void**>(self, 0) = g_TurretTable_1415A4978;
    Field<int>(self, 0x5960) = 0;
    Field<int>(self, 0x5964) = 0;
    Field<volatile u32>(self, 0x5968) = 0;
    MarkChanged(self);
    Field<u64>(self, 0x596c) = ~0ull;
    Field<u64>(self, 0x5974) = ~0ull;
    Field<int>(self, 0x597c) = 0;
    Field<Vector>(self, 0x5980) = g_Default_167215070;
    Field<volatile u64>(self, 0x598c) = 0;
    if (Field<volatile float>(self, 0x598c) != FLT_MAX)
    {
        MarkChanged(self);
        Field<float>(self, 0x598c) = FLT_MAX;
    }
    if (Field<float>(self, 0x5990) != FLT_MAX)
    {
        MarkChanged(self);
        Field<float>(self, 0x5990) = FLT_MAX;
    }
    if (self[0xda0] != 1)
    {
        MarkChanged(self);
        self[0xda0] = 1;
    }
    TurretList& list = g_Turrets_1427CFF18;
    u16 index = Allocate_140FE4840(&list);
    if (index != 0xffff)
    {
        Unlink(list, index);
        Node& entry = list.nodes[index];
        entry.next = 0xffff;
        const u16 tail = list.tail;
        entry.prev = tail;
        list.tail = index;
        if (tail == 0xffff)
            list.head = index;
        else
            list.nodes[tail].next = index;
        ++list.count;
        list.nodes[index].object = self;
    }
    return self;
}


