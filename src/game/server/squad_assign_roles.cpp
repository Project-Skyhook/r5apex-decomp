#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct ConVar { byte pad[0x68]; float value; };
extern "C" ConVar* g_firstDistance_1423A4DD8;
extern "C" ConVar* g_stepDistance_1423A28F8;

struct Behavior { byte pad[0x158]; u32 flags; };

struct NPC
{
    byte pad[0x5a38];
    u32 flags;
    byte pad2[0x5c28 - 0x5a3c];
    Behavior* behavior;
    byte pad3[0x5de4 - 0x5c30];
    int role;
    float distance;

    u32 InFirstGroup() const { return behavior->flags & 0x400; }
    bool CannotLead() const { return (flags >> 3) & 1; }
    void Assign(int newRole, float dist = 0)
    {
        distance = dist;
        role = newRole;
    }
};

struct EntityInfo
{
    NPC* entity;
    u32 serial;
    byte pad[36];
};
extern "C" EntityInfo g_entities_14241F1A8[];

struct Handle
{
    u32 value;
    NPC* Get() const
    {
        if (value == ~0u)
            return nullptr;
        const EntityInfo& info = g_entities_14241F1A8[u16(value)];
        return info.serial == value >> 16 ? info.entity : nullptr;
    }
};

struct Squad
{
    byte pad[0x10];
    Handle members[16];
    s64 size;
    Handle sorted[16];
    s64 sortedSize;
    byte pad2[0x30];
    float origin[3];
};
extern "C" void SortMembers_140CA4240(Squad*, float*);
}

// @decomp va=0x140ca48c0 size=528 symbol=AssignRoles_140CA48C0 status=cleaned name=AssignRoles subsys=server_and_world
extern "C" DECOMP_NOINLINE void AssignRoles_140CA48C0(Squad* squad, int first, int maxFirst, int second, int maxSecond)
{
    int firstCount = first;
    u32 secondCountBits;
    _addcarry_u32(0, second, 0, &secondCountBits);
    int secondCount = secondCountBits;
    float distance = g_firstDistance_1423A4DD8->value;
    int row = 0;
    for (int i = 0; i < squad->size; ++i)
    {
        NPC* npc = squad->members[i].Get();
        if (!npc || !npc->InFirstGroup())
            continue;
        if (!(firstCount < maxFirst || secondCount < maxSecond))
            break;
        if (npc->role == 1 || npc->role == 2)
            continue;
        if (firstCount < maxFirst && !npc->CannotLead())
        {
            npc->Assign(1);
            ++firstCount;
        }
        else if (secondCount < maxSecond)
        {
            npc->Assign(2);
            ++secondCount;
        }
    }
    SortMembers_140CA4240(squad, squad->origin);
    for (int i = 0; i < squad->sortedSize; ++i)
    {
        NPC* npc = squad->sorted[i].Get();
        if (!npc || npc->InFirstGroup())
            continue;
        if (npc->role == 1 || npc->role == 2)
            continue;
        if (firstCount < maxFirst && !npc->CannotLead())
        {
            npc->Assign(1);
            ++firstCount;
        }
        else if (secondCount < maxSecond)
        {
            npc->Assign(2);
            ++secondCount;
        }
        else
        {
            npc->Assign(3, distance);
            if (++row < 2)
                distance += 50.0f;
            else
            {
                distance += g_stepDistance_1423A28F8->value;
                row = 0;
            }
        }
    }
}
