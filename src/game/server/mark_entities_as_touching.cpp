#include "entity_trace.h"
#include "tier0/pointer_bits.h"

using namespace ServerTrace;
namespace ServerTouch
{
struct Entity
{
    char pad[0x230];
    unsigned flags;
    char gap[0x450 - 0x234];
    Vector origin;
};
struct Edicts { char pad[0x3c040]; Entity* entities[16384]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
extern "C" void* MarkTouch_140BCCD60(Entity*, Entity*, Trace*);
extern "C" void Untouch_140BCC4C0(Entity*, Entity*);
inline const Vector& Origin(Entity* entity)
{
    if (static_cast<unsigned char>(entity->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(entity);
    return entity->origin;
}
}
using namespace ServerTouch;

// @decomp va=0x140d5abf0 symbol=MarkEntitiesAsTouching status=cleaned name=CServerGameEnts::MarkEntitiesAsTouching subsys=server_and_world
extern "C" DECOMP_NOINLINE void MarkEntitiesAsTouching(void*, short first, short second)
{
    Entity* a = first == -1 ? nullptr : gpGlobals_14D4EC368->edicts->entities[first];
    Entity* b = second == -1 ? nullptr : PointerOps::ThroughCarry(gpGlobals_14D4EC368)->edicts->entities[second];
    if (a && b)
    {
        Trace trace;
        Clear_14119FFD0(&trace, 0, sizeof(trace));
        unsigned flags = b->flags;
        trace.valueBits = 0;
        trace.fraction = 1;
        trace.surface = g_DefaultSurface_14131BA60;
        if (static_cast<unsigned char>(flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(b);
        const Vector& to = Origin(a);
        const Vector& from = b->origin;
        const float z = to.z + from.z;
        const float x = to.x + from.x;
        trace.reserved = 0;
        trace.end.x = x * 0.5f;
        trace.end.y = (to.y + from.y) * 0.5f;
        trace.end.z = z * 0.5f;
        void* ab = MarkTouch_140BCCD60(a, b, &trace);
        void* ba = MarkTouch_140BCCD60(b, a, &trace);
        if ((!ab) != (!ba))
        {
            Untouch_140BCC4C0(b, a);
            Untouch_140BCC4C0(a, b);
        }
    }
}
