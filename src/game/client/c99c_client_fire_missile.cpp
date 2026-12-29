// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}

extern "C" byte* g_ClientGlobals_14171F448;
struct Vec3 { float x, y, z; };
extern "C" byte* g_MaxVelocity_14231BBB8;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" bool CanFire_140A51CD0(byte*, const char*);
// LTCG callee stub matching VectorAngles register usage.
static DECOMP_NOINLINE void Angles_14042C5D0(Vec3* forward, Vec3* out)
{
    extern byte g_AngleScratchDst[64], g_AngleScratchSrc[64];
    __movsb(g_AngleScratchDst, g_AngleScratchSrc, ((u64)forward + (u64)out) & 31);
    extern volatile u64 g_AngleScratch;
    g_AngleScratch = (u64)forward + (u64)out;
}
extern "C" __declspec(dllexport) void KeepVectorAngles(Vec3* forward, Vec3* out)
{
    Angles_14042C5D0(forward, out);
}
extern "C" void Adjust_140A51AB0(byte*, Vec3*, byte*, Vec3*);
extern "C" byte* g_LocalPlayer_14D4138E0;
extern "C" byte* g_Settings_142302C88;
extern "C" byte* g_Random_14D415020;
extern "C" byte* Predict_140621580(const char*, const char*, int, int);
extern "C" byte* Factory_1405C4DE0();
extern "C" void Origin_14061E9A0(byte*, Vec3*);
extern "C" void Orientation_14061ECA0(byte*, Vec3*);
extern "C" void Visibility_1407DC660(byte*, u64);
extern "C" void Model_1407DBE00(byte*, int);
extern "C" void Refresh_1407F12F0(byte*);
extern "C" void Basis_14042C3A0(Vec3*, Vec3*, Vec3*, Vec3*);
extern "C" void Update_140620060(byte*);
extern "C" void Velocity_14061EF30(byte*, Vec3*);
extern "C" void Schedule_1407D7290(byte*, float, int);
extern "C" void Setup_1409E4220(byte*, u16, int, int, byte*);

static FORCEINLINE float Random(float low, float high)
{
    return Field<float(**)(byte*, float, float)>(g_Random_14D415020, 0)[2](g_Random_14D415020, low, high);
}

static DECOMP_NOINLINE byte* Create_140A06060(Vec3* origin, Vec3* angles, byte* owner, float, float inherit,
    bool guided, int effect, int model, bool predict, int mods, byte* weapon)
{
    byte* missile;
    if (predict && owner == g_LocalPlayer_14D4138E0)
        missile = Predict_140621580("rpg_missile", "c:\\depot\\r5launch\\src\\game\\shared\\r1\\weapon_missile.cpp", 971, mods);
    else
    {
        byte* factory = Factory_1405C4DE0();
        missile = Field<byte*(**)(byte*, const char*)>(factory, 0)[3](factory, "rpg_missile");
    }
    Origin_14061E9A0(missile, origin);
    Orientation_14061ECA0(missile, angles);
    Field<unsigned>(missile, 0x43c) = owner ? Field<unsigned>(owner, 8) : ~0u;
    if (owner)
    {
        Visibility_1407DC660(missile, Field<u64>(owner, 0x9e8));
        Field<void(**)(byte*, int)>(missile, 0)[0x2c8/8](missile, Field<int(**)(byte*)>(owner, 0)[0x2c0/8](owner));
    }
    Model_1407DBE00(missile, model);
    if (!(Field<int>(missile, 0x3ec) & 16) || !Field<int>(g_Settings_142302C88, 0x6c))
    {
        Field<int>(missile, 0x3ec) |= 16;
        Field<void(**)(byte*)>(missile, 0)[0x550/8](missile);
    }
    int old = Field<int>(missile, 0x480);
    int flags = old | 0x2000;
    if (flags != old)
    {
        Field<int>(missile, 0x480) = flags;
        if ((old ^ flags) & 128)
            Refresh_1407F12F0(missile + 0x458);
    }
    Vec3 forward, right, up;
    Basis_14042C3A0(angles, &forward, &right, &up);
    Vec3 velocity = {forward.x * 275.f, forward.y * 275.f, forward.z * 275.f};
    if (guided)
    {
        float side = Random(-1.f, 1.f);
        float height = Random(-1.f, 1.f) * 64.f + 80.f;
        float speed = Random(0.f, 1.f) * 50.f;
        velocity.x += up.x * height + forward.x * speed + right.x * side * 80.f;
        velocity.y += up.y * height + forward.y * speed + right.y * side * 80.f;
        velocity.z += up.z * height + forward.z * speed + right.z * side * 80.f;
    }
    if (owner)
    {
        if (inherit != 0.f)
        {
            Update_140620060(owner);
            velocity.x += inherit * Field<float>(owner, 0x140);
            velocity.y += inherit * Field<float>(owner, 0x144);
            velocity.z += inherit * Field<float>(owner, 0x148);
        }
        velocity.x += Field<float>(owner, 0x3d0);
        velocity.y += Field<float>(owner, 0x3d4);
        velocity.z += Field<float>(owner, 0x3d8);
    }
    Velocity_14061EF30(missile, &velocity);
    Field<void(**)(byte*)>(missile, 0)[0xc0/8](missile);
    float delay = guided ? Random(0.f, 1.f) * 0.025f : 0.f;
    float now = Field<float>(g_ClientGlobals_14171F448, 0x10);
    Schedule_1407D7290(missile, guided ? now + 0.275f + delay : now, 0);
    Field<int>(missile, 0x131c) = effect;
    Setup_1409E4220(missile, Field<u16>(weapon, 0x29d8), Field<int>(weapon, 0x16a0), Field<int>(weapon, 0x168c), weapon + 0x1870);
    Visibility_1407DC660(missile, Field<u64>(weapon, 0x9e8));
    Field<int>(missile, 0x1328) = Field<int>(weapon, 8);
    return missile;
}

extern "C" __declspec(dllexport) byte* ClientCreateMissile(Vec3* origin, Vec3* angles, byte* owner, float inherit,
    bool guided, int effect, int model, bool predict, int mods, byte* weapon)
{
    return Create_140A06060(origin, angles, owner, 0.f, inherit, guided, effect, model, predict, mods, weapon);
}
extern "C" void MissileIgnite_140A05310(byte*);

// @decomp va=0x140a53710 symbol=FireMissile_140A53710 status=cleaned name=FireMissile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* FireMissile_140A53710(byte* self, Vec3* origin, Vec3* direction,
    float scale, int flags, int target, bool guided, bool notify, int mods)
{
    float speed = scale * Field<float>(self, 0x1cb8);
    float limit = Field<float>(g_MaxVelocity_14231BBB8, 0x68);
    if (speed > limit)
    {
        Warning_1408DDB70("Speed(%f) is greater than sv_maxvelocity(%f)", speed, limit);
        speed = limit;
    }
    if (!CanFire_140A51CD0(self, "FireWeaponMissile"))
        return nullptr;
    if (!notify)
        return nullptr;
    Vec3 angles;
    Angles_14042C5D0(direction, &angles);
    byte* owner = Resolve(Field<unsigned>(self, 0x1300));
    byte* player = owner ? Field<byte*(**)(byte*)>(owner, 0)[0x550/8](owner) : nullptr;
    if (player && !Field<byte>(player, 0x730))
    {
        float now = Field<float>(g_ClientGlobals_14171F448, 0x28);
        if (now >= Field<float>(player, 0x1790) && now <= Field<float>(player, 0x1794) &&
            !Field<bool>(self, 0x1b14))
            return nullptr;
    }

    Vec3 start;
    if (Resolve(Field<unsigned>(owner, 0x118)))
        start = *origin;
    else
        Adjust_140A51AB0(self, &start, owner, origin);
    byte* missile = Create_140A06060(&start, &angles, owner, 0.f,
        Field<float>(Field<byte*>(self, 0x16b8), 0x270), guided, Field<int>(self, 0x2038),
        Field<int>(self, 0x169c), notify, mods, self);
    Field<float>(missile, 0x2570) = speed;
    Field<float>(missile, 0x2884) = speed;
    MissileIgnite_140A05310(missile);
    return missile;
}
