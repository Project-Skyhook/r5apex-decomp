// Animation: formats and initializes a string record entry.
#include "decomp_types.h"
#include <new>

struct AnimStringRecord_7CB980
{
    int id;
    char path[265];
    char name[256];
    int index;
    char value[256];
    int flags;
    int count;

    AnimStringRecord_7CB980()
        : id(0), path(""), name(""), index(0), value(""), flags(0), count(0)
    {
    }
};

// @decomp va=0x1407cb980 symbol=Anim_InitStringRecord_7CB980 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE AnimStringRecord_7CB980* Anim_InitStringRecord_7CB980(AnimStringRecord_7CB980* record)
{
    return new (record) AnimStringRecord_7CB980;
}
