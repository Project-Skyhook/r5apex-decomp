// Server AI contact timestamp query helper.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace AIContactTime
{
struct Entity;
struct Contact { byte pad[0x30]; float time; };
struct Node { byte pad[0x10]; Contact* contact; };
struct Tree { void* allocator; Node* nodes; };
struct Memory { byte pad[0x18]; Tree tree; };
extern byte Find_140F35900(Tree*, Entity* const&);
}
using namespace AIContactTime;

// @decomp va=0x140f031b0 symbol=AI_GetContactTime_140F031B0 status=cleaned name=AI_GetContactTime subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_GetContactTime_140F031B0(Memory* self, Entity* target, float* result)
{
    auto key = target == reinterpret_cast<Entity*>(1) ? nullptr : target;
    byte index = Find_140F35900(&self->tree, key);
    if (index == 0xff)
    {
        key = nullptr;
        index = Find_140F35900(&self->tree, key);
    }
    if (index == 0xff)
        return false;
    auto contact = self->tree.nodes[index].contact;
    if (!contact || double(contact->time) == -3.4028234663852886e+38)
        return false;
    *result = contact->time;
    return true;
}
