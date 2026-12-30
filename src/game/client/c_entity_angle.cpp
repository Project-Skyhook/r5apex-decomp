// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <cmath>

// @decomp va=0x1406fad20 symbol=ApproachEntityAngle_1406FAD20 status=cleaned name=ApproachEntityAngle subsys=client_entities
extern "C" DECOMP_NOINLINE float ApproachEntityAngle_1406FAD20(float current, float target, float divisor)
{
    if (current != target)
    {
        if (float(fabs(double(current - target))) > 180.0f)
        {
            if (target > current)
                current += 360.0;
            else
                current -= 360.0;
        }
        if (target > current)
        {
            if (target - 1.0 > current)
                current += (target - current) / divisor;
            else
                current = target;
        }
        else if (current > target + 1.0)
            current -= (current - target) / divisor;
        else
            current = target;
    }
    if (current < 0)
        return float(current + 360.0);
    if (current >= 360.0f)
        current -= 360.0f;
    return current;
}
