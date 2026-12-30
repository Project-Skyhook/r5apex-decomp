
#include "tier0/platform.h"

namespace
{
struct TrackedEntity
{
    struct Methods
    {
        void* reserved[0x728 / 8];
        int (*ReadTick)(TrackedEntity*);
    }* methods;
    byte reserved[0xa14 - 8];
    int identifier;
};

struct LocalPlayer
{
    byte reserved[0x3f0];
    int identifier;
};

struct RecordedState
{
    byte reserved[0x178];
    int tick;
    byte reserved17C[0xf2b4 - 0x17c];
    int limit;
};

struct Engine
{
    struct Methods
    {
        void* reserved[0x1f0 / 8];
        int (*ReadPlaybackTick)(Engine*);
        void* reserved1F8[(0x230 - 0x1f8) / 8];
        int (*ReadPosition)(Engine*, void*);
        void* reserved238;
        int (*ReadRate)(Engine*, void*);
        void* reserved248[(0x2a0 - 0x248) / 8];
        void* (*ReadContext)(Engine*);
        void* reserved2A8[(0x348 - 0x2a8) / 8];
        bool (*UsePlaybackTick)(Engine*);
        void* reserved350[(0x6a0 - 0x350) / 8];
        bool (*UseRecordedState)(Engine*);
        void* reserved6A8[(0xd58 - 0x6a8) / 8];
        RecordedState* (*ReadRecordedState)(Engine*);
    }* methods;
};

union EntityHandle
{
    unsigned value;
    struct
    {
        uint16 index;
        uint16 serial;
    } parts;
};

struct EntitySlot
{
    LocalPlayer* entity;
    int serial;
    byte reserved[20];
};

extern "C" volatile EntityHandle g_LocalPlayer_14172E9CC;
extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" Engine* g_Engine_14D415040;
extern "C" TrackedEntity** g_TrackedEntities_16447CB18;
extern "C" int g_TrackedEntityCount_16447CB30;
extern "C" int sub_1405c22a0();
}

// @decomp va=0x1405c2440 symbol=CheckClientPlaybackTick_1405C2440 status=cleaned name=CHLClient::vfunc_113 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckClientPlaybackTick_1405C2440()
{
    auto handle = g_LocalPlayer_14172E9CC.value;
    LocalPlayer* local;
    if (handle == 0xffffffffu)
        local = nullptr;
    else
    {
        auto* slot = &g_EntitySlots_141F33F58[uint16(handle)];
        local = slot->serial == g_LocalPlayer_14172E9CC.parts.serial ? slot->entity : nullptr;
    }
    if (!local)
        return false;

    Engine* engine = g_Engine_14D415040;
    if (engine->methods->UsePlaybackTick(engine))
    {
        const int limit = sub_1405c22a0();
        engine = g_Engine_14D415040;
        if (limit < engine->methods->ReadPlaybackTick(engine))
            goto reached;
    }
    else
    {
        engine = g_Engine_14D415040;
        if (engine->methods->UseRecordedState(engine))
        {
            engine = g_Engine_14D415040;
            RecordedState* state = engine->methods->ReadRecordedState(engine);
            if (!state)
                goto reached;
            return state->tick < state->limit;
        }

        const int count = g_TrackedEntityCount_16447CB30;
        int index = 0;
        TrackedEntity* target = nullptr;
        if (count > 0)
        {
            auto** entities = g_TrackedEntities_16447CB18;
            const int identifier = local->identifier;
            auto** current = entities;
            while (index < count)
            {
                if ((*current)->identifier == identifier)
                {
                    target = entities[index];
                    break;
                }
                ++index;
                ++current;
            }
        }

        if (target)
        {
            engine = g_Engine_14D415040;
            if (void* context = engine->methods->ReadContext(engine))
            {
                engine = g_Engine_14D415040;
                const int position = engine->methods->ReadPosition(engine, context);
                if (position)
                {
                    engine = g_Engine_14D415040;
                    const int rate = engine->methods->ReadRate(engine, context);
                    const int tick = position / rate;
                    if (target->methods->ReadTick(target) < tick)
                        goto reached;
                }
            }
        }
    }
    return false;
reached:
    return true;
}
