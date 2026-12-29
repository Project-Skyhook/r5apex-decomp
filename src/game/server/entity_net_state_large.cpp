// Server entity network state initialization helper.
#include <intrin.h>
// @decomp-flags /fp:precise

namespace
{
template<class T>
struct NetValue
{
    T value;
    T operator=(T next)
    {
        if (value != next)
            value = next;
        return value;
    }
};
struct State
{
    void* volatile table;
    void* owner;
    State* next;
    NetValue<int> fields[4];
    NetValue<float> position[3];
    NetValue<int> index;
    NetValue<float> time;
    NetValue<int> counters[4];
    NetValue<int> flags;
    NetValue<int> mode;
};
}
extern "C" State* g_StateList_14D4EBF00;
extern "C" void* g_StateTable_14153F860[];

// @decomp va=0x140e1bf10 symbol=InitState_140E1BF10 status=cleaned name=InitState subsys=server_and_world
extern "C" State* InitState_140E1BF10(State* self, void* owner)
{
    State* next = g_StateList_14D4EBF00;
    self->position[0].value = self->position[1].value = 0;
    _ReadWriteBarrier();
    self->next = next;
    self->position[2].value = 0;
    self->table = g_StateTable_14153F860;
    self->owner = owner;
    self->time.value = 0;
    g_StateList_14D4EBF00 = self;

    self->fields[0] = 0;
    self->fields[1] = 0;
    self->fields[2] = 0;
    self->fields[3] = 0;
    self->position[0] = 0;
    self->position[1] = 0;
    self->position[2] = 0;
    self->index = 0;
    self->time = 0.0f;
    self->counters[0] = self->counters[1] = self->counters[2] = self->counters[3] = 0;
    self->flags = 0;
    self->mode = 0;
    return self;
}
