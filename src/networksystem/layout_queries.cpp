#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Layout
{
    byte pad00[24];
    float width, height;
    float scaleX, scaleY;
    byte pad28[48];
    byte* fields;
};

struct Panel
{
    Layout* layout;
    float scale[2];
    float aspect[2];
    byte pad18[16];
    float dimensions[2];
};

struct PanelEntry
{
    Panel* volatile panel;
    byte pad08[32];
};

extern "C" PanelEntry g_Panels_1646E4688[];

static FORCEINLINE __m128 LoadPair(const float* pair)
{
    return _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(pair)));
}

static FORCEINLINE __m128 Duplicate(float x, float y)
{
    __m128 pair = _mm_unpacklo_ps(_mm_set_ss(x), _mm_set_ss(y));
    return _mm_movelh_ps(pair, pair);
}
}

// @decomp va=0x1402fbdd0 symbol=Layout_FieldSize_1402FBDD0 status=cleaned name=Layout::FieldSize subsys=network
extern "C" DECOMP_NOINLINE __m128 Layout_FieldSize_1402FBDD0(const Panel* self, int field)
{
    u16 offset = *reinterpret_cast<const u16*>(self->layout->fields + field + 6);
    int handle = *reinterpret_cast<const int*>(reinterpret_cast<const byte*>(self) + 0x60 + offset);
    if (handle == -1)
        return _mm_set1_ps(1.0f);
    auto layout = g_Panels_1646E4688[handle & 0xfff].panel->layout;
    return Duplicate(layout->width, layout->height);
}

// @decomp va=0x1402fbe20 symbol=Layout_ScaledSize_1402FBE20 status=cleaned name=Layout::ScaledSize subsys=network
extern "C" DECOMP_NOINLINE __m128 Layout_ScaledSize_1402FBE20(const Panel* self, int handle)
{
    if (handle == -1)
        return _mm_set1_ps(1.0f);
    auto panel = g_Panels_1646E4688[handle & 0xfff].panel;
    float x = self->layout->scaleX * 1920.0f;
    float y = self->layout->scaleY * 1080.0f;
    __m128 scale = Duplicate(x, y);
    __m128i dimensions = _mm_load_si128(reinterpret_cast<const __m128i*>(reinterpret_cast<const byte*>(panel) + 0x20));
    return _mm_mul_ps(_mm_castsi128_ps(_mm_shuffle_epi32(dimensions, 0xee)), scale);
}

// @decomp va=0x1402fbda0 symbol=Layout_Offset_1402FBDA0 status=cleaned name=Layout::Offset subsys=network
extern "C" DECOMP_NOINLINE __m128 Layout_Offset_1402FBDA0(const Panel* self)
{
    __m128 size = LoadPair(&self->layout->width);
    __m128 scale = _mm_castsi128_ps(_mm_cvtsi64_si128(*reinterpret_cast<const __unaligned u64*>(self->scale)));
    __m128 aspect = LoadPair(self->aspect);

    __m128 scaled = _mm_mul_ps(aspect, size);
    __m128 swapped = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(scaled), 0xb1));
    __m128 fit = _mm_mul_ps(swapped, scale);
    return _mm_mul_ps(_mm_sub_ps(_mm_max_ps(fit, size), size), _mm_set1_ps(0.5f));
}
