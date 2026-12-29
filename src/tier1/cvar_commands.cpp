// @decomp-flags /d2SSAOptimizer-
// Source Engine tier1: CCvar iterator factory and command lookup helpers.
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
struct Callbacks { void** items; u8 storage[16]; int count; };
struct Registry { void* methods; Callbacks changes; Callbacks display; u8 padding[0x10]; u8 commands[8]; };
struct Command;
struct CommandMethods { void* reserved; bool (*isCommand)(Command*); };
struct Command { CommandMethods* methods; };
struct Iterator { void* methods; u8* owner; u8* list; int index; s64 current; };
}

extern "C" Allocator* Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void* IterMethods_1413A9E20[];
extern "C" Command* Find_140597A00(void*, const char*);
static FORCEINLINE Allocator* Mem()
{
    auto* allocator = Allocator_14D40B538;
    if (!allocator)
        Allocator_14D40B538 = allocator = GetAllocator_140462930();
    return allocator;
}

// @decomp va=0x140597c10 symbol=ConVarSystem_CreateIterator status=cleaned name=CCvar::FactoryInternalIterator subsys=physics
extern "C" DECOMP_NOINLINE Iterator* ConVarSystem_CreateIterator(u8* owner)
{
    Allocator* mem = Mem();
    Iterator* it = static_cast<Iterator*>(mem->methods->alloc(mem, sizeof(Iterator)));
    if (it)
    {
        it->methods = IterMethods_1413A9E20;
        it->owner = owner;
        it->list = owner + 0x58;
        it->index = -1;
        it->current = -1;
        return it;
    }
    return nullptr;
}

// @decomp va=0x1405983f0 symbol=ConVarSystem_FindCommand status=cleaned name=CCvar::FindCommand subsys=physics
extern "C" DECOMP_NOINLINE Command* ConVarSystem_FindCommand(Registry* self, const char* name)
{
    Command* command = Find_140597A00(self->commands, name);
    if (command && command->methods->isCommand(command))
        return command;
    return nullptr;
}
