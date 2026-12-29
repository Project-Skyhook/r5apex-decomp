// @decomp-ltcg
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Symbol {
    u16 index;
    FORCEINLINE const char* String() const;
};
struct Entry {
    u16 links[4];
    u16 pool, offset;
};
extern "C" Entry* entries_141F0A408;
extern "C" char** buffers_141F0A440;
FORCEINLINE const char* Symbol::String() const
{
    if (index == 0xffff)
        return "";
    const auto& entry = entries_141F0A408[index];
    return buffers_141F0A440[entry.pool] + 18 + entry.offset;
}
struct Panel {
    struct Methods {
        void* slots[24];
        const char* (*Name)(Panel*);
    }* methods;
};
struct Event {
    int type;
    Symbol name, variable, value;
    float delay;
};
struct Command {
    int type;
    u16 event;
    Symbol name, variable, value;
    float time;
    s64 target;
};
struct Controller {
    struct Methods {
        void* slots[46];
        Panel* (*Parent)(Controller*);
    }* methods;
    byte unused[0x274];
    float time;
    byte pad[0x40];
    Command* data;
    s64 capacity;
    s64 grow;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Command*& storage = data;
        if (storage)
            data = static_cast<Command*>(Memory()->Reallocate(storage, capacity * sizeof(Command)));
        else
        {
            size_t bytes = nNew * sizeof(Command);
            data = static_cast<Command*>(Memory()->Allocate(bytes));
        }
    }
};
extern "C" Panel* FindChild_1404C4D30(Panel*, const char*, bool);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void Run_140488060(Controller*, Panel*, u16, Symbol*);
extern "C" void AssignHandle_1404CDEF0(s64*, Panel*);
}

// @decomp va=0x140487da0 symbol=Animation_Queue_140487DA0 status=cleaned name=vgui::AnimationController::QueueCommand subsys=vgui_and_input
extern "C" void Animation_Queue_140487DA0(Controller* self, u16 event, Event* command, Panel* owner)
{
    if (!command->type)
    {
        if (!owner)
            return;
        auto panel = FindChild_1404C4D30(owner, command->name.String(), true);
        if (!panel)
        {
            panel = self->methods->Parent(self);
            if (Compare_140466D30(panel->methods->Name(panel), command->name.String()))
                return;
        }
        Run_140488060(self, panel, event, &command->name);
        return;
    }
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    self->data[index].target = -1;
    auto& entry = self->data[index];
    entry.event = event;
    entry.type = command->type;
    entry.name = command->name;
    entry.variable = command->variable;
    entry.value = command->value;
    entry.time = self->time + command->delay;
    AssignHandle_1404CDEF0(&entry.target, owner);
}
