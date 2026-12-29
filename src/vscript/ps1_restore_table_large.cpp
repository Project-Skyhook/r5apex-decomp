// Source Engine vscript: RestoreTable implementation.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    RefCounted* ref;

};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Table;
struct State
{
    byte pad[0x4288];
    Table* first;
};
struct Table
{
    void* methods;
    u32 refs;
    byte info[28];
    Table* next;
    Table* prev;
    State* owner;
    byte state[16];
    int capacity;
    int count;
    int reserved;
    int firstFree;
    int lastFree;
};
extern "C" State* g_State_1660AB2E8;
extern "C" void* g_TableMethods_14241D348;
extern "C" void RestoreBase_141094230(Table*, const Table*, const Object**, int);
extern "C" void Init_140B36DB0(Table*, int);
extern "C" void RestoreObject_141097690(Object*, const Object*, const Object**, int);
extern "C" void Insert_140B37490(Table*, const Object*, const Object*);
}

// @decomp va=0x1410943c0 symbol=RestoreTable_1410943C0 status=cleaned name=RestoreTable subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void RestoreTable_1410943C0(Table* table, const Table* source,
                                                         const Object** cursor, int context)
{
    RestoreBase_141094230(table, source, cursor, context);
    table->methods = g_TableMethods_14241D348;
    table->next = nullptr;
    table->prev = nullptr;
    table->owner = g_State_1660AB2E8;
    State* state = g_State_1660AB2E8;
    table->next = state->first;
    if (state->first)
        state->first->prev = table;
    state->first = table;
    int count = source->count;
    table->count = 0;
    table->firstFree = table->lastFree = -1;
    Init_140B36DB0(table, source->capacity);
    for (int i = 0; i < count; ++i)
    {
        ObjectPtr key, value;
        const Object* entry = *cursor;
        *cursor += 2;
        memcpy(&key, entry, sizeof(Object));
        memcpy(&value, entry + 1, sizeof(Object));
        RestoreObject_141097690(&key, entry, cursor, context);
        RestoreObject_141097690(&value, entry + 1, cursor, context);
        Insert_140B37490(table, &key, &value);
    }
    --table->refs;
}
