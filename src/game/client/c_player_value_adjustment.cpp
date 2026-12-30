#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Player
{
    byte pad[0x2240];
    void* settings;
    byte reserved[0x407c-0x2248];
    float current;
};
struct Entity
{
    struct Methods
    {
        void* pad[0x550/8];
        Player* (*ToPlayer)(Entity*);
    }* methods;
};
extern "C" void Adjust_1408723C0(float, float, float, float, float, void*, float*, float*);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1408742f0 symbol=AdjustPlayerValue_1408742F0 status=cleaned name=AdjustPlayerValue subsys=client_entities
extern "C" float AdjustPlayerValue_1408742F0(Entity* entity, float a, float b, float c, volatile float d)
{
    Player* player = entity ? entity->methods->ToPlayer(entity) : nullptr;
    if (!player)
    {
        Warning_1408DDB70("First argument was not a player\n");
        return b;
    }
    void* settings = player->settings;
    float output;
    float next;
    Adjust_1408723C0(a, b, player->current, c, d, settings, &output, &next);
    player->current = next;
    return output;
}
