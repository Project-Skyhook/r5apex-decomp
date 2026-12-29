// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace
{
struct Vec { float x, y, z; };
struct Mover
{
    struct Table {
        void* reserved[9];
        const Vec* (*GetOrigin)(Mover*);
    }* table;
    byte pad0[0x128-8];
    Vec relativeOrigin;
    byte pad1[0x164-0x134];
    Vec origin;
    byte pad2[0x1440-0x170];
    bool local;
    byte pad3[0x14f4-0x1441];
    int moveMode;
    bool directOrigin;
    byte pad4[3];
    Vec moveStart;
    byte pad5[0x1514-0x1508];
    int moveStartTime;
    byte pad6[12];
    Vec velocity;
    float duration;
    bool physicsMovement;
};
struct Globals { byte pad[0x10]; int time; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    extern const Vec g_ZeroOrigin_167215070;
    void Warning_1408DDB70(const char*);
    void RefreshEntityMode_14088E9C0(Mover*);
}
static FORCEINLINE __m128 Abs(float value)
{
    return _mm_set_ss(static_cast<float>(fabs(static_cast<double>(value))));
}
static FORCEINLINE void CopyVec(Vec& dest, const Vec& src)
{
    reinterpret_cast<u32&>(dest.x) = reinterpret_cast<const u32&>(src.x);
    reinterpret_cast<u32&>(dest.y) = reinterpret_cast<const u32&>(src.y);
    reinterpret_cast<u32&>(dest.z) = reinterpret_cast<const u32&>(src.z);
}
}

// @decomp va=0x140890770 symbol=SetScriptMoverVelocity_140890770 status=matched name=SetScriptMoverVelocity subsys=client_entities
extern "C" void SetScriptMoverVelocity_140890770(Mover* self, const Vec* velocity, float duration)
{
    if (self->physicsMovement)
        return Warning_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
    if (!self->local)
        return Warning_1408DDB70("Client script can only call this on client-created script movers.\n");

    const __m128 x = Abs(velocity->x);
    const __m128 y = Abs(velocity->y);
    const __m128 z = Abs(velocity->z);
    const __m128 xy = _mm_max_ss(x,y);
    const float maxXY = _mm_cvtss_f32(xy);
    const __m128 maxXYScalar = _mm_set_ss(maxXY);
    const float magnitude = _mm_cvtss_f32(_mm_max_ss(maxXYScalar,z));
    if (!(magnitude <= 0.01f) && duration != 0.0f)
    {
        const auto direct = self->directOrigin;
        self->moveMode = 2;
        float z;
        if (direct)
        {
            reinterpret_cast<u32&>(self->moveStart.x) = reinterpret_cast<const u32&>(self->origin.x);
            reinterpret_cast<u32&>(self->moveStart.y) = reinterpret_cast<const u32&>(self->origin.y);
            _ReadWriteBarrier();
            z = self->origin.z;
        }
        else
        {
            const auto* origin = self->table->GetOrigin(self);
            reinterpret_cast<u32&>(self->moveStart.x) = reinterpret_cast<const u32&>(origin->x);
            reinterpret_cast<u32&>(self->moveStart.y) = reinterpret_cast<const u32&>(origin->y);
            z = origin->z;
        }
        static_cast<volatile Vec&>(self->moveStart).z = z;
        self->moveStartTime = g_Globals_14171F448->time;
        CopyVec(self->velocity,*velocity);
        self->duration = duration;
    }
    else
    {
        self->moveMode = 0;
        const float x = g_ZeroOrigin_167215070.x;
        if (x != self->relativeOrigin.x ||
            g_ZeroOrigin_167215070.y != self->relativeOrigin.y ||
            g_ZeroOrigin_167215070.z != self->relativeOrigin.z)
        {
            auto& relative = static_cast<volatile Vec&>(self->relativeOrigin);
            relative.x = x;
            relative.y = g_ZeroOrigin_167215070.y;
            relative.z = g_ZeroOrigin_167215070.z;
        }
    }
    RefreshEntityMode_14088E9C0(self);
}
