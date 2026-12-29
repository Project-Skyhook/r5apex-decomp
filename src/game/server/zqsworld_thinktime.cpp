// @decomp-ltcg
// @decomp-flags /fp:precise
// Schedule the next think from the nearest active player and the entity radius.
#include "tier0/platform.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>

namespace ThinkTime
{
struct Vector { float x, y, z; };
struct Entity
{
    void** methods;
    byte pad[0xd8 - 8];
    unsigned short localFlags;
    byte gap[0xf4 - 0xda];
    int mode;
    byte gap2[0x230 - 0xf8];
    unsigned transformFlags;
    unsigned queueFlags;
    byte gap3[0x450 - 0x238];
    Vector origin;
    byte gap4[0xad0 - 0x45c];
    float radius;
};
struct Player
{
    byte pad[0x6300];
    int state;
};
struct Slots { byte pad[0x3c040]; Player* players[0x4000]; };
struct Globals
{
    byte pad[0x10];
    float time;
    byte gap[0x34 - 0x14];
    int maxPlayers;
    byte gap2[0x78 - 0x38];
    Slots* slots;
};
struct Setting { byte pad[0x68]; float value; };

extern "C" Globals* globals_14D4EC368;
extern "C" Setting* nearDistance_14241D088;
extern "C" Setting* mediumDistance_14241CDC8;
extern "C" Setting* farDistance_14241D4D8;
extern "C" Setting* distanceBias_14241D808;
extern "C" Setting* speed_1423CAFC8;
extern "C" Setting* intervalBias_1423DB598;
extern "C" void EnableThink_140D641B0(Entity*);
extern "C" void DisableThink_140D64230(Entity*);
extern "C" float Radius_140D642B0(Entity*);
extern "C" void UpdateTransform_140D00790(Entity*);
extern "C" Vector* GetPlayerPosition_140BE1970(Player*, Vector*, bool);

static FORCEINLINE float Min(float left, float right)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(left), _mm_set_ss(right)));
}
}
using namespace ThinkTime;

// @decomp va=0x140d64490 symbol=NextThinkTime_140D64490 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE float NextThinkTime_140D64490(Entity* entity)
{
    float threshold;
    switch (entity->mode)
    {
    case 1: threshold = nearDistance_14241D088->value; break;
    case 2: threshold = mediumDistance_14241CDC8->value; break;
    case 3: threshold = farDistance_14241D4D8->value; break;
    default: threshold = 0.0f; break;
    }
    // Keep the networked field address available for the change notification.
    u64 flagsAddress;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(&entity->queueFlags), &flagsAddress);
    auto* flagsPointer = reinterpret_cast<unsigned*>(flagsAddress);
    unsigned& flags = *flagsPointer;
    bool enabled = (static_cast<byte>(flags >> 27) & 1) != 0;
    if (!enabled)
        threshold += distanceBias_14241D808->value;
    float closest = FLT_MAX;
    Globals* globals = globals_14D4EC368;
    int limit = globals->maxPlayers;
    int index = 1;
    if (limit >= index)
    {
        do
        {
            // Retain the slot lookup bounds check separately from the loop bound.
            unsigned checkedLimit;
            _addcarry_u32(0, 0, static_cast<unsigned>(limit), &checkedLimit);
            if (index > 0 && index <= static_cast<int>(checkedLimit) && short(index) != -1)
            {
                Player* player = globals->slots->players[short(index)];
                if (player && player->state != 2)
                {
                    Vector position;
                    GetPlayerPosition_140BE1970(player, &position, true);
                    if (static_cast<byte>(entity->transformFlags >> 11) & 1)
                        UpdateTransform_140D00790(entity);
                    float x = entity->origin.x - position.x;
                    float y = entity->origin.y - position.y;
                    globals = globals_14D4EC368;
                    closest = Min(closest, y * y + x * x);
                }
            }
            limit = globals->maxPlayers;
            ++index;
        } while (index <= limit);
    }
    float radius = (entity->localFlags & 0x80) ? entity->radius : Radius_140D642B0(entity);
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(closest))) - radius;
    float speed = speed_1423CAFC8->value;
    float interval = float(fabs(double(distance - threshold))) / speed + intervalBias_1423DB598->value;
    if (enabled)
        interval = Min(interval, (distance - 16.0f) / speed);
    if (distance > threshold)
        EnableThink_140D641B0(entity);
    else
        DisableThink_140D64230(entity);
    unsigned filtered = flags & ~(1u << 28);
    if (flags != filtered)
    {
        auto* owner = reinterpret_cast<Entity*>(flagsAddress - offsetof(Entity, queueFlags));
        const auto notify = reinterpret_cast<void (*)(Entity*, unsigned*)>(owner->methods[0x6f8 / 8]);
        notify(owner, &flags);
        flags = filtered;
    }
    return globals_14D4EC368->time + interval;
}




