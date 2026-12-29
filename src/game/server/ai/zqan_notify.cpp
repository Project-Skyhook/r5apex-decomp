#include "tier0/platform.h"

namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Node
{
    byte pad[0x84];
    float releaseTime;
};
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;

    FORCEINLINE Node* At(int index)
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (!count)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Navigator { byte pad[0x38]; Network* network; };
struct NPC;
struct Behavior
{
    struct Methods
    {
        void* slots[0x98/8];
        void (*OnDeath)(Behavior*, NPC*);
    }* methods;
};
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte pad234[0x4f0 - 0x234];
    Output onDeath;
    byte padAfter[0x5a08 - 0x4f0 - sizeof(Output)];
    Behavior* current;
    Behavior** behaviors;
    byte pad5A18[0x10];
    int count;
    byte pad5a2c[0x5c28 - 0x5a2c];
    Navigator* navigator;
    byte pad5c30[0x5dd0 - 0x5c30];
    void* squad;
    byte pad5dd8[0x5df4 - 0x5dd8];
    int node;
    byte pad5df8[5];
    bool handled;
};
struct Globals { byte pad[0x10]; float time; };
extern "C" Globals* globals_14D4EC368;
extern "C" void Fire_140D0D140(Output*, Variant, NPC*, NPC*, float);
extern "C" void Stop_140EDD280(NPC*);
extern "C" void AI_ReleaseSlot_140EC8D90(NPC*, float);
extern "C" void LeaveSquad_140CA3DE0(void*, NPC*, bool);
}

// @decomp va=0x140eddec0 symbol=NotifyDeath_140EDDEC0 status=cleaned name=NotifyDeath subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NotifyDeath_140EDDEC0(NPC* self, NPC* attacker)
{
    if (self->current)
        self->current = nullptr;
    for (int i = 0; i < self->count; ++i)
    {
        Behavior* behavior = self->behaviors[i];
        behavior->methods->OnDeath(behavior, attacker);
    }
    if (self->handled)
        return;
    self->handled = true;
    int index = self->node;
    if (index != -1)
    {
        self->navigator->network->At(index)->releaseTime = globals_14D4EC368->time;
        self->node = -1;
    }
    if (!(u8(self->flags >> 3) & 1))
    {
        Variant value;
        Fire_140D0D140(&self->onDeath, value, attacker, self, 0.0f);
    }
    Stop_140EDD280(self);
    if (self->squad)
    {
        AI_ReleaseSlot_140EC8D90(self, 0.0f);
        LeaveSquad_140CA3DE0(self->squad, self, true);
        self->squad = nullptr;
    }
}
