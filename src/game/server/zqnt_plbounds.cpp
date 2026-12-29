#include <intrin.h>
namespace PlayerBounds
{
struct Vector { float x, y, z; };
struct Bounds { Vector mins, maxs; };
struct Player
{
    char pad[0x230];
    unsigned eflags, flags;
    char gap[0x450 - 0x238];
    Vector origin;
    char gap2[0x5f08 - 0x45c];
    char* data;
    char gap3[0x6280 - 0x5f10];
    int mode;
    char gap4[0x65fc - 0x6284];
    Bounds standing, crouching;
};
struct Query
{
    void* methods;
    Player* player;
    Vector origin;
    float range;
};
struct Box { __m128 mins[3], maxs[3]; };
extern unsigned g_Base_1423864AC, g_Mins_142387D60, g_Maxs_142387E38;
extern char g_QueryMethods_14153EF00, g_World_14C01BB10;
extern void Update_140CD7F10(Player*);
extern void CalcPosition_140D00790(Player*);
extern void Enumerate_1402F0FD0(void*, int, const Box*, bool, Query*);
inline const Vector& Mins(Player* p)
{
    if (p->mode != 0 && p->mode != 5)
        return *reinterpret_cast<Vector*>(p->data + g_Base_1423864AC + g_Mins_142387D60);
    if (static_cast<unsigned char>(p->flags >> 1) & 1)
        return p->crouching.mins;
    return p->standing.mins;
}
inline const Vector& Maxs(Player* p)
{
    if (p->mode != 0 && p->mode != 5)
        return *reinterpret_cast<Vector*>(p->data + g_Base_1423864AC + g_Maxs_142387E38);
    if (static_cast<unsigned char>(p->flags >> 1) & 1)
        return p->crouching.maxs;
    return p->standing.maxs;
}
}
using namespace PlayerBounds;

// @decomp va=0x140dd5070 symbol=QueryPlayerBounds status=cleaned name=CPlayer::vfunc_384 subsys=server_and_world
extern "C" void QueryPlayerBounds(Player* self)
{
    Update_140CD7F10(self);
    if (static_cast<unsigned char>(self->eflags >> 11) & 1)
        CalcPosition_140D00790(self);
    Query query = { &g_QueryMethods_14153EF00, self, self->origin, 3000.0f };
    const Vector& lo = Mins(self);
    Vector mins = { self->origin.x + lo.x, self->origin.y + lo.y, self->origin.z + lo.z };
    const Vector& hi = Maxs(self);
    Vector maxs = { self->origin.x + hi.x, self->origin.y + hi.y, self->origin.z + hi.z };
    int mask = _mm_cvtsi128_si32(_mm_cvtsi32_si128(1));
    Box box = {
        { _mm_set1_ps(mins.x), _mm_set1_ps(mins.y), _mm_set1_ps(mins.z) },
        { _mm_set1_ps(maxs.x), _mm_set1_ps(maxs.y), _mm_set1_ps(maxs.z) }
    };

    Enumerate_1402F0FD0(&g_World_14C01BB10, mask, &box, false, &query);
}
