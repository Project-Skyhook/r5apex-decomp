// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
template<class T>
static FORCEINLINE T* TracePointer(T* ptr)
{
    const auto address = reinterpret_cast<s64>(ptr);
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(address)));
}

struct Vector
{
    float x, y, z;
};
struct Trace
{
    byte start[16];
    Vector end;
    float w;
    Vector normal;
    float distance;
    float fraction;
    byte pad[4];
    bool startSolid;
};
struct Query
{
    byte data[0x60];
};
struct Player
{
    byte pad[0x1a6c];
    float stepSize;
    byte pad2[0x4098 - 0x1a70];
    int canStep;
};
struct MoveData
{
    byte pad[0x118];
    Vector origin;
    byte traceState[1];
};
struct Movement
{
    void* methods;
    Player* player;
    MoveData* move;
    byte pad[0x478 - 0x18];
    void* traceFilter;
};
struct GameTrace
{
    struct
    {
        void* pad[4];
        void (*AdjustTrace)(GameTrace*, Trace*, void*);
    }* methods;
};

extern "C" GameTrace g_GameTrace_1422E07E0;
extern "C" void InitTraceQuery_140826FC0(Player*, void*, Query*);
extern "C" void TraceFilteredHull_14082A7C0(Query*, const Vector*, const Vector*, Trace*);
extern "C" void StepTrace_14082A300(Query*, const Vector*, const Vector*, float, bool, Vector*);
}

// @decomp va=0x14081e9c0 symbol=TraceMoveWithStep_14081E9C0 status=cleaned name=TraceMoveWithStep subsys=client_entities
extern "C" DECOMP_NOINLINE void TraceMoveWithStep_14081E9C0(Movement* self, const Vector* delta, Trace* trace)
{
    auto* move = self->move;
    Vector end;
    const float end_x = const_cast<volatile float&>(move->origin.x) + delta->x;
    const float end_y = move->origin.y + delta->y;
    end.x = end_x;
    end.z = move->origin.z + delta->z;
    end.y = end_y;
    Query query;
    InitTraceQuery_140826FC0(self->player, self->traceFilter, &query);
    const auto* source = TracePointer(move);
    TraceFilteredHull_14082A7C0(&query, &source->origin, TracePointer(&end), TracePointer(trace));

    move = self->move;
    move->origin.x = trace->end.x;
    move->origin.y = trace->end.y;
    move->origin.z = trace->end.z;
    if (!(1.0f > trace->fraction))
        return;
    if (!trace->startSolid)
        g_GameTrace_1422E07E0.methods->AdjustTrace(&g_GameTrace_1422E07E0, trace, move->traceState);

    if (!(1.0f > trace->fraction) || !self->player->canStep)
        return;
    InitTraceQuery_140826FC0(self->player, nullptr, &query);
    Vector stepped;
    const Vector* pos = &self->move->origin;
    Vector start;
    const __m128d xy = _mm_load_sd(reinterpret_cast<const double*>(pos));
    std::memcpy(&start.z, &pos->z, sizeof(float));
    _mm_store_sd(reinterpret_cast<double*>(&start), xy);
    Player* player = self->player;
    StepTrace_14082A300(&query, &start, &end, player->stepSize, false, &stepped);
    const float z = stepped.z;
    if (start.z >= z)
    {
        move = const_cast<MoveData* volatile&>(self->move);
        const float x = const_cast<volatile float&>(stepped.x);
        const float y = stepped.y;
        move->origin.x = x;
        move->origin.y = y;
        move->origin.z = z;
    }
}
