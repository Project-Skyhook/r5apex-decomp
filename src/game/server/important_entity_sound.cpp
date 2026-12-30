// @decomp-flags /d2SSAOptimizer-
// @decomp-remove-flag /fp:fast
#include "game/server/entity_handle_cast.h"
#include <intrin.h>

namespace ImportantSound
{
struct Entity
{
    void* methods;
    char pad[0x50];
    short index;
    char flags[0x5e2];
    bool active;
    char extra[0x4d3];
};
struct Sound : Entity
{
    int id;
    unsigned source;
    float start;
    int state;
    void* data;
    void* next;
    unsigned owner;
    bool loop;
};
struct Player : Entity
{
    char reserved[0x5fd8];
    int ids[4];
    float starts[4];
};
struct List { Sound** items; char pad[16]; int count; };
extern "C" byte* globals_14D4EC368;
extern "C" List sounds_165C56970;
extern "C" void Remove_140CF7B80(Entity*);

static FORCEINLINE void Dirty(Entity* self)
{
    short i = self->index;
    if (i != -1)
    {
        byte* data = *reinterpret_cast<byte**>(globals_14D4EC368 + 0x78);
        _InterlockedOr16(reinterpret_cast<short*>(data + 0x40) + i, 0x200);
    }
}

static FORCEINLINE void ClearHandle(Sound* self, unsigned& handle)
{
    if (ServerHandles::ResolveEntity<Player>(handle))
    {
        Dirty(self);
        handle = ~0u;
    }
}
}
using namespace ImportantSound;

// @decomp va=0x140e0b010 size=364 symbol=RemoveImportantOnEntSound_140E0B010 status=cleaned name=CImportantOnEntSound::vfunc_134 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveImportantOnEntSound_140E0B010(Sound* self)
{
    Remove_140CF7B80(self);
    if (Player* player = ServerHandles::ResolveEntity<Player>(self->owner))
    {
        for (int i = 0; i < 4; ++i)
        {
            if (player->ids[i] == self->id && player->starts[i] == self->start)
            {
                Dirty(player);
                player->ids[i] = 0;
                break;
            }
        }
        ClearHandle(self, self->owner);
    }

    for (int i = 0; i < sounds_165C56970.count; ++i)
    {
        if (sounds_165C56970.items[i] == self)
        {
            if (i != -1 && sounds_165C56970.count > 0)
            {
                int last = sounds_165C56970.count - 1;
                if (i != last)
                    sounds_165C56970.items[i] = sounds_165C56970.items[last];
                --sounds_165C56970.count;
            }
            break;
        }
    }
}
