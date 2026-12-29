// Source Engine networksystem: UpdateSnapshotRange and UpdateSnapshotEntity implementations.
#include "tier0/platform.h"

namespace
{
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
struct ClientClass
{
    byte reserved[0x28];
    int id;
};
struct Handle
{
    byte reserved[10];
    u16 serial;
};
struct Entity
{
    struct Methods
    {
        void* slot0;
        Handle* (*GetHandle)(Entity*);
        void* slot2;
        ClientClass* (*GetClass)(Entity*);
    }* methods;
};
struct EntityList
{
    struct Methods
    {
        void* slot0;
        Entity* (*GetEntity)(EntityList*, int);
    }* methods;
};

extern "C" ConVar* g_BatchSize_1418401D8;
extern "C" volatile int g_Count_1670A250C;
extern "C" volatile int g_Tick_1670A2624;
extern "C" void* g_Snapshot_1670A2770;
extern "C" EntityList* g_Entities_14B37BCA8;
extern "C" u16 g_Entries_1670A2780[];
extern "C" volatile bool g_Seen_1670AA780[];
extern "C" int g_State_14B393750[];
extern "C" int g_LastTick_14B3B3760[];
extern "C" int UpdateSnapshot_1402BCE20(void*, int, int, int, bool);
}

// @decomp va=0x1402d7f90 symbol=UpdateSnapshotRange_1402D7F90 status=cleaned name=UpdateSnapshotRange subsys=network
extern "C" DECOMP_NOINLINE void UpdateSnapshotRange_1402D7F90(int start)
{
    int end = start + g_BatchSize_1418401D8->value;
    if (g_Count_1670A250C < end)
        end = g_Count_1670A250C;
    void* snapshot = g_Snapshot_1670A2770;
    for (int i = start; i < end; ++i)
    {
        int tick = g_Tick_1670A2624;
        int index = g_Entries_1670A2780[i];
        Entity* ent = g_Entities_14B37BCA8->methods->GetEntity(g_Entities_14B37BCA8, index);
        if (!ent)
            continue;
        int id = ent->methods->GetClass(ent)->id;
        int serial = ent->methods->GetHandle(ent)->serial;
        if (UpdateSnapshot_1402BCE20(snapshot, index, id, serial, !g_Seen_1670AA780[index]))
        {
            g_Seen_1670AA780[index] = 1;
            if (!g_State_14B393750[index])
                g_State_14B393750[index] = 2;
            g_LastTick_14B3B3760[index] = tick;
        }
    }
}

// @decomp va=0x1402d7ed0 symbol=UpdateSnapshotEntity_1402D7ED0 status=cleaned name=UpdateSnapshotEntity subsys=network
extern "C" DECOMP_NOINLINE void UpdateSnapshotEntity_1402D7ED0(void* snapshot, int index, int tick)
{
    auto* list = g_Entities_14B37BCA8;
    auto* entity = list->methods->GetEntity(list, index);
    if (!entity)
        return;

    const int id = entity->methods->GetClass(entity)->id;
    const int serial = entity->methods->GetHandle(entity)->serial;
    if (UpdateSnapshot_1402BCE20(snapshot, index, id, serial, !g_Seen_1670AA780[index]))
    {
        g_Seen_1670AA780[index] = true;
        if (!g_State_14B393750[index])
            g_State_14B393750[index] = 2;
        g_LastTick_14B3B3760[index] = tick;
    }
}
