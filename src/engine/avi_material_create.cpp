// @decomp-ltcg
#include "tier0/memalloc.h"
#include "tier1/material_list.h"
#include <string.h>
#include <new>
#include <intrin.h>

namespace
{
using MaterialList::List;

extern "C" byte g_MovieMethods_14133C708[];
struct Movie
{
    void* methods;
    void* material;
    byte pad10[8];
    void* texture;
    void* file;
    void* stream;
    void* frames;
    byte pad38[24];
    void* context;
    void* bitmap;
    byte info[44];
    byte pad8C[12];

    Movie()
    {
        methods = g_MovieMethods_14133C708;
        material = nullptr;
        _ReadWriteBarrier();
        texture = nullptr;
        memset(info, 0, sizeof(info));
        context = nullptr;
        bitmap = nullptr;
        stream = nullptr;
        file = nullptr;
        frames = nullptr;
    }
};
static_assert(sizeof(Movie) == 0x98, "AVI material size");

struct AviSystem
{
    byte pad00[0x40];
    List materials;
};

extern "C" u16 AllocateMaterial_1402ACAD0(List*);
extern "C" bool OpenMovie_1402AA850(Movie*, const char*, const char*, const char*);

static DECOMP_NOINLINE void UnlinkMaterial_1402ACA30(List* list, u16 index)
{
    MaterialList::Unlink(list, index);
}
}

// @decomp va=0x1402ac240 symbol=CAvi_CreateAVIMaterial status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE u16 CAvi_CreateAVIMaterial(AviSystem* self, const char* name, const char* file, const char* path)
{
    List* list = &self->materials;
    u16 slot = AllocateMaterial_1402ACAD0(list);
    u16 index = 0xffff;
    if (slot != 0xffff)
    {
        UnlinkMaterial_1402ACA30(list, slot);
        auto& node = list->nodes[slot];
        node.next = 0xffff;
        u16 tail = list->tail;
        node.prev = tail;
        list->tail = slot;
        if (tail == 0xffff)
            list->head = slot;
        else
            list->nodes[tail].next = slot;
        ++list->count;
        index = slot;
    }
    void* storage = MemAlloc_Get()->AllocImpl(sizeof(Movie));
    Movie* movie = storage ? ::new (storage) Movie : nullptr;
    list->nodes[index].item = movie;
    OpenMovie_1402AA850(static_cast<Movie*>(list->nodes[index].item), name, file, path);
    return index;
}
