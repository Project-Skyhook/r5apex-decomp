// Source Engine networksystem: ActivateSnapshotEntities and UpdateSnapshotEntities implementations.
#include "tier0/platform.h"

namespace
{
struct SnapshotEntity
{
    struct Methods
    {
        void* reserved[12];
        void (*Activate)(SnapshotEntity*);
        void (*Update)(SnapshotEntity*);
    }* methods;
};

struct EntityList
{
    struct Methods
    {
        void* reserved;
        SnapshotEntity* (*GetEntity)(EntityList*, unsigned);
    }* methods;
};

struct UpdateScope
{
    struct Methods
    {
        void* reserved[51];
        void (*Begin)(UpdateScope*);
        void (*End)(UpdateScope*);
    }* methods;
};

struct UpdateSettings
{
    byte reserved[0x6c];
    unsigned rangeLength;
};

extern "C" UpdateSettings* g_UpdateSettings_141747858;
extern "C" UpdateScope* g_UpdateScope_14B37C3C0;
extern "C" EntityList* g_EntityList_14B37BCA8;
extern "C" int g_State_14B393750[];
extern "C" byte g_Activated_14B38F750[];
}

// @decomp va=0x1402bb5b0 symbol=ActivateSnapshotEntities_1402BB5B0 status=cleaned name=ActivateSnapshotEntities subsys=network
extern "C" DECOMP_NOINLINE void ActivateSnapshotEntities_1402BB5B0()
{
    auto* scope = g_UpdateScope_14B37C3C0;
    scope->methods->Begin(scope);
    for (int index = 0; index < 0x4000; ++index)
    {
        if (g_State_14B393750[index] == 1 && !g_Activated_14B38F750[index])
        {
            auto* list = g_EntityList_14B37BCA8;
            auto* entity = list->methods->GetEntity(list, index);
            entity->methods->Activate(entity);
            g_Activated_14B38F750[index] = 1;
        }
    }
    scope = g_UpdateScope_14B37C3C0;
    scope->methods->End(scope);
}

// @decomp va=0x1402bb640 symbol=UpdateSnapshotEntities_1402BB640 status=cleaned name=UpdateSnapshotEntities subsys=network
extern "C" DECOMP_NOINLINE void UpdateSnapshotEntities_1402BB640(size_t first)
{
    unsigned start = static_cast<unsigned>(first);
    unsigned end = g_UpdateSettings_141747858->rangeLength + start;
    if (end > 0x3fff)
        end = 0x3fff;

    if (start < end)
    {
        auto* state = &g_State_14B393750[start];
        auto index = static_cast<unsigned>(first);
        do
        {
            if (*state)
            {
                auto* list = g_EntityList_14B37BCA8;
                auto* entity = list->methods->GetEntity(list, index);
                entity->methods->Update(entity);
            }
            ++index;
            ++state;
        } while (index < end);
    }
}




