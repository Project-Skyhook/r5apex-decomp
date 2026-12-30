#include <cstring>
#include "tier0/memalloc.h"
#include <intrin.h>

namespace
{
struct Entity { void* methods; int handle; };
struct Rope
{
    struct Methods
    {
        void* slots[0x2e8 / 8];
        void (*Init)(Rope*, int, int);
        void* more[(0x3a0 - 0x2f0) / 8];
        void (*SetTime)(Rope*, float);
    }* methods;
    byte pad[0xb50 - 8];
    unsigned flags;
    byte gap[0xdd8 - 0xb54];
    int count, first, second;
    int reserved;
    u16 firstAttachment, secondAttachment;
    byte gap2[0xe34 - 0xdec];
    unsigned active;
    byte gap3[0xe44 - 0xe38];
    float width;
    byte tail[0xf00 - 0xe48];
};
static_assert(sizeof(Rope) == 0xf00, "Rope allocation size");
extern "C" Rope* Construct_1406C2FC0(void*);
extern "C" void InitRopeMaterial_1406C3AE0(Rope*, const char*);
}

// @decomp va=0x1406c3470 symbol=CreateClientRope_1406C3470 status=cleaned name=CreateClientRope subsys=client_entities
extern "C" DECOMP_NOINLINE Rope* CreateClientRope_1406C3470(Entity* first, Entity* second, int firstAttachment, int secondAttachment, float width,
    const char* material, int count, unsigned flags)
{
    IMemAlloc* alloc = MemAlloc_Get();
    _ReadBarrier();
    void* memory = alloc->AllocImpl(sizeof(Rope));
    memset(memory, 0, sizeof(Rope));
    Rope* rope = memory ? Construct_1406C2FC0(memory) : nullptr;
    rope->methods->Init(rope, 0, 0);
    if (first)
    {
        rope->first = first->handle;
        _ReadWriteBarrier();
        rope->active |= 1;
    }
    if (second)
    {
        rope->second = second->handle;
        _ReadWriteBarrier();
        rope->active |= 2;
    }
    rope->firstAttachment = u16(firstAttachment);
    rope->secondAttachment = u16(secondAttachment);
    rope->width = width;
    rope->count = count < 2 ? 2 : count > 15 ? 15 : count;
    rope->flags = flags;
    InitRopeMaterial_1406C3AE0(rope, material);
    rope->methods->SetTime(rope, -1293.0f);
    return rope;
}
