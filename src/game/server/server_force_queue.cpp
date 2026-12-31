#include "game/server/entity_handle_cast.h"
#include "tier0/pointer_bits.h"
#include "game/shared/physics_body_link.h"
#include "server_physics_body.h"
#include <intrin.h>
#include "tier1/utlvector.h"

using namespace ServerPhysics;

static DECOMP_NOINLINE void Unlink_140AA66A0(u8* self)
{
    UnlinkPhysicsBody(self);
}

namespace
{
static FORCEINLINE Entity* Resolve(u32 handle)
{
    unsigned copiedHandle;
    _addcarry_u32(0, handle, 0, &copiedHandle);
    if (copiedHandle == ~0u)
        return nullptr;
    const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(copiedHandle)];
    return entry.serial == (copiedHandle >> 16) ? reinterpret_cast<Entity*>(entry.entity) : nullptr;
}

struct ForceCommand
{
    u32 handle;
    Vector force;
    int offset;
    Vector position;
};
extern "C" bool Server_TryWakeBody_140F630E0(Body*, bool);
extern "C" CUtlVector<ForceCommand> g_ForceQueue_165DB1CE0;
extern "C" void dBodyAddForceAtPos_140AA6450(Body*, float, float, float, float, float, float);
}

static FORCEINLINE void ApplyCommand(ForceCommand* cmd, Environment* env)
{
    Entity* entity = Resolve(cmd->handle);
    if (!entity || !entity->physics)
        return;
    PhysicsObject* self = entity->physics;
    Body* body = self->body;
    World* world = body->world;
    if (world != env->world)
    {
        if (Resolve(body->link->entity->parent))
            return;
        Phys_StepBody_140F6E6D0(body);
    }
    else if (!(body->flags & 4))
    {
        ++world->lock;
        Unlink_140AA66A0(reinterpret_cast<u8*>(body));
        --body->world->lock;
    }
    if (!cmd->offset)
    {
        float z = cmd->force.z;
        float y = cmd->force.y;
        float x = body->force.x;
        _ReadBarrier();
        x += cmd->force.x;
        y += body->force.y;
        z += body->force.z;
        body->force.x = x;
        body->force.y = y;
        body->force.z = z;
        _ReadWriteBarrier();
        body->weight = 1.0f;
    }
    else
    {
        dBodyAddForceAtPos_140AA6450(body, cmd->force.x, cmd->force.y, cmd->force.z,
                                    cmd->position.x, cmd->position.y, cmd->position.z);
    }
}

// @decomp va=0x140f61830 symbol=Server_FlushForces_140F61830 status=cleaned name=Server_FlushForces subsys=particles
extern "C" DECOMP_NOINLINE void Server_FlushForces_140F61830()
{
    size_t count = g_ForceQueue_165DB1CE0.Count();
    size_t i = 0;
    if (count)
    {
        Environment* env = g_PhysEnv_14172C018;
        do
        {
            ApplyCommand(&g_ForceQueue_165DB1CE0[static_cast<int>(i)], PointerOps::ThroughCarry(env));
        } while (++i < count);
    }

    g_ForceQueue_165DB1CE0.RemoveAll();
    auto& memory = g_ForceQueue_165DB1CE0.m_Memory;
    if (memory.m_nGrowSize >= 0)
    {
        ForceCommand* data = memory.m_pMemory;
        if (data)
        {
            MemAlloc_Get()->FreeImpl(data);
            memory.m_pMemory = nullptr;
        }
        memory.m_nAllocationCount = 0;
    }
}

// @decomp va=0x140f63700 size=263 status=cleaned symbol=Server_ApplyForce_140F63700 name=Server_ApplyForce subsys=particles
extern "C" DECOMP_NOINLINE void Server_ApplyForce_140F63700(ForceCommand* cmd)
{
    Entity* entity = ServerHandles::ResolveEntity<Entity>(cmd->handle);
    if (!entity || !entity->physics)
        return;
    Body* body = entity->physics->body;
    if (!Server_TryWakeBody_140F630E0(body, true))
        return;
    if (!cmd->offset)
    {
        float z = cmd->force.z;
        float y = cmd->force.y;
        float x = cmd->force.x;
        _ReadBarrier();
        x += body->force.x;
        y += body->force.y;
        z += body->force.z;
        body->weight = 1.0f;
        body->force.x = x;
        body->force.y = y;
        body->force.z = z;
    }
    else
    {
        dBodyAddForceAtPos_140AA6450(body, cmd->force.x, cmd->force.y, cmd->force.z,
                                    cmd->position.x, cmd->position.y, cmd->position.z);
    }
}
