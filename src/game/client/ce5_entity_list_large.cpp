#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyEntityList.
// ---------------------------------------------------------------------------

namespace ClientEntityList
{
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
struct Node
{
    byte data[0x18];
    Node* next;
};
struct EntityList
{
    void* methods;
    Node entries[65536];
    Node* head;
    byte reserved[0x18];
    byte section[40];
    void* byIndex[65536];
    void* pending;
};
extern "C" byte g_Methods_141448620[];
extern "C" void RemoveEntity_140801D60(EntityList*, int);

// @decomp va=0x140801ce0 symbol=DestroyEntityList_140801CE0 status=cleaned name=DestroyEntityList subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyEntityList_140801CE0(EntityList* self)
{
    self->methods = g_Methods_141448620;
    Node* current = self->head;
    while (current)
    {
        Node* next = current->next;
        RemoveEntity_140801D60(self, int(current - self->entries));
        current = next;
    }
    self->pending = nullptr;
    DeleteCriticalSection(self->section);
}
}
