// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerTrain
{
struct Globals
{
    u8 pad[0x10];
    float time;
    u8 gap[0x64];
    struct Flags { u8 pad[0x40]; short bits[32768]; }* flags;
};
struct Mover;
struct Entry { Mover* entity; u32 serial; u8 pad[0x24]; };
struct TrainNode { void* methods; u32 handle; };
extern "C" Entry g_entities_14241F1A8[];
extern "C" Globals* g_globals_14D4EC368;
extern "C" bool g_override_169582EEC;
extern "C" float g_time_169582EE8;
extern "C" float g_scriptTime_14D4ED1E8;
extern "C" float TrainSpeed_140C24EB0(Mover*);
extern "C" const char* GetDebugName_140B61E30(Mover*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void GetTrainPosition_140C26F50(Mover*, float, Mover*, TrainNode**, float*);

struct Mover
{
    u8 pad[0x58];
    short index;
    u8 gap[0x1482];
    int moveMode;
    u8 gap2[0x48];
    float stopTime;
    float startDistance;
    u32 currentNode;
    u32 stopNode;
    float initialSpeed;
    float goalSpeed;
    float acceleration;
    u32 lastNode;
    float lastDistance;
    float lastSpeed;
    u32 followMover;

    static FORCEINLINE void Mark(Globals* globals, short slot)
    {
        if (slot != -1)
            _InterlockedOr16(&globals->flags->bits[slot], 0x200);
    }
    FORCEINLINE void Changed()
    {
        Mark(g_globals_14D4EC368, index);
    }
    FORCEINLINE int FollowIndex()
    {
        if (followMover == 0xffffffff)
            return 0xffff;
        return int(followMover & 0xffff);
    }
    FORCEINLINE Mover* Followed()
    {
        if (followMover == 0xffffffff)
            return nullptr;
        const Entry& entry = g_entities_14241F1A8[FollowIndex()];
        if (entry.serial != (followMover >> 16))
            return nullptr;
        return entry.entity;
    }
};
static_assert(offsetof(Mover, followMover) == 0x1550, "train layout");
}
using namespace ServerTrain;

static FORCEINLINE float LastSpeed(Mover* other)
{
    if (other->moveMode == 4)
        return TrainSpeed_140C24EB0(other);
    if (other->moveMode)
    {
        Error_1408DDB70("Mover %s is not stopped or moving to a train node\n", GetDebugName_140B61E30(other));
        return 0.0f;
    }
    return other->lastSpeed;
}

// @decomp va=0x140c27a60 symbol=StopFollowingTrain_140C27A60 status=cleaned name=StopFollowingTrain subsys=server_and_world
extern "C" DECOMP_NOINLINE void StopFollowingTrain_140C27A60(Mover* __restrict self)
{
    float now = g_override_169582EEC ? g_time_169582EE8 :
        (g_scriptTime_14D4ED1E8 != 0.0f ? g_scriptTime_14D4ED1E8 : g_globals_14D4EC368->time);
    TrainNode* node = nullptr;
    float distance = 0;
    Mover* other = self->Followed();
    float speed = 0.0f;
    if (other)
    {
        speed = LastSpeed(other);
        GetTrainPosition_140C26F50(self, now, other, &node, &distance);
    }

    self->Changed();
    self->lastNode = node ? node->handle : 0xffffffff;
    _WriteBarrier();
    self->Changed();
    self->lastDistance = distance;
    _WriteBarrier();
    self->Changed();
    self->lastSpeed = speed;
    _WriteBarrier();
    self->Changed();
    self->stopTime = now;
    _WriteBarrier();
    self->Changed();
    self->goalSpeed = 0;
    _WriteBarrier();
    self->Changed();
    self->currentNode = 0xffffffff;
}
