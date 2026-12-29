// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise

#include <intrin.h>
namespace
{
struct Vertex {
    float x, y;
    float u, v;
};
extern "C" int g_Left_167F50700;
extern "C" int g_Top_167F50704;
extern "C" int g_Right_167F50708;
extern "C" int g_Bottom_167F5070C;
extern "C" bool g_ClippingEnabled_14D4108BE;
extern "C" bool g_KeepTexcoords_14D4108BF;

static __declspec(noinline) float ClipRemap_14053B8B0(float pos, float lo, float hi, float from, float to)
{
    if (lo == hi)
        return from + (to - from) * 0.5f;
    return from + (to - from) * ((pos - lo) / (hi - lo));
}

__forceinline float Maximum(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }
__forceinline float Minimum(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
}

// @decomp va=0x14053b900 symbol=ClipTextureRect_14053B900 status=cleaned name=ClipTextureRect subsys=vgui_and_input
extern "C" bool ClipTextureRect_14053B900(const Vertex& first, const Vertex& second, Vertex& clippedFirst, Vertex& clippedSecond)
{
    const auto x = first.x;
    if (g_ClippingEnabled_14D4108BE) {
        const auto y = first.y;
        const auto right = second.x;
        const auto bottom = second.y;
        const auto x0 = Maximum(x, float(g_Left_167F50700));
        const auto y0 = Maximum(y, float(g_Top_167F50704));
        const auto x1 = Minimum(right, float(g_Right_167F50708));
        const auto y1 = Minimum(bottom, float(g_Bottom_167F5070C));
        if (x0 >= x1 || y0 >= y1)
            return false;
        clippedFirst.x = x0;
        clippedFirst.y = y0;
        clippedSecond.x = x1;
        clippedSecond.y = y1;
        if (!g_KeepTexcoords_14D4108BF) {
            const auto endU = second.u;
            const auto u = static_cast<const volatile Vertex&>(first).u;
            const auto v = first.v;
            const auto endV = second.v;
            clippedFirst.u = ClipRemap_14053B8B0(x0, x, right, u, endU);
            clippedSecond.u = ClipRemap_14053B8B0(x1, x, right, u, endU);
            clippedFirst.v = ClipRemap_14053B8B0(y0, y, bottom, v, endV);
            clippedSecond.v = ClipRemap_14053B8B0(y1, y, bottom, v, endV);
            return true;
        } else {
            clippedFirst.u = first.u;
            clippedFirst.v = first.v;
        }
    } else {
        clippedFirst.x = x;
        clippedFirst.y = first.y;
        clippedFirst.u = first.u;
        clippedFirst.v = first.v;
        clippedSecond.x = second.x;
        clippedSecond.y = second.y;
    }
    clippedSecond.u = second.u;
    clippedSecond.v = second.v;
    return true;
}
