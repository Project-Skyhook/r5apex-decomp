#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Message
{
    void* data;
    u64 target, sender;
    float time;
    int serial;
};
struct List
{
    struct Node
    {
        Message message;
        u16 prev, next;
    };
    Node* nodes;
    u16 capacity;
    byte pad[14];
    u16 head, tail, firstFree, count, allocated, last;
    Node* elements;

};
struct Queue
{
    Message* data;
    byte pad[16];
    int count;
};
struct CVGui
{
    byte pad[0x58];
    int serial;
    u32 flags;
    int blocked;
    byte pad64[0x5c];
    List primary, secondary;
    Queue delayed;
    byte pad2[0x40];
    void* lock;
};
extern "C"
{
extern void (*Enter_1412969C0)(void*);
extern void (*Leave_1412969B0)(void*);
extern Object Pool_141F105C0;
void Destroy_140473210(void*);
extern Object Panels_1641E5740;
extern Object Time_141F0AD10;
void Queue_14052D950(Queue*, const Message*);
u16 Alloc_14052F030(List*);
void Warning_140464C60(const char*, ...);
}
static FORCEINLINE void Delete(void* data)
{
    if (data)
    {
        Destroy_140473210(data);
        Call<0x10, void>(&Pool_141F105C0, data);
    }
}

static DECOMP_NOINLINE void Unlink_14052EF90(List* list, u16 index)
{
    if (index >= list->capacity || index > list->last)
        return;
    auto& node = list->nodes[index];
    if (node.prev == index)
        return;
    if (node.prev != 0xffff)
        list->nodes[node.prev].next = node.next;
    else
        list->head = node.next;
    if (node.next != 0xffff)
        list->nodes[node.next].prev = node.prev;
    else
        list->tail = node.prev;
    node.next = node.prev = index;
    --list->count;
}

static FORCEINLINE void Append(List& list, const Message& message)
{
    u16 index = Alloc_14052F030(&list);
    if (index == 0xffff)
        return;
    Unlink_14052EF90(&list, index);
    auto& node = list.nodes[index];
    node.next = 0xffff;
    u16 tail = list.tail;
    node.prev = tail;
    list.tail = index;
    if (tail == 0xffff)
        list.head = index;
    else
        list.nodes[tail].next = index;
    ++list.count;
    Message copy = message;
    list.nodes[index].message = copy;
}
}

// @decomp va=0x140529310 symbol=PostMessage_140529310 status=cleaned name=CVGui::PostMessage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PostMessage_140529310(CVGui* self, void* panel, void* data, void* sender, float delay)
{
    if (self->blocked > 0)
    {
        Delete(data);
        return;
    }
    if (!panel)
    {
        Delete(data);
        return;
    }
    if (self->lock)
        Enter_1412969C0(self->lock);

    Message item;
    item.target = panel != reinterpret_cast<void*>(-1) ? Call<0x90, u64>(&Panels_1641E5740, panel) : 0xffffffffu;
    item.data = data;
    item.sender = Call<0x90, u64>(&Panels_1641E5740, sender);
    item.time = 0;
    item.serial = self->serial++;
    if (delay > 0)
    {
        item.time = float(Call<0x30, int>(&Time_141F0AD10)) + delay * 1000.0f;
        Queue_14052D950(&self->delayed, &item);
    }
    else if (self->flags & 4)
        Append(self->secondary, item);
    else
    {
        if (self->primary.count == 0xffff)
            Warning_140464C60("vgui message queue overflowed. This is frequently caused script errors coming from an infinite loop in script.\n");
        Append(self->primary, item);
    }
    if (self->lock)
        Leave_1412969B0(self->lock);
}
