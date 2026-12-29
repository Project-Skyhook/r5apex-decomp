// Server AI check push force.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Object
{
    struct Methods
    {
        void* slots[26];
        float (*GetMass)(Object*);
    }* methods;
};
struct Settings
{
    byte pad[0xa06];
    bool allowPush;
    byte pad2[0x1e10 - 0xa07];
};
struct Navigator
{
    byte pad[24];
    int type;
};
struct Schedule
{
    int id;
};
struct NPC
{
    struct Methods
    {
        void* slots[85];
        bool (*IsMoving)(NPC*);
    }* methods;
    byte pad[0x3b8 - 8];
    Object* physics;
    byte pad2[0x5980 - 0x3c0];
    Schedule* schedule;
    byte pad3[0x5b40 - 0x5988];
    int settings;
    byte pad4[0x5bfc - 0x5b44];
    unsigned flags;
    byte pad5[0x5c28 - 0x5c00];
    Navigator* navigator;
    byte pad6[0x5d80 - 0x5c30];
    bool moving;
};
struct ConVar
{
    byte pad[0x68];
    float value;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" ConVar* g_Force_1423A2088;
extern "C" int SelectSequence_140CC53A0(NPC*, int);
extern "C" bool HasSequenceFlag_140B4C790(NPC*, int, int);
}

// @decomp va=0x140e86110 symbol=CheckPushForce_140E86110 status=cleaned name=CheckPushForce subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckPushForce_140E86110(NPC* npc, const Vector* force)
{
    if (g_Settings_165E4B850[npc->settings].allowPush && npc->methods->IsMoving(npc)
        && npc->navigator->type == 5)
        return true;
    if (npc->flags & 0x400)
        return true;
    if (npc->schedule && npc->schedule->id == 65 && npc->moving)
        return true;
    float mass = npc->physics ? npc->physics->methods->GetMass(npc->physics) : 1.0f;
    float limit = mass * g_Force_1423A2088->value;
    if (force->x * force->x + force->y * force->y + force->z * force->z > limit * limit)
        return true;
    int sequence = SelectSequence_140CC53A0(npc, 147);
    if (sequence == -1 || !HasSequenceFlag_140B4C790(npc, sequence, 64))
        return true;
    return false;
}
