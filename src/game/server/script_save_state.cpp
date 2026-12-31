#include "game/server/entity_handle_cast.h"

namespace SaveState
{
struct Array
{
    int* data;
    s64 capacity;
    s64 grow;
    int size;
};
struct Table
{
    Array** data;
    s64 capacity;
    s64 grow;
    int size;
};
extern Table table_165C56A00;
struct Variable { byte reserved[0x6c]; int value; };
extern Variable* enabled_142327D88;
extern int mode_1695075E8;
extern byte state_1694FE770[32];
struct Event { byte pad[0x68]; Event* next; };
struct Queue { Event head; byte pad[8]; int count; };
extern Queue queue_1423A55F0;
struct Fields { void* data; int count; };
extern Fields queueMap_141727410, eventMap_141727D10;
struct Save
{
    struct Methods
    {
        void* pad[5];
        int (*write)(Save*, const char*, void*, int, void*, int);
        void (*begin)(Save*);
        void* unused;
        void (*end)(Save*);
        void* reserved[3];
        void (*writeInt)(Save*, int*, int);
        void* gap;
        void (*writeByte)(Save*, byte*, int);
        void* extra[29];
        void (*writeMode)(Save*, int*, int);
        void* gap2[3];
        void (*writeHandles)(Save*, int*, int);
    }* methods;
};

static FORCEINLINE void Cleanup(Array* array)
{
    for (int i = array->size - 1; i >= 0; --i)
    {
        byte* entity = ServerHandles::ResolveByIndex<byte>(array->data[i]);
        if (entity && !(entity[0x230] & 1))
            continue;
        if (array->size > 0)
        {
            if (i != array->size - 1)
                array->data[i] = array->data[array->size - 1];
            --array->size;
        }
    }
}
}
using namespace SaveState;

// @decomp va=0x140e528b0 symbol=SaveScriptArraysAndEvents_140E528B0 status=cleaned name=CVScriptPostEntitySaveRestoreBlockHandler::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveScriptArraysAndEvents_140E528B0(void*, Save* save)
{
    if (!enabled_142327D88->value)
        return;
    save->methods->begin(save);
    int count = table_165C56A00.size;
    save->methods->writeInt(save, &count, 1);
    for (int i = 0; i < count; ++i)
    {
        Cleanup(table_165C56A00.data[i]);
        Array* array = table_165C56A00.data[i];
        int size = array->size;
        save->methods->writeInt(save, &size, 1);
        save->methods->writeHandles(save, array->data, size);
    }
    save->methods->writeMode(save, &mode_1695075E8, 1);
    byte* state = state_1694FE770;
    for (size_t i = 0; i < 32; ++i)
        save->methods->writeByte(save, state + i, 1);
    save->methods->end(save);

    queue_1423A55F0.count = 0;
    for (Event* event = queue_1423A55F0.head.next; event; event = event->next)
        ++queue_1423A55F0.count;
    if (!save->methods->write(save, "EventQueue", &queue_1423A55F0, 0, queueMap_141727410.data, queueMap_141727410.count))
        return;
    for (Event* event = queue_1423A55F0.head.next; event; event = event->next)
    {
        if (!save->methods->write(save, "PEvent", event, 0, eventMap_141727D10.data, eventMap_141727D10.count))
            return;
    }
}
