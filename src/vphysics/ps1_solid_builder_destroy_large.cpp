// Source Engine vphysics: DestroySolidBuilder implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}


extern "C" void Delete_14117FCF0(void*, size_t);
struct Result
{
    struct Methods
    {
        void* reserved;
        void (*Release)(Result*, int);
    }* methods;
    int last;
    struct Entry { void* key; void* value; }* entries;
};
struct Face
{
    struct Methods
    {
        void (*Release)(Face*, int);
    }* methods;
    void* owner;
    Face* next;
    Face* prev;
};
struct Block
{
    byte data[32];
    Block* next;
};
struct Solid
{
    byte state[0x58];
    Face* head;
    int count;
    void* points;
    int pointCount;
    void* edges;
    int edgeCount;
    Block* blocks;

    static FORCEINLINE void Free(void*& data, void* allocation)
    {
        if (allocation)
        {
            Allocator* mem = Memory();
            mem->methods->Free(mem, allocation);
            data = nullptr;
        }
    }

    FORCEINLINE void Clear()
    {
        while (Face* face = head)
        {
            if (face->prev)
                face->prev->next = face->next;
            else
                head = face->next;
            if (face->next)
                face->next->prev = face->prev;
            face->next = reinterpret_cast<Face*>(-1);
            --count;
            face->methods->Release(face, 1);
        }
        for (Block* block = blocks; block; )
        {
            Block* next = block->next;
            Delete_14117FCF0(block, 48);
            block = next;
        }
        void* edgeStorage = edges;
        blocks = nullptr;
        Free(edges, edgeStorage);
        Free(points, points);
    }
};
struct Builder
{
    Solid* solid;
    void* source;
    Result* result;
};
}

// @decomp va=0x140557510 symbol=DestroySolidBuilder_140557510 status=cleaned name=DestroySolidBuilder subsys=physics
extern "C" DECOMP_NOINLINE void DestroySolidBuilder_140557510(Builder* self)
{
    for (int i = self->result->last; i >= 0; --i)
    {
        if (void* entry = self->result->entries[i].value)
            Delete_14117FCF0(entry, 16);
    }
    if (self->result)
        self->result->methods->Release(self->result, 1);
    self->result = nullptr;
    if (Solid* solid = self->solid)
    {
        solid->Clear();
        Delete_14117FCF0(solid, 0x98);
    }
    self->solid = nullptr;
}
