#include "tier0/platform.h"

namespace
{
struct Entity;
struct EntitySlot
{
    Entity* entity;
    byte reserved[0x10];
    EntitySlot* next;
    byte pad[0x10];
};
struct Entity
{
    struct Methods
    {
        void* pad[39];
        void (*PreSave)(Entity*, byte*);
        void* unused[2];
        short (*GetType)(Entity*);
    }* methods;
    u32 handle;
    byte pad[0x4c];
    short index;
    byte gap[14];
    const char* className;
};
struct Record
{
    int id;
    short type;
    short unused;
    int index;
    int parent;
    u32 handle;
    u32 offsets[2];
    int reserved;
    int flags;
    int unused2;
    void* data;
    byte pad[16];
    const char* className;
};
static_assert(sizeof(Record) == 0x48, "Save record layout");
struct SaveSystem
{
    struct Methods
    {
        void* reserved[8];
        void* (*GetState)(SaveSystem*);
    }* methods;
};
extern "C" SaveSystem* g_SaveSystem_14D4EB688;
extern "C" EntitySlot g_Slots_14241F1A8[];
extern "C" EntitySlot* g_First_14271F1A8;
extern "C" int g_Count_14279F1FC;
extern "C" void** g_Listeners_142371A98;
extern "C" int g_ListenerCount_142371AB0;
extern "C" void NotifyListener_1403CC414(void*);
extern "C" void Reserve_140BD4330(void*, int);
extern "C" void Finalize_140BD4390(void*);

static FORCEINLINE Entity* Next(Entity* previous)
{
    EntitySlot* slot;
    if (!previous)
        slot = g_First_14271F1A8;
    else
    {
        u32 handle = previous->handle;
        s64 index = handle == ~0u ? 0xffff : (handle & 0xffff);
        slot = &g_Slots_14241F1A8[index];
        if (slot)
            slot = slot->next;
    }
    return slot ? slot->entity : nullptr;
}
}

// @decomp va=0x140c11110 size=407 symbol=PreSaveEntities_140C11110 status=cleaned name=CEntitySaveRestoreBlockHandler::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PreSaveEntities_140C11110(byte* handler, byte* save)
{
    int count = g_ListenerCount_142371AB0;
    for (int i = 0; i < count; ++i)
        NotifyListener_1403CC414(g_Listeners_142371A98[i]);

    *reinterpret_cast<void**>(handler + 0x10) = g_SaveSystem_14D4EB688->methods->GetState(g_SaveSystem_14D4EB688);
    Entity* entity = nullptr;
    while ((entity = Next(entity)) != nullptr)
        entity->methods->PreSave(entity, handler + 8);

    Reserve_140BD4330(save + 0x8040, g_Count_14279F1FC);
    entity = nullptr;
    int id = 0;
    while ((entity = Next(entity)) != nullptr)
    {
        auto& record = reinterpret_cast<Record*>(save + 0x87c8)[id];
        record.id = id;
        record.type = entity->methods->GetType(entity);
        record.className = entity->className;
        record.parent = -1;
        short idx = entity->index;
        record.index = idx != -1 ? idx : 0;
        record.handle = entity->handle;
        record.flags = 0;
        *reinterpret_cast<u64*>(record.offsets) = 0;
        record.data = nullptr;
        ++id;
    }
    Finalize_140BD4390(save + 0x8040);
}
