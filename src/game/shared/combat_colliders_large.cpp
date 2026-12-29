// Initializes the symmetric 11x11 physics collider dispatch table.
#include "tier0/platform.h"
#include <string.h>

namespace
{
using Collider = int (*)(void*, void*, int, void*, int);
struct Entry
{
    Collider collide;
    unsigned short reverse;
    unsigned short maxContacts;
};

extern "C" int g_CollidersReady_14D4E6D2C;
extern "C" Entry g_Colliders_1693F3A80[11][11];
extern "C" int Collide_140A81BD0(void*, void*, int, void*, int);
extern "C" int Collide_140A81C00(void*, void*, int, void*, int);
extern "C" int Collide_140A82050(void*, void*, int, void*, int);
extern "C" int Collide_140A82150(void*, void*, int, void*, int);
extern "C" int Collide_140A82220(void*, void*, int, void*, int);
extern "C" int Collide_140A82AC0(void*, void*, int, void*, int);
extern "C" int Collide_140A82BC0(void*, void*, int, void*, int);
extern "C" int Collide_140A837A0(void*, void*, int, void*, int);
extern "C" int Collide_140A83C80(void*, void*, int, void*, int);
extern "C" int Collide_140A92580(void*, void*, int, void*, int);
extern "C" int Collide_140A97460(void*, void*, int, void*, int);
extern "C" int Collide_140A921A0(void*, void*, int, void*, int);
extern "C" int Collide_140A9A680(void*, void*, int, void*, int);
extern "C" int Collide_140A92F80(void*, void*, int, void*, int);
extern "C" int Collide_140A90920(void*, void*, int, void*, int);
extern "C" int Collide_140A90A50(void*, void*, int, void*, int);
extern "C" int Collide_140A907C0(void*, void*, int, void*, int);
extern "C" int Collide_140A90C30(void*, void*, int, void*, int);
extern "C" int Collide_140A90E60(void*, void*, int, void*, int);
extern "C" int Collide_140A91080(void*, void*, int, void*, int);

static FORCEINLINE void Register(int a, int b, Collider collide, unsigned short maxContacts)
{
    Entry& forward = g_Colliders_1693F3A80[a][b];
    if (!forward.collide)
    {
        forward.collide = collide;
        forward.reverse = 0;
        forward.maxContacts = maxContacts;
    }

    Entry& backward = g_Colliders_1693F3A80[b][a];
    if (!backward.collide)
    {
        backward.collide = collide;
        backward.reverse = 1;
        backward.maxContacts = maxContacts;
    }
}
}

// @decomp va=0x140a809d0 symbol=InitColliders_140A809D0 status=cleaned name=InitColliders_140A809D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitColliders_140A809D0()
{
    if (g_CollidersReady_14D4E6D2C)
        return;

    g_CollidersReady_14D4E6D2C = 1;
    memset(g_Colliders_1693F3A80, 0, sizeof(g_Colliders_1693F3A80));
    Register(0, 0, Collide_140A81BD0, 1);
    Register(0, 1, Collide_140A81C00, 1);
    Register(0, 5, Collide_140A82050, 1);
    Register(1, 1, Collide_140A82150, 5);
    Register(1, 5, Collide_140A82220, 3);
    Register(2, 0, Collide_140A82AC0, 1);
    Register(2, 1, Collide_140A82BC0, 2);
    Register(2, 2, Collide_140A837A0, 2);
    Register(2, 5, Collide_140A83C80, 2);
    Register(3, 5, Collide_140A92580, 3);
    Register(3, 1, Collide_140A97460, 9);
    Register(3, 0, Collide_140A921A0, 1);
    Register(3, 3, Collide_140A9A680, 5);
    Register(3, 2, Collide_140A92F80, 2);
    Register(4, 5, Collide_140A90920, 5);
    Register(4, 1, Collide_140A90A50, 5);
    Register(4, 0, Collide_140A907C0, 1);
    Register(4, 3, Collide_140A90C30, 5);
    Register(4, 2, Collide_140A90E60, 2);
    Register(4, 4, Collide_140A91080, 5);
}
