// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientBlend
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

extern "C" byte* g_ClientGlobals_14171F448;
extern "C" int BaseBlend_1405F4D40(Weapon*, float, float, float);

static FORCEINLINE float Sample(Weapon* self, int frame, int i)
{
    byte* data = self->Field<byte*>(frame);
    float* values = *reinterpret_cast<float**>(data + 0x98);
    return values[2 + i];
}

// @decomp va=0x140a5b900 symbol=ClientBlend_140A5B900 status=matched name=ClientBlend subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientBlend_140A5B900(Weapon* self, float time, float previous, float end)
{
    int result = BaseBlend_1405F4D40(self, time, previous, end);
    if (result)
    {
        float start = *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x18);
        float t = (time - start) / (end - start);
        __m128 positive = _mm_max_ss(_mm_set_ss(t), _mm_setzero_ps());
        t = _mm_cvtss_f32(_mm_min_ss(positive, _mm_set_ss(1.f)));
        for (int i = 0; i < 8; ++i)
        {
            float a = Sample(self, 0xe0, i);
            float b = Sample(self, 0xe8, i);
            self->Field<float>(0x147c + i * 4) = a + (b - a) * t;
        }
    }
    return result;
}
}


