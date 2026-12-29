// Server AI behavior initialization helper.
#include "tier0/platform.h"

namespace AIBehaviorState
{
struct Vector
{
    float x, y, z;

    FORCEINLINE void Copy(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
extern Vector zero_167215060;
struct NPC;
struct Behavior
{
    const char* volatile table;
    NPC* npc;
    const char* volatile secondary;
    u64 state;
    byte reserved[16];
    byte buffer[90];
    Vector origin;
    float duration;
    int count;
    int reserved2;
    Vector velocity;
    byte gap[12];
    bool active;
    float lower, upper;
    byte gap2[16];
    u64 fields[3];
    int size;
    u64 extra;
};
extern const char base_141596EA8[];
extern const char table_141522118[];
extern const char secondary_14151B460[];
extern void* Clear_14119FFD0(void*, int, size_t);
}
using namespace AIBehaviorState;

// @decomp va=0x140f03430 symbol=AI_InitBehavior_140F03430 status=cleaned name=AI_InitBehavior subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Behavior* AI_InitBehavior_140F03430(Behavior* self, NPC* npc)
{
    self->npc = npc;
    self->secondary = base_141596EA8;
    self->state = 0;
    self->table = table_141522118;
    self->secondary = secondary_14151B460;
    self->fields[0] = 0;
    self->fields[1] = 0;
    self->fields[2] = 0;
    self->size = 0;
    self->duration = 0;
    self->origin.Copy(zero_167215060);
    self->count = 0;
    self->velocity.Copy(zero_167215060);
    self->extra = 0;
    self->active = false;
    self->lower = 1;
    self->upper = 1;
    Clear_14119FFD0(self->buffer, 0, sizeof(self->buffer));
    return self;
}

