// Server: validates an entity and checks its pass-through direction.
#include "tier0/platform.h"
namespace {
struct Vector { float x,y,z; };
struct TraceParams
{
    u8 pad0[0x10];
    Vector start;
    float pad1;
    Vector end;
    u8 pad2[0x34];
    void* ent;
    u8 pad3[0x110];
};
extern "C" bool Check_140BCB8C0(void*);
extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140c4cbf0 symbol=CheckPassThrough_140C4CBF0 status=cleaned name=CheckPassThrough subsys=server_and_world
extern "C" bool CheckPassThrough_140C4CBF0(void *ent, const Vector *end, const Vector *start)
{
    if (!ent)
    {
        Error_1408DDB70("Must have a valid entity to check pass through direction\n");
        return false;
    }
    TraceParams p;
    p.end.x = end->x;
    p.end.y = end->y;
    p.end.z = end->z;
    p.start.x = start->x;
    p.start.y = start->y;
    p.start.z = start->z;
    p.pad1 = 0.0f;
    p.ent = ent;
    return Check_140BCB8C0(&p);
}
