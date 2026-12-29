// CKeyValuesSystem memory allocation and deallocation routines
#include "tier0/platform.h"

namespace
{
struct Heap;
struct Methods
{
    void* reserved;
    void* (*alloc)(Heap*, size_t);
    void* pad[3];
    void (*free)(Heap*, void*);
    s64 (*size)(Heap*, void*);
};
struct Heap { Methods* methods; };

extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" s64 BytesAllocated_14D412768;

}

// @decomp va=0x14059d0f0 symbol=KeyValues_Allocate_14059D0F0 status=cleaned name=CKeyValuesSystem::AllocKeyValuesMemory subsys=physics
extern "C" DECOMP_NOINLINE void* KeyValues_Allocate_14059D0F0(void*, size_t bytes)
{
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    void* buffer = Heap_14D40B538->methods->alloc(Heap_14D40B538, bytes);
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    BytesAllocated_14D412768 += Heap_14D40B538->methods->size(Heap_14D40B538, buffer);
    return buffer;
}

// @decomp va=0x14059d160 symbol=KeyValues_Free_14059D160 status=cleaned name=CKeyValuesSystem::FreeKeyValuesMemory subsys=physics
extern "C" DECOMP_NOINLINE void KeyValues_Free_14059D160(void*, void* buffer)
{
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    s64 size = Heap_14D40B538->methods->size(Heap_14D40B538, buffer);
    if (size > 0)
        BytesAllocated_14D412768 -= size;
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    Heap_14D40B538->methods->free(Heap_14D40B538, buffer);
}
