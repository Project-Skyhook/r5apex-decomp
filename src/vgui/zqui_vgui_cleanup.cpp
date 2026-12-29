// Destroys CVGui by deleting its critical section and purging callback, entry, and map storage.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

template<class T>
struct LinkedList
{
    struct Node
    {
        T value;
        u16 prev, next;
    };

    BufferCleanup::Buffer storage;
    u16 head, tail, firstFree, count, allocated, last;
    Node* elements;

    FORCEINLINE Node& operator[](u16 i)
    {
        return static_cast<Node*>(storage.data)[i];
    }

    FORCEINLINE void Destroy()
    {
        if (last != 0xffff)
        {
            for (u16 i = head; i != 0xffff;)
            {
                auto& node = (*this)[i];
                u16 next = (*this)[i].next;
                (*this)[i].prev = i;
                node.next = next == 0xffff ? firstFree : next;
                i = next;
            }
            if (head != 0xffff)
                firstFree = head;
            head = tail = 0xffff;
            count = 0;
        }
        BufferCleanup::Purge(storage);
    }
};

struct CVGui
{
    byte* table;
    byte state[0x60];
    List handles;
    LinkedList<int> slots;
    byte pad[8];
    LinkedList<void*> maps[2];
    List callbacks;
    void* context;
    LinkedList<void*> entries;
    void* next;
    void* lock;
};
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" void DeleteLock_14117FCF0(void*, int);
extern "C" void ClearMap_14052D760(LinkedList<void*>*);
extern "C" void ClearState_140527AE0(void*);
extern "C" byte Methods_141398CF8[], BaseMethods_141324A78[];
}

// @decomp va=0x140527c00 symbol=CVGui_Destroy_140527C00 status=cleaned name=CVGui_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGui_Destroy_140527C00(CVGui* self)
{
    self->table = Methods_141398CF8;
    auto lock = self->lock;
    if (lock)
    {
        DeleteCriticalSection(lock);
        DeleteLock_14117FCF0(lock, 40);
        self->lock = nullptr;
    }
    self->entries.Destroy();
    self->callbacks.Destroy();
    ClearMap_14052D760(&self->maps[1]);
    BufferCleanup::Purge(self->maps[1].storage);
    ClearMap_14052D760(&self->maps[0]);
    BufferCleanup::Purge(self->maps[0].storage);
    self->slots.Destroy();
    self->handles.Destroy();
    ClearState_140527AE0(self->state);
    self->table = BaseMethods_141324A78;
}
