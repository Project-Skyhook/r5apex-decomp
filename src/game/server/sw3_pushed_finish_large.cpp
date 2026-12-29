// Server finish pushed entities.
#include "tier0/platform.h"

namespace PushedEntities
{
struct Vector { float x, y, z; };
struct Entity
{
    void** methods;
    void Update(float time)
    {
        using Fn = void (*)(Entity*, float);
        reinterpret_cast<Fn>(methods[0x5b0 / 8])(this, time);
    }
};
struct Record { Entity* entity; Vector origin; };
template<class T>
struct List
{
    T* data;
    s64 capacity;
    s64 growSize;
    int count;
};
struct Globals { byte pad[0x30]; float interval; };
extern Globals* gpGlobals_14D4EC368;
extern List<Record> g_Pushed_1423CAE30;
extern List<Entity*> g_Others_1423CAE50;
extern void FinishPush_140B5E900(Entity*, const Vector*);
}
using namespace PushedEntities;

// @decomp va=0x140d7ebe0 symbol=FinishPushedEntities status=cleaned name=FinishPushedEntities subsys=server_and_world
extern "C" void FinishPushedEntities()
{
    int count = g_Pushed_1423CAE30.count;
    for (int i = 0; i < count; ++i)
    {
        Record& record = g_Pushed_1423CAE30.data[i];
        if (record.entity)
            FinishPush_140B5E900(record.entity, &record.origin);
    }
    for (int i = 0; i < g_Others_1423CAE50.count; ++i)
    {
        if (Entity* entity = g_Others_1423CAE50.data[i])
            FinishPush_140B5E900(entity, nullptr);
    }
    for (int i = 0; i < count; ++i)
    {
        if (Entity* entity = g_Pushed_1423CAE30.data[i].entity)
            entity->Update(gpGlobals_14D4EC368->interval);
    }
    for (int i = 0; i < g_Others_1423CAE50.count; ++i)
    {
        if (Entity* entity = g_Others_1423CAE50.data[i])
            entity->Update(gpGlobals_14D4EC368->interval);
    }
    g_Others_1423CAE50.count = 0;
    g_Pushed_1423CAE30.count = 0;
}
