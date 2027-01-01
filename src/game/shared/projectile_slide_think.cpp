// @decomp-ltcg
// @decomp-flags /fp:precise
#include <cmath>
#include <xmmintrin.h>
#include <cstring>
#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"

#include "mathlib/vector.h"
namespace
{

namespace ClientEntityAccess
{
template <class T> FORCEINLINE T& Field(void* object, size_t offset)
{
    return *reinterpret_cast<T*>(static_cast<byte*>(object) + offset);
}

struct Slot
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" Slot g_ClientEntities_141F33F58[];

FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Slot& slot = g_ClientEntities_141F33F58[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}
} // namespace ClientEntityAccess

using ClientEntityAccess::Field;

// A successful hull trace supplies a hit entity, including the world for static geometry.
struct alignas(16) Trace
{
    byte start[16];
    Vector end;
    float unused;
    Vector normal;
    float distance;
    float fraction;
    byte details[44];
    byte* entity;
    int hitbox;
    byte remainder[276];
};
static_assert(offsetof(Trace, entity) == 0x60, "Trace entity");
static_assert(sizeof(Trace) == 384, "Trace storage");
extern "C" const Vector g_ZeroVelocity_167215060, g_ZeroAngles_167215070;
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" byte* g_ServerGlobals_14D4EC368;
extern "C" byte* g_ServerWorld_14D4ECEF8;
extern "C" const char** g_ClientSounds_1647CCFB0;
extern "C" const char** g_ServerSounds_165789558;
extern "C" void UpdateClientCachedOrigin_14061F810(byte*);
extern "C" void UpdateClientCachedVelocity_140620060(byte*);
extern "C" void UpdateServerCachedOrigin_140D00790(byte*);
extern "C" void UpdateServerCachedVelocity_140D00F10(byte*);
extern "C" void ClientSetVelocity_14061EF30(byte*, const Vector*);
extern "C" void ServerSetVelocity_140D01D90(byte*, const Vector*);
extern "C" void ClientSetAngles_14061ECA0(byte*, const Vector*);
extern "C" void SetAngles_140D018F0(byte*, const Vector*);
extern "C" void SetLocalAngularVelocity_140D026B0(byte*, const Vector*);
extern "C" void DirectionToAngles_14042C5D0(const Vector*, Vector*);
extern "C" const Vector* GetEntityOrigin_140B38600(byte*);
extern "C" const Vector* GetEntityVelocity_140B38820(byte*);
extern "C" void SetOrigin_140D01340(byte*, const Vector*);
extern "C" void SetOrigin_14061E9A0(byte*, const Vector*);
extern "C" void SetServerMoveType_140CFA4A0(byte*, int, int);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);
extern "C" void ScheduleClientThink_1407D7290(byte*, float, const char*);
extern "C" void EndClientSlide_1407E0950(byte*, const Vector*, void*);
extern "C" void EndServerSlide_140B67480(byte*, const Vector*, void*);
extern "C" void StartClientSlide_1407E0300(byte*);
extern "C" void StartServerSlide_140B66EE0(byte*);
// Surface searches use the projectile index and position independently of the caller.
extern "C" const byte* LookupClientProjectileSurface(const Vector*, int);
static DECOMP_NOINLINE const byte* FindClientSurface_1407E1160(byte*, const Vector* origin, int group)
{
    return LookupClientProjectileSurface(origin, group);
}
extern "C" __declspec(dllexport) const byte* ClientProjectileSurface(byte* object, const Vector* origin,
                                                                     int group)
{
    return FindClientSurface_1407E1160(object, origin, group);
}
extern "C" const byte* LookupServerProjectileSurface(const Vector*, int);
static DECOMP_NOINLINE const byte* FindServerSurface_140B67C50(byte*, const Vector* origin, int group)
{
    return LookupServerProjectileSurface(origin, group);
}
extern "C" __declspec(dllexport) const byte* ServerProjectileSurface(byte* object, const Vector* origin,
                                                                     int group)
{
    return FindServerSurface_140B67C50(object, origin, group);
}
extern "C" void ComputeClientSlideVelocity_1407E14B0(byte*, Vector*, const byte*, float);
extern "C" void ComputeServerSlideVelocity_140B67F80(byte*, Vector*, const byte*, float);
extern "C" void PlayClientSlidingSound_1409A7570(byte*, const char*);
extern "C" void PlayServerSlidingSound_14103EAB0(byte*, const char*);
extern "C" void UpdateEntityAnimationTransform_140B44880(byte*, float, bool);
extern "C" void TraceClientHull_1408AEEC0(byte*, const Vector*, const Vector*, unsigned, void*, int, Trace*);
extern "C" void TraceServerHull_140C422B0(byte*, const Vector*, const Vector*, unsigned, void*, int, Trace*);
extern "C" void ClientFloatOnGround_1409E7D80(byte*, const Vector*);
extern "C" void ServerFloatOnGround_140FADC50(byte*, const Vector*);
extern "C" void ApplyClientGroundTrace_1409E80C0(byte*, const Trace*);
extern "C" void ApplyServerGroundTrace_140FADFB0(byte*, const Trace*);
extern "C" void NotifyClientGroundTrace_1409E4950(byte*, const Vector*, const Vector*, byte*, int,
                                                  const Trace*);
extern "C" void NotifyServerGroundTrace_140FAB2C0(byte*, const Vector*, const Vector*, byte*, int,
                                                  const Trace*);
struct ServerSlot
{
    byte* entity;
    unsigned serial;
    byte extra[36];
};
extern "C" ServerSlot g_ServerEntities_14241F1A8[];

} // namespace
namespace ProjectileSlide
{
template <bool Server> struct Slide
{
    static constexpr size_t TimeBase = Server ? 9160 : 9424;
    static constexpr size_t GroundTest = Server ? 9180 : 9444;
    static constexpr size_t SpeedGate = Server ? 9176 : 9440;
    static constexpr size_t HeightBefore = Server ? 9196 : 9456;
    static constexpr size_t Height = Server ? 9200 : 9460;
    static constexpr size_t SlideStart = Server ? 9384 : 10248;
    static constexpr size_t SlideDuration = Server ? 9388 : 10252;
    static constexpr size_t SlideSounded = Server ? 9392 : 10256;
    static constexpr size_t HitboxMotion = Server ? 9412 : 10276;
    static constexpr size_t HitboxSound = Server ? 9413 : 10277;
    static constexpr size_t HitboxSoundId = Server ? 9414 : 10278;
    static constexpr size_t AlignVelocity = Server ? 5732 : 5996;
    static constexpr size_t AbsVelocity = Server ? 988 : 320;
    static constexpr size_t AbsOrigin = Server ? 1104 : 332;
    static constexpr size_t CollisionGroup = Server ? 932 : 1240;
    static constexpr size_t ObstacleGroup = Server ? 1428 : 1008;
    static constexpr size_t MoveType = Server ? 776 : 1106;

    static FORCEINLINE byte* Globals()
    {
        return Server ? g_ServerGlobals_14D4EC368 : g_ClientGlobals_14171F448;
    }
    static FORCEINLINE const Vector* Position(byte* entity)
    {
        if (Server)
            return GetEntityOrigin_140B38600(entity);
        UpdateClientCachedOrigin_14061F810(entity);
        return &Field<Vector>(entity, AbsOrigin);
    }
    static FORCEINLINE const Vector* Velocity(byte* entity)
    {
        if (Server)
            return GetEntityVelocity_140B38820(entity);
        UpdateClientCachedVelocity_140620060(entity);
        return &Field<Vector>(entity, AbsVelocity);
    }
    static FORCEINLINE bool HasParent(byte* entity)
    {
        const unsigned handle = Field<unsigned>(entity, Server ? 784 : 280);
        if (!Server)
            return ClientEntityAccess::Resolve(handle) != nullptr;
        if (handle == ~0u)
            return false;
        const auto& slot = g_ServerEntities_14241F1A8[static_cast<u16>(handle)];
        return slot.serial == (handle >> 16) && slot.entity;
    }
    static FORCEINLINE bool IsWorld(byte* hit)
    {
        return Server ? hit == g_ServerWorld_14D4ECEF8 : Field<unsigned>(hit, 56) == 0;
    }
    static FORCEINLINE void Snap(byte* entity, const Vector* normal)
    {
        if (Field<float>(entity, HeightBefore) != Field<float>(entity, Height))
        {
            if (Server)
                ServerFloatOnGround_140FADC50(entity, normal);
            else
                ClientFloatOnGround_1409E7D80(entity, normal);
        }
        if (Server)
        {
            SetServerMoveType_140CFA4A0(entity, 6, 0);
            ServerSetVelocity_140D01D90(entity, &g_ZeroVelocity_167215060);
            SetLocalAngularVelocity_140D026B0(entity, &g_ZeroAngles_167215070);
        }
        else
        {
            Field<byte>(entity, MoveType) = 6;
            Field<byte>(entity, MoveType + 1) = 0;
            ClientSetVelocity_14061EF30(entity, &g_ZeroVelocity_167215060);
            auto& angles = Field<Vector>(entity, 296);
            const auto& zero = g_ZeroAngles_167215070;
            if (zero.x != angles.x || zero.y != angles.y || zero.z != angles.z)
            {
                angles.x = zero.x;
                angles.y = zero.y;
                angles.z = zero.z;
            }
        }
    }
    // Probe below the projectile, then sweep back up to maintain ground clearance.
    static FORCEINLINE void AdjustGround(byte* entity, Vector& down, Vector& back)
    {
        if (HasParent(entity) || Field<int>(entity, GroundTest) <= 0 ||
            !(Field<float>(entity, Height) + Field<float>(entity, HeightBefore) > 0.f) ||
            Field<byte>(entity, MoveType) == 6)
            return;
        const Vector* velocity = Velocity(entity);
        const float speed = velocity->x * velocity->x + velocity->y * velocity->y + velocity->z * velocity->z;
        if (!(speed < 90000.f || (Field<float>(entity, SpeedGate) > 0.5f &&
                                  Field<float>(entity, Height) > fabsf(Velocity(entity)->z) * 0.05f)))
            return;

        int collision;
        if (Server)
        {
            down = *Position(entity);
            collision = Field<int>(entity, CollisionGroup);
        }
        else
        {
            // Copy the horizontal components together before adjusting elevation.
            const Vector* origin = Position(entity);
            collision = Field<int>(entity, CollisionGroup);
            __m128d xy = _mm_load_sd(reinterpret_cast<const double*>(origin));
            u32 bits;
            memcpy(&bits, &origin->z, 4);
            _mm_store_sd(reinterpret_cast<double*>(&down), xy);
            memcpy(&down.z, &bits, 4);
        }
        down.z -= Field<float>(entity, Height);
        const Vector* start = Server ? PointerOps::ThroughSimd(Position(entity)) : Position(entity);
        auto trace = Server ? TraceServerHull_140C422B0 : TraceClientHull_1408AEEC0;
        Trace hit;
        trace(entity, start, &down, 0x4640400bu, nullptr, collision, &hit);
        if (!(hit.fraction < 1.f))
            return;

        if (hit.normal.z > 0.97000003f && speed < 400.f && Field<int>(entity, GroundTest) > 0 &&
            IsWorld(hit.entity))
            Snap(entity, &hit.normal);
        else
        {
            const int group = Field<int>(entity, CollisionGroup);
            back = hit.end;
            back.z += Field<float>(entity, Height);
            Trace result;
            trace(entity, &hit.end, &back, 0x4640400bu, nullptr, group, &result);
            if (Server)
            {
                SetOrigin_140D01340(entity, &result.end);
                ApplyServerGroundTrace_140FADFB0(entity, &hit);
            }
            else
            {
                SetOrigin_14061E9A0(entity, &result.end);
                ApplyClientGroundTrace_1409E80C0(entity, &hit);
            }
        }
        auto notify = Server ? NotifyServerGroundTrace_140FAB2C0 : NotifyClientGroundTrace_1409E4950;
        notify(entity, &hit.end, &hit.normal, hit.entity, hit.hitbox, &hit);
    }
    static FORCEINLINE void Think(byte* entity, void* context)
    {
        Vector down;
        Vector scratch;
        if (Server)
            UpdateEntityAnimationTransform_140B44880(entity, Field<float>(entity, 4068), true);
        const float delay = Server ? Field<float>(entity, SlideStart)
                                   : _mm_cvtss_f32(_mm_load_ss(&Field<float>(entity, SlideStart)));
        if (delay > 0.f)
        {
            const float duration = Field<float>(entity, SlideDuration);
            const float start = delay + Field<float>(entity, TimeBase);
            float now;
            if (!Server)
                now = Field<volatile float>(Globals(), 16);
            const float finish = start + duration;
            if (Server)
                now = Field<float>(Globals(), 16);
            if (now > finish)
            {
                down = Vector{0.f, 0.f, 1.f};
                auto end = Server ? EndServerSlide_140B67480 : EndClientSlide_1407E0950;
                end(entity, &down, nullptr);
                return;
            }
            if (duration > 0.f && !Field<byte>(entity, SlideSounded) && now > start)
            {
                auto sound = Server ? StartServerSlide_140B66EE0 : StartClientSlide_1407E0300;
                sound(entity);
            }
        }
        if (Field<byte>(entity, HitboxMotion))
        {
            const int group = Field<int>(entity, ObstacleGroup);
            if (Server)
            {
                if ((IndexOps::ThroughSimd(Field<unsigned>(entity, 560) >> 11) & 1))
                    UpdateServerCachedOrigin_140D00790(entity);
            }
            else
                UpdateClientCachedOrigin_14061F810(entity);
            const Vector* origin = &Field<Vector>(entity, AbsOrigin);
            if (const byte* hit = Server ? FindServerSurface_140B67C50(entity, origin, group)
                                         : FindClientSurface_1407E1160(entity, origin, group))
            {
                if (Field<byte>(entity, HitboxSound))
                {
                    const unsigned soundId = Field<byte>(entity, HitboxSoundId);
                    Field<byte>(entity, HitboxSound) = 0;
                    _ReadWriteBarrier();
                    const auto* sounds = Server ? g_ServerSounds_165789558 : g_ClientSounds_1647CCFB0;
                    auto play = Server ? PlayServerSlidingSound_14103EAB0 : PlayClientSlidingSound_1409A7570;
                    play(entity, sounds[soundId]);
                }
                Vector& next = scratch;
                auto compute =
                    Server ? ComputeServerSlideVelocity_140B67F80 : ComputeClientSlideVelocity_1407E14B0;
                compute(entity, &next, hit, Field<float>(Globals(), 48));
                auto update = Server ? ServerSetVelocity_140D01D90 : ClientSetVelocity_14061EF30;
                update(entity, &next);
            }
        }
        if (Field<byte>(entity, AlignVelocity))
        {
            if (Server)
            {
                if ((IndexOps::ThroughSimd(Field<unsigned>(entity, 560) >> 12) & 1))
                    UpdateServerCachedVelocity_140D00F10(entity);
            }
            else
                UpdateClientCachedVelocity_140620060(entity);
            Vector& angles = scratch;
            DirectionToAngles_14042C5D0(&Field<Vector>(entity, AbsVelocity), &angles);
            auto set = Server ? SetAngles_140D018F0 : ClientSetAngles_14061ECA0;
            set(PointerOps::ThroughSimd(entity), &angles);
        }
        AdjustGround(entity, down, scratch);
        auto schedule = Server ? SetNextThink_140B5CEC0 : ScheduleClientThink_1407D7290;
        schedule(entity, Field<float>(Globals(), 16), nullptr);
    }
};

// @decomp va=0x1407e03b0 symbol=ClientProjectileSlideThink status=cleaned subsys=particles
extern "C" __declspec(dllexport) void ClientProjectileSlideThink(byte* entity, void* context)
{
    Slide<false>::Think(entity, context);
}

// @decomp va=0x140b66f90 symbol=ServerProjectileSlideThink status=cleaned subsys=particles
extern "C" __declspec(dllexport) void ServerProjectileSlideThink(byte* entity, void* context)
{
    Slide<true>::Think(entity, context);
}

} // namespace ProjectileSlide
