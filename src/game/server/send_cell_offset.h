#pragma once
#include "entity_send_state.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include <stdlib.h>

namespace SendOrigin
{
using namespace ServerEntityProxy;

static FORCEINLINE float Delta(float value, int cell, int width)
{
    int distance = abs(width * IndexOps::ThroughCarry(cell) - 65536);
    float delta = value < 0 ? distance + value : value - distance;
    return delta;
}

static FORCEINLINE float Clamp(float delta, float limit)
{
    if (delta < 0)
        return 0;
    return delta > limit ? limit : delta;
}

static FORCEINLINE float Offset(float value, int cell, int width)
{
    float delta = Delta(value, cell, width);
    if (delta < 0)
        return 0;
    return delta > width ? float(width) : delta;
}

static FORCEINLINE void Write(Vector* result, const Vector* origin, int x, int y, int z, int width)
{
    result->x = Offset(origin->x, IndexOps::ThroughCarry(x), width);
    PointerOps::ThroughCarry(result)->y = Offset(origin->y, y, width);
    result->z = Offset(origin->z, z, width);
}

static FORCEINLINE void Write(Vector2D* result, const Vector* origin, int x, int y, int, int width)
{
    float dx = Delta(origin->x, x, width);
    float limit = float(width);
    result->x = Clamp(dx, limit);
    float dy = Delta(origin->y, y, width);
    if (dy < 0)
    {
        result->y = 0;
        return;
    }
    result->y = dy > limit ? limit : dy;
}

static FORCEINLINE void Write(float* out, const Vector* origin, int, int, int z, int width)
{
    *out = Offset(origin->z, z, width);
}

template<bool Local, class Output>
static FORCEINLINE void Encode(Entity* entity, Output* result)
{
    int x, y, z;
    const Vector* origin;
    bool valid = false;
    if (g_Enabled_14D4EBF4C && entity->mode == 3 && (u8(entity->flags >> 2) & 1))
    {
        // Recorded entities have a live provider and state during the send pass.
        State* sample;
        if (!g_Provider_14238DC98)
            sample = nullptr;
        else
            sample = g_Provider_14238DC98->Get(entity);
        Update_140D03560(entity, sample);
        x = sample->cell.x;
        y = sample->cell.y;
        z = sample->cell.z;
        origin = &sample->origin;
        valid = sample->hasOrigin;
    }
    if (!valid)
    {
        const Cells& cells = Local ? entity->localCell : entity->cell;
        x = cells.x;
        y = cells.y;
        z = cells.z;
        origin = Local ? &entity->localOrigin : &entity->origin;
    }
    int width = Local ? entity->width : int(float(entity->width));
    Write(result, origin, x, y, z, width);
}
}
