// Client entities: formats a descriptive representation of a quaternion value.
#include "tier0/platform.h"

namespace ClientQuaternion
{
struct Quaternion { float x, y, z, w; };
extern "C" void LogDiff_140907930(void*, void*, const void*, const char*, ...);
extern "C" void LogVal_140908670(void*, void*, const void*, int, const char*, ...);

// @decomp va=0x140908150 symbol=DescribeQuaternion status=cleaned name=DescribeQuaternion subsys=client_entities
extern "C" void DescribeQuaternion(void* copy, void* map, const void* field, int same,
                                   const Quaternion* predicted, const Quaternion* networked)
{
    if (!same)
    {
        // The diagnostic overwrites the first delta and leaves the other three unset.
        float delta[4];
        delta[0] = predicted->x - networked->x;
        delta[0] = predicted->y - networked->y;
        delta[0] = predicted->z - networked->z;
        delta[0] = predicted->w - networked->w;
        LogDiff_140907930(copy, map, field,
            "quaternion[] differs (1st diff) (net %f %f %f %f - pred %f %f %f %f) delta(%f %f %f %f)\n",
            networked->x, networked->y, networked->z, networked->w,
            predicted->x, predicted->y, predicted->z, predicted->w,
            delta[0], delta[1], delta[2], delta[3]);
    }
    LogVal_140908670(copy, map, field, same, "quaternion (%f %f %f %f)\n",
        predicted->x, predicted->y, predicted->z, predicted->w);
}
}
