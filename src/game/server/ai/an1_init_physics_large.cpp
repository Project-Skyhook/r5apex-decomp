// Server AI init NPC physics.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Physics
{
    struct Methods
    {
        void* slots[9];
        void (*EnableCollisions)(Physics*, bool);
        void* pad[25 - 10];
        void (*SetMass)(Physics*, float);
        void* pad2[33 - 26];
        void (*SetContents)(Physics*, int);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[174];
        void (*DestroyPhysics)(NPC*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x230 - 0x5a];
    unsigned flags;
    byte pad3[0x308 - 0x234];
    byte moveType;
    byte pad4[0x3b8 - 0x309];
    Physics* physics;
    byte pad5[0x450 - 0x3c0];
    Vector origin, angles;
    byte pad6[0x162c - 0x468];
    float mass;
    byte pad7[0x63e8 - 0x1630];
    Physics* initialized;
    byte pad8[2];
    bool checkContacts;
};
struct Studio
{
    byte pad[0x150];
    float mass;
};
struct Header
{
    void* pad;
    Studio* model;
};
extern "C" void CalculateAbsPosition_140D00790(NPC*);
extern "C" Physics* CreatePhysics_140F64230(NPC*, Vector*, Vector*);
extern "C" void SetPhysics_140B5D5E0(NPC*, Physics*);
extern "C" Header* GetModel_140B38A40(NPC*);

__forceinline void Update(NPC* npc)
{
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalculateAbsPosition_140D00790(npc);
}
}

// @decomp va=0x140e977d0 symbol=InitNPCPhysics_140E977D0 status=cleaned name=InitNPCPhysics subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void InitNPCPhysics_140E977D0(NPC* npc)
{
    if (npc->moveType == 7)
        return;
    if (npc->physics)
    {
        npc->physics->methods->EnableCollisions(npc->physics, false);
        npc->methods->DestroyPhysics(npc);
    }
    if (npc->index != -1 && !(npc->flags & 1))
    {
        npc->methods->DestroyPhysics(npc);
        Update(npc);
        Vector* origin = &npc->origin;
        Update(npc);
        Physics* obj = CreatePhysics_140F64230(npc, origin, &npc->angles);
        if (obj)
            SetPhysics_140B5D5E0(npc, obj);
    }
    Physics* obj = npc->physics;
    npc->initialized = obj;
    float mass = 0;
    Header* hdr = GetModel_140B38A40(npc);
    if (hdr)
        mass = hdr->model->mass;
    _ReadWriteBarrier();
    npc->mass = mass > 1.0f ? mass : 100.0f;
    if (obj)
    {
        obj->methods->SetContents(obj, 0x2000000);
        obj->methods->SetMass(obj, npc->mass);
        npc->checkContacts = true;
    }
}
