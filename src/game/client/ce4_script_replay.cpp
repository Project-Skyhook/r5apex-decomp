#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Script_IsInReplay.
// ---------------------------------------------------------------------------

namespace
{
struct EngineClient
{
    struct Methods
    {
        void* prefix[253];
        bool (*IsPlayingDemo)(EngineClient*);
        void* reserved;
        bool (*IsPaused)(EngineClient*);
    }* methods;
};

struct Player;
struct EntitySlot
{
    Player* entity;
    unsigned serial;
    byte reserved[20];
};

union Handle
{
    int value;
    struct
    {
        unsigned short index;
        unsigned short serial;
    } parts;
};

extern "C" EngineClient* volatile g_EngineClient_14D415040;
extern "C" volatile Handle g_LocalPlayerHandle_14172E9CC;
extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];
extern "C" unsigned char LocalPlayer_IsInReplay_14066CE30(Player*);
}

// @decomp va=0x140772630 symbol=Script_IsInReplay_140772630 status=cleaned name=Script_IsInReplay subsys=client_entities
extern "C" DECOMP_NOINLINE bool Script_IsInReplay_140772630()
{
    EngineClient* engine = g_EngineClient_14D415040;
    if (engine->methods->IsPlayingDemo(engine))
    {
        engine = g_EngineClient_14D415040;
        if (!engine->methods->IsPaused(engine))
        {
            const int handle = g_LocalPlayerHandle_14172E9CC.value;
            if (handle == -1)
                return false;
            const EntitySlot& slot = g_ClientEntitySlots_141F33F58[static_cast<unsigned short>(handle)];
            if (slot.serial == g_LocalPlayerHandle_14172E9CC.parts.serial)
            {
                Player* player = slot.entity;
                if (player)
                    return LocalPlayer_IsInReplay_14066CE30(player) != 0;
            }
        }
    }
    return false;
}

