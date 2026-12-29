// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    FORCEINLINE Vector operator+(const Vector& v) const
    {
        return {x + v.x, y + v.y, z + v.z};
    }
    FORCEINLINE Vector operator*(const Vector& v) const
    {
        return {x * v.x, y * v.y, z * v.z};
    }
    FORCEINLINE Vector operator*(float f) const
    {
        return {x * f, y * f, z * f};
    }
    FORCEINLINE Vector operator-() const
    {
        return {-x, -y, -z};
    }
    FORCEINLINE float Dot(const Vector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
};
extern "C" Vector g_Origin_167215060;
extern "C" byte *g_Margin_14233A598, *g_Margin_1427C8B18;
} // namespace

// @decomp va=0x1409dc900 symbol=InsidePlanes_1409DC900 status=matched name=InsidePlanesClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool InsidePlanes_1409DC900(const Vector* origin, const Vector* center,
                                                       const Vector* padding, const Vector* point,
                                                       const Vector* volatile extentArg,
                                                       const Vector* volatile planesArg, const Vector* unused,
                                                       const Vector* volatile boundsArg)
{
    auto extent = extentArg;
    auto planes = planesArg;
    auto bounds = boundsArg;
    for (int i = 0; i < 4; ++i)
    {
        Vector n = planes[i];
        Vector edge = *origin + (-n) * (*extent);
        if (point->Dot(n) - edge.Dot(n) < 0.f)
        {
            float margin = *reinterpret_cast<float*>(g_Margin_14233A598 + 0x68);
            if (!(margin > 0.f))
                return false;
            for (int j = 0; j < 5; ++j)
            {
                Vector face = bounds[j];
                Vector offset = {g_Origin_167215060.x, g_Origin_167215060.y, g_Origin_167215060.z};
                if (j)
                {
                    offset = offset + (-face) * (*extent);
                    offset = offset + (-face) * margin * (*padding);
                }
                if (point->Dot(face) - (*center + offset).Dot(face) < 0.f)
                    return false;
            }
        }
    }
    return true;
}
// @decomp va=0x140fa4b90 symbol=InsidePlanes_140FA4B90 status=matched name=InsidePlanesServer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool InsidePlanes_140FA4B90(const Vector* origin, const Vector* center,
                                                       const Vector* padding, const Vector* point,
                                                       const Vector* volatile extentArg,
                                                       const Vector* volatile planesArg, const Vector* unused,
                                                       const Vector* volatile boundsArg)
{
    auto extent = extentArg;
    auto planes = planesArg;
    auto bounds = boundsArg;
    for (int i = 0; i < 4; ++i)
    {
        Vector n = planes[i];
        Vector edge = *origin + (-n) * (*extent);
        if (point->Dot(n) - edge.Dot(n) < 0.f)
        {
            float margin = *reinterpret_cast<float*>(g_Margin_1427C8B18 + 0x68);
            if (!(margin > 0.f))
                return false;
            for (int j = 0; j < 5; ++j)
            {
                Vector face = bounds[j];
                Vector offset = {g_Origin_167215060.x, g_Origin_167215060.y, g_Origin_167215060.z};
                if (j)
                {
                    offset = offset + (-face) * (*extent);
                    offset = offset + (-face) * margin * (*padding);
                }
                if (point->Dot(face) - (*center + offset).Dot(face) < 0.f)
                    return false;
            }
        }
    }
    return true;
}
