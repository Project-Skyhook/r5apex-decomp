// Network: closes buffers and frees resources for a network state object.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void CloseBuffer_14030AA40(void*);
extern "C" void DestroyItem_1401FB480(void*);
extern "C" void DestroyBlock_1401FB430(void*);
extern "C" void DestructArray_1401F96C0(void*, size_t, size_t, void (*)(void*));
extern "C" void DeleteArray_14117FCF0(void*, size_t);
extern "C" void* Clear_14119FFD0(void*, int, size_t);

static FORCEINLINE void Release(void* memory)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    allocator->Free(memory);
}

struct Record
{
    void* data;
    void* items;
    byte blocks[3][24];

    FORCEINLINE void Destroy()
    {
        Release(data);
        if (items)
        {
            auto* count = static_cast<size_t*>(items) - 1;
            DestructArray_1401F96C0(items, 72, *count, DestroyItem_1401FB480);
            DeleteArray_14117FCF0(count, 8 + 72 * *count);
        }
        data = nullptr;
        items = nullptr;
        DestructArray_1401F96C0(blocks, 24, 3, DestroyBlock_1401FB430);
    }
};

struct State
{
    bool ownsRecords;
    byte pad[23];
    void* primary;
    void* auxiliary;
    Record* records;
    byte reserved[0x1085c0-48];
    byte buffers[4][0x140];
    byte gap[0x110b00-0x108ac0];
    byte last[0x140];
    void* storage;
    byte tail[56];
};
static_assert(sizeof(State) == 0x110c80, "State size");
}

// @decomp va=0x140339ce0 symbol=ShutdownState_140339CE0 status=cleaned name=ShutdownState subsys=network
extern "C" DECOMP_NOINLINE void ShutdownState_140339CE0(State* state)
{
    CloseBuffer_14030AA40(state->buffers[1]);
    CloseBuffer_14030AA40(state->buffers[0]);
    CloseBuffer_14030AA40(state->last);
    Release(state->storage);
    CloseBuffer_14030AA40(state->buffers[2]);
    CloseBuffer_14030AA40(state->buffers[3]);
    if (state->ownsRecords)
    {
        Release(state->auxiliary);
        Record* records = state->records;
        if (records)
        {
            auto* count = reinterpret_cast<size_t*>(records) - 1;
            size_t remaining = *count;
            auto* end = records + remaining;
            while (remaining)
            {
                --remaining;
                (--end)->Destroy();
            }
            DeleteArray_14117FCF0(count, 8 + *count * sizeof(Record));
        }
    }
    Release(state->primary);
    Clear_14119FFD0(state, 0, sizeof(*state));
}
