#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace PhysicsBody
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
};
struct Mass
{
    float mass, reserved[3], center[4], inertia[12];
};
struct Body;
struct World
{
    Body* first;
    void* joint;
    int count;
    byte pad[44];
    int active;
};
struct Body
{
    World* world;
    Body* next;
    Body** previous;
    void* user;
    int tag;
    void* joints;
    int enabled;
    float scale;
    void* geometry;
    int flags;
    void* data;
    byte pad[16];
    float rotation[12];
    float position[4], center[4];
    byte reserve[16];
    void* shape;
    float invMass;
    void* owner;
    int state;
    void* attachment;
    int mode, idle;
    float factor;
    byte gap[12];
    Mass mass;
    float inverse[12], orientation[4];
    byte gap2[32];
    float velocity[8];
    float forces[20];
    float torque[8];
    float angularLimit, speedLimit;
    u64 sleep;
    void* source;
    float threshold;
    u64 frame, ticks;
    void* reserved;
    u64 contact;
    int count;
    byte pad2[4];
    byte history[224];
    void* link;
};
static_assert(sizeof(Body) == 0x370 && offsetof(Body,mass) == 0x100, "Body layout");
static FORCEINLINE void Link(Body* body, Body** head)
{
    body->next = (*PointerOps::ThroughSimd(head));
    body->previous = &(*head);
    if ((*head))
        (*head)->previous = &body->next;
    (*head) = body;
}
struct Config
{
    byte reserved[104];
    float value;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" Config* Threshold_142347308;
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" bool CheckMass_140F782F0(const Mass*);
}
using namespace PhysicsBody;

// @decomp va=0x140aa5bb0 symbol=CreatePhysicsBody status=cleaned name=sub_140aa5bb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Body* CreatePhysicsBody(World* world)
{
    if (world->active >= 600)
        return nullptr;
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    auto* body = static_cast<Body*>(Memory_14D40B538->Alloc(sizeof(Body)));
    body->next = nullptr;
    body->world = world;
    body->previous = nullptr;
    body->user = nullptr;
    body->tag = 0;
    body->data = nullptr;
    body->attachment = nullptr;
    body->geometry = nullptr;
    body->link = nullptr;
    body->flags = 4;
    body->state = 0;
    body->owner = nullptr;

    Mass& m = body->mass;
    memset(m.center, 0, sizeof(m.center));
    memset(m.inertia, 0, sizeof(m.inertia));
    m.mass = 1.f;
    m.center[0] = 0;
    m.center[1] = 0;
    m.center[2] = 0;
    m.inertia[0] = 1.f;
    m.inertia[5] = 1.f;
    m.inertia[10] = 1.f;
    m.inertia[1] = 0;
    m.inertia[6] = 0;
    m.inertia[2] = 0;
    m.inertia[4] = 0;
    m.inertia[8] = 0;
    m.inertia[9] = 0;
    CheckMass_140F782F0(&m);

    memset(body->inverse, 0, sizeof(body->inverse));
    body->inverse[0] = 1.f;
    body->inverse[5] = 1.f;
    body->inverse[10] = 1.f;
    body->invMass = 1.f;
    memset(body->position, 0, sizeof(body->position));
    memset(body->orientation, 0, sizeof(body->orientation));
    body->orientation[0] = 1.f;
    for (int i = 0; i < 12; ++i)
        body->rotation[i] = i % 5 == 0 ? 1.f : 0.f;
    memset(body->velocity, 0, sizeof(body->velocity));
    memset(body->torque, 0, sizeof(body->torque));
    memset(body->forces, 0, 16 * sizeof(float));
    _ReadWriteBarrier();
    memset(body->forces + 16, 0, 4 * sizeof(float));
    memset(body->center, 0, sizeof(body->center));
    body->idle = 0;
    body->angularLimit = 15.707964f;
    _ReadWriteBarrier();
    body->speedLimit = 4000.f;
    body->enabled = 1;
    body->source = nullptr;
    body->frame = 0;
    body->ticks = 0;
    body->scale = 1.f;
    body->sleep = 0;
    body->factor = 1.f;
    body->threshold = Threshold_142347308->value;
    body->mode = 0;
    body->joints = nullptr;
    body->shape = nullptr;
    body->contact = 0;
    body->count = 0;
    Clear_14119FFD0(body->history, 0, sizeof(body->history));
    Link(body, &world->first);
    ++world->count;
    return body;
}
