// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"

// @decomp va=0x140f49c10 symbol=AppendTracePoint_140F49C10 status=cleaned name=AppendTracePoint subsys=particles
extern "C" DECOMP_NOINLINE unsigned AppendTracePoint_140F49C10(
    void*, const Vector* point, byte flags, unsigned kind, byte marker,
    float* points, byte* pointFlags, unsigned* pointKinds, byte* pointMarkers, int* count)
{
    int index = *count;
    if (index > 0 && kind != 0)
    {
        int offset = index * 3;
        float dx = point->x - points[offset - 3];
        float dy = point->y - points[offset - 2];
        float dz = point->z - points[offset - 1];
        if (0x1p-28f > dy * dy + dx * dx + dz * dz)
        {
            if (pointFlags)
                pointFlags[index - 1] = flags;
            if (pointKinds)
                pointKinds[*count - 1] = kind;
            if (pointMarkers)
                pointMarkers[*count - 1] = marker;
            goto complete;
        }
    }

    {
        int offset = index * 3;
        points[offset] = point->x;
        points[offset + 1] = point->y;
        points[offset + 2] = point->z;
        if (pointFlags)
            pointFlags[*count] = flags;
        if (pointKinds)
            pointKinds[*count] = kind;
        if (pointMarkers)
            pointMarkers[*count] = marker;
        const int total = *count + 1;
        *count = total;
        if ((flags & 6) == 0 && total < 5)
            goto complete;
        return total < 5 ? 0x40000000 : 0x40000010;
    }
complete:
    return 0x20000000;
}
