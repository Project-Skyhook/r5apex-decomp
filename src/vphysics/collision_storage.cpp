// @decomp-flags /d2SSAOptimizer-
// CPhysicsCollision storage allocator and destruction helpers
#include "tier0/platform.h"

namespace
{
struct Allocator;
struct AllocMethods
{
    void* reserved;
    void* (*alloc)(Allocator*, size_t);
    void* gap[3];
    void (*free)(Allocator*, void*);
};
struct Allocator { AllocMethods* methods; };
struct Block { u8 reserved[24]; void* data; };
struct Parser { void* methods; const char* input; u8 state[1024]; };
struct Array { u32 capacity; int count; void** entries; };
struct Shape;
struct ShapeMethods
{
    void* gap[2];
    void (*collect)(Shape*, Array*);
    void (*destroy)(Shape*);
};
struct Shape { ShapeMethods* methods; };
struct Store { u8 reserved[16]; void* data; void* fixed; };
}

extern "C" Allocator* Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void* ParserMethods_1413A9DB8[];
extern "C" void Read_140593410(Parser*);
extern "C" void Delete_14117FCF0(void*, size_t);

static FORCEINLINE Allocator* Mem()
{
    auto* allocator = Allocator_14D40B538;
    if (!allocator)
        Allocator_14D40B538 = allocator = GetAllocator_140462930();
    return allocator;
}

// @decomp va=0x14058c6e0 symbol=PhysicsStorage_Destroy status=cleaned name=CPhysicsCollision::vfunc_4 subsys=physics
extern "C" DECOMP_NOINLINE void PhysicsStorage_Destroy(void*, Shape* shape)
{
    shape->methods->destroy(shape);
}

// @decomp va=0x14058d200 symbol=PhysicsStorage_AllocateBlock status=cleaned name=CPhysicsCollision::vfunc_22 subsys=physics
extern "C" DECOMP_NOINLINE void* PhysicsStorage_AllocateBlock(void*, Block* block, size_t size)
{
    void* data = block->data;
    if (data)
    {
        auto* mem = Allocator_14D40B538;
        if (!mem)
        {
            mem = GetAllocator_140462930();
            data = block->data;
            Allocator_14D40B538 = mem;
        }
        mem->methods->free(mem, data);
        block->data = nullptr;
    }
    if (size)
    {
        Allocator* mem = Mem();
        block->data = mem->methods->alloc(mem, size);
    }
    return block->data;
}

// @decomp va=0x14058d290 symbol=PhysicsStorage_FreeBlock status=cleaned name=CPhysicsCollision::vfunc_23 subsys=physics
extern "C" DECOMP_NOINLINE void PhysicsStorage_FreeBlock(void*, Block* block)
{
    void* data = block->data;
    if (data)
    {
        auto* mem = Allocator_14D40B538;
        if (!mem)
        {
            mem = GetAllocator_140462930();
            data = block->data;
            Allocator_14D40B538 = mem;
        }
        mem->methods->free(mem, data);
    }
    block->data = nullptr;
}

// @decomp va=0x14058d350 symbol=PhysicsStorage_CreateParser status=cleaned name=CPhysicsCollision::vfunc_16 subsys=physics
extern "C" DECOMP_NOINLINE Parser* PhysicsStorage_CreateParser(void*, const char* input)
{
    Allocator* mem = Mem();
    Parser* parser = static_cast<Parser*>(mem->methods->alloc(mem, sizeof(Parser)));
    if (parser)
    {
        parser->methods = ParserMethods_1413A9DB8;
        parser->input = input;
        Read_140593410(parser);
        return parser;
    }
    return nullptr;
}

// @decomp va=0x14058c060 symbol=PhysicsStorage_Count status=cleaned name=CPhysicsCollision::vfunc_12 subsys=physics
extern "C" DECOMP_NOINLINE int PhysicsStorage_Count(void*, Shape* shape)
{
    Array array;
    array.count = 0;
    array.capacity = 0;
    array.entries = nullptr;
    shape->methods->collect(shape, &array);
    int count = array.count;
    void** entries = array.entries;
    if (entries != reinterpret_cast<void**>(&array + 1) && entries)
    {
        Allocator* mem = Mem();
        mem->methods->free(mem, entries);
    }
    return count;
}

// @decomp va=0x14058c0d0 symbol=PhysicsStorage_Collect status=cleaned name=CPhysicsCollision::vfunc_11 subsys=physics
extern "C" DECOMP_NOINLINE int PhysicsStorage_Collect(void*, Shape* shape, void* volatile* output, int limit)
{
    Array array;
    array.count = 0;
    array.capacity = 0;
    array.entries = nullptr;
    shape->methods->collect(shape, &array);
    int count = array.count;
    if (count > limit)
        count = limit;
    void** src = array.entries;
    for (s64 remaining = count; remaining; --remaining)
        *output++ = *src++;
    void** entries = array.entries;
    if (entries != reinterpret_cast<void**>(&array + 1) && entries)
    {
        Allocator* mem = Mem();
        mem->methods->free(mem, entries);
    }
    return count;
}

// @decomp va=0x14058e7c0 symbol=PhysicsStorage_DestroyStore status=cleaned name=PhysicsStorage_DestroyStore subsys=physics
extern "C" DECOMP_NOINLINE Store* PhysicsStorage_DestroyStore(Store* self)
{
    void* data = self->data;
    if (data != self->fixed && data)
    {
        Allocator* mem = Mem();
        mem->methods->free(mem, data);
        self->data = nullptr;
    }
    Delete_14117FCF0(self, sizeof(Store));
    return self;
}
