#include "tier0/platform.h"

namespace
{
#pragma pack(push, 4)
struct Group
{
    void* owner;
    bool active;
    u64 values[3];
    int reserved;
    int count;
    byte pad[12];

    FORCEINLINE void Reset(void* parent)
    {
        active = false;
        values[2] = 0;
        values[1] = 0;
        values[0] = 0;
        owner = parent;
    }
};
#pragma pack(pop)
static_assert(sizeof(Group) == 0x38, "Group stride");

struct ClientGroups
{
    void* table;
    void* owner;
    int mode;
    byte pad[12];
    bool enabled;
    byte reserved[7];
    Group groups[7];
};
}

// @decomp va=0x140898c70 symbol=InitClientGroups_140898C70 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void InitClientGroups_140898C70(ClientGroups* self, void* owner, int mode)
{
    self->owner = owner;
    self->groups[6].count = 0;
    self->mode = mode;
    self->enabled = true;
    for (int i = 0; i < 7; ++i)
        self->groups[i].Reset(owner);
}
