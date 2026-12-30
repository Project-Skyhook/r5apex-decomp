// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

// --- Merged from zqsclient_move_script_mover.cpp ---
namespace src_m0 {
namespace
{
struct Vec { float x,y,z; };
struct Mover
{
    struct Table
    {
        void* reserved[8];
        const Vec* (*GetOrigin)(Mover*);
    }* table;
    unsigned handle;
    byte pad0[0x118-0xc];
    unsigned parent;
    byte pad1[0x7f0-0x11c];
    unsigned movementFlags;
    byte pad2[0x1440-0x7f4];
    bool local;
    byte pad3[3];
    int mode;
    int unused;
    Vec startOrigin,endOrigin;
    float startTime,endTime,lead,tail;
    byte pad4[0x1534-0x1474];
    bool physicsMovement;
    byte pad5[3];
    unsigned oldParent,oldFlags;
};
struct Globals { byte pad[0x10]; float time; };
struct Entry { Mover* entity; unsigned serial; byte pad[20]; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    extern Entry g_Entities_141F33F58[];
    bool ValidTimes_14088FDD0(float,float,float);
    void Warning_1408DDB70(const char*,...);
    void RefreshEntityMode_14088E9C0(Mover*);
    void SetParent_14061AE90(Mover*,Mover*,int,int);
}
static DECOMP_NOINLINE bool IsFinite_1401F9060(const Vec* point)
{
    volatile float value;
    value = point->x;
    if ((reinterpret_cast<const volatile unsigned&>(value) & 0x7f800000u) == 0x7f800000u)
        return false;
    value = point->y;
    if ((reinterpret_cast<const volatile unsigned&>(value) & 0x7f800000u) == 0x7f800000u)
        return false;
    value = point->z;
    return (reinterpret_cast<const volatile unsigned&>(value) & 0x7f800000u) != 0x7f800000u;
}
static FORCEINLINE Mover* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entities_141F33F58[u16(handle)];
    return entry.serial == handle>>16 ? entry.entity : nullptr;
}
static FORCEINLINE void Copy(Vec& dest,const Vec& source)
{
    reinterpret_cast<u32&>(dest.x) = reinterpret_cast<const u32&>(source.x);
    reinterpret_cast<u32&>(dest.y) = reinterpret_cast<const u32&>(source.y);
    reinterpret_cast<u32&>(dest.z) = reinterpret_cast<const u32&>(source.z);
}
}

// @decomp va=0x140890140 symbol=MoveScriptMover_140890140 status=cleaned name=MoveScriptMover subsys=client_entities
extern "C" void MoveScriptMover_140890140(Mover* self,const Vec* destination,float duration,float lead,float tail)
{
    if (self->physicsMovement)
    {
        Warning_1408DDB70("This function is not valid with physics-movement script movers.\n");
        return;
    }
    if (!self->local)
    {
        Warning_1408DDB70("Client script can only call this on client-created script movers.\n");
        return;
    }
    if (!ValidTimes_14088FDD0(duration,lead,tail))
        return;
    if (!IsFinite_1401F9060(destination))
    {
        Warning_1408DDB70("Destination isn't finite (%g, %g, %g)\n",
                         static_cast<double>(destination->x),static_cast<double>(destination->y),static_cast<double>(destination->z));
        return;
    }
    constexpr float low = -131072.0f, high = 131072.0f;
    if (!IsFinite_1401F9060(destination) ||
        !(destination->x >= low) || !(high >= destination->x) ||
        !(destination->y >= low) || !(high >= destination->y) ||
        !(destination->z >= low) || !(high >= destination->z))
    {
        Warning_1408DDB70("Destination is outside max range of %g (%g, %g, %g)\n",65536.0,
                         static_cast<double>(destination->x),static_cast<double>(destination->y),static_cast<double>(destination->z));
        return;
    }

    self->mode = 2;
    Copy(self->startOrigin,*self->table->GetOrigin(self));
    Globals* globals = g_Globals_14171F448;
    reinterpret_cast<u32&>(self->startTime) = reinterpret_cast<const u32&>(globals->time);
    self->endTime = duration + globals->time;
    Copy(self->endOrigin,*destination);
    self->oldFlags = self->movementFlags;
    self->lead = lead;
    static_cast<volatile Mover*>(self)->tail = tail;
    const unsigned handle = static_cast<volatile Mover*>(self)->parent;
    unsigned previous = ~0u;
    if (handle != previous)
    {
        const auto& entry = g_Entities_141F33F58[u16(handle)];
        auto* parent = entry.serial == handle>>16 ? entry.entity : nullptr;
        _ReadWriteBarrier();
        if (parent)
            previous = parent->handle;
    }
    self->oldParent = previous;
    SetParent_14061AE90(self,nullptr,0,0);
    RefreshEntityMode_14088E9C0(self);
}
} // namespace src_m0

// --- Merged from zqsclient_move_script_mover_local.cpp ---
namespace src_m1 {
namespace
{
struct Vec { float x,y,z; };
struct Mover
{
    struct Table
    {
        void* reserved[8];
        const Vec* (*GetOrigin)(Mover*);
    }* table;
    byte pad0[0x158-8];
    Vec origin;
    byte pad2[0x1440-0x164];
    bool local;
    byte pad3[3];
    int mode;
    bool directOrigin;
    byte gap[3];
    Vec startOrigin,endOrigin;
    float startTime,endTime,lead,tail;
    byte pad4[0x1534-0x1474];
    bool physicsMovement;
};
struct Globals { byte pad[0x10]; float time; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    bool ValidTimes_14088FDD0(float,float,float);
    void Warning_1408DDB70(const char*,...);
    void RefreshEntityMode_14088E9C0(Mover*);
}
static DECOMP_NOINLINE bool IsFinite_1401F9060(const Vec* point)
{
    volatile float value;
    value = point->x;
    if ((reinterpret_cast<const volatile unsigned&>(value) & 0x7f800000u) == 0x7f800000u)
        return false;
    value = point->y;
    if ((reinterpret_cast<const volatile unsigned&>(value) & 0x7f800000u) == 0x7f800000u)
        return false;
    value = point->z;
    return (reinterpret_cast<const volatile unsigned&>(value) & 0x7f800000u) != 0x7f800000u;
}
static FORCEINLINE void Copy(Vec& dest,const Vec& source)
{
    reinterpret_cast<u32&>(dest.x) = reinterpret_cast<const u32&>(source.x);
    reinterpret_cast<u32&>(dest.y) = reinterpret_cast<const u32&>(source.y);
    reinterpret_cast<u32&>(dest.z) = reinterpret_cast<const u32&>(source.z);
}
}

// @decomp va=0x14088ff10 symbol=MoveScriptMoverLocal_14088FF10 status=cleaned name=MoveScriptMoverLocal subsys=client_entities
extern "C" void MoveScriptMoverLocal_14088FF10(Mover* self,const Vec* destination,float duration,float lead,float tail)
{
    if (self->physicsMovement)
    {
        Warning_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
        return;
    }
    if (!self->local)
    {
        Warning_1408DDB70("Client script can only call this on client-created script movers.\n");
        return;
    }
    if (!ValidTimes_14088FDD0(duration,lead,tail))
        return;
    if (!IsFinite_1401F9060(destination))
    {
        Warning_1408DDB70("Destination isn't finite (%g, %g, %g)\n",
                         static_cast<double>(destination->x),static_cast<double>(destination->y),static_cast<double>(destination->z));
        return;
    }
    constexpr float low = -131072.0f, high = 131072.0f;
    if (!IsFinite_1401F9060(destination) ||
        !(destination->x >= low) || !(high >= destination->x) ||
        !(destination->y >= low) || !(high >= destination->y) ||
        !(destination->z >= low) || !(high >= destination->z))
    {
        Warning_1408DDB70("Destination is outside max range of %g (%g, %g, %g)\n",65536.0,
                         static_cast<double>(destination->x),static_cast<double>(destination->y),static_cast<double>(destination->z));
        return;
    }

    const auto direct = self->directOrigin;
    self->mode = 1;
    float z;
    if (direct)
    {
        reinterpret_cast<u32&>(self->startOrigin.x) = reinterpret_cast<const u32&>(self->origin.x);
        reinterpret_cast<u32&>(self->startOrigin.y) = reinterpret_cast<const u32&>(self->origin.y);
        _ReadWriteBarrier();
        z = self->origin.z;
    }
    else
    {
        const auto* origin = self->table->GetOrigin(self);
        reinterpret_cast<u32&>(self->startOrigin.x) = reinterpret_cast<const u32&>(origin->x);
        reinterpret_cast<u32&>(self->startOrigin.y) = reinterpret_cast<const u32&>(origin->y);
        z = origin->z;
    }
    static_cast<volatile Vec&>(self->startOrigin).z = z;
    _ReadWriteBarrier();
    Globals* globals = g_Globals_14171F448;
    reinterpret_cast<u32&>(self->startTime) = reinterpret_cast<const u32&>(globals->time);
    self->endTime = duration + globals->time;
    Copy(self->endOrigin,*destination);
    self->lead = lead;
    self->tail = tail;
    RefreshEntityMode_14088E9C0(self);
}
} // namespace src_m1

// --- Merged from zqsclient_weapon_owner_poses.cpp ---
namespace src_m2 {
// ---------------------------------------------------------------------------
// Client view-model poses driven by the weapon and its owner.
// ---------------------------------------------------------------------------

namespace WeaponPoses
{
struct Header { byte pad[0x134]; int count; };
struct VirtualModel { byte pad[0x60]; int count; };
struct Studio
{
    void *vt;
    Header *header;
    VirtualModel *model;
    FORCEINLINE int Count()
    {
        if (!model)
            return header ? header->count : 0;
        return model->count;
    }
};
struct Pose { int name,flags; float start,end; };
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct Player
{
    byte pad[0x1a44];
    int elapsed;
    byte pad2[0x262c-0x1a48];
    int state;
    byte pad3[0x2698-0x2630];
    float oneHand,pitch,yaw;
    byte pad4[0x2815-0x26a4];
    bool fast;
};
struct Entry { void *entity; unsigned serial; byte pad[20]; };
struct Weapon
{
    struct Table
    {
        void* beforePlayer[0x550 / sizeof(void*)];
        Player* (*GetPlayer)(Weapon*);
        void* beforeType[(0x598 - 0x558) / sizeof(void*)];
        bool (*IsWeapon)(Weapon*);
    } *vt;
    byte pad[0x1300 - sizeof(void*)];
    unsigned playerHandle;
    byte pad2[0x1a0c - 0x1304];
    unsigned flags;
};
struct ViewModel
{
    byte pad[16];
    Renderable render;
    byte pad2[0x10e0-24];
    Studio *studio;
    byte pad3[0x1338-0x10e8];
    Weapon *weapon;
    byte pad4[0x1378-0x1340];
    int ads,crouch,oneHand,pitch,yaw,charge;
    FORCEINLINE Studio *GetStudio();
};
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    void UpdateStudio_1407CA870(ViewModel*);
    Pose *GetPose_14033DD80(Studio*,int);
    float Ads_140865D90(Player*);
    float Charge_140A50AA0(void*);
    void SetPose_1405FA340(ViewModel*,Studio*,int,float);
}
FORCEINLINE Studio *ViewModel::GetStudio()
{
    if (!studio && render.vt->GetModel(&render))
        UpdateStudio_1407CA870(this);
    return studio;
}
static FORCEINLINE float Smooth(float t)
{
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    return (3.0f - 2.0f*t) * (t*t);
}
static DECOMP_NOINLINE float Crouch_140869500(Player *player)
{
    switch (player->state)
    {
    case 1: return 1.0f - Smooth(player->elapsed / (player->fast ? 200.0f : 400.0f));
    case 2: return 1.0f;
    case 3: return Smooth(player->elapsed / 200.0f);
    default: return 0.0f;
    }
}
static FORCEINLINE void *Resolve(unsigned value)
{
    if (value == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[(u16)value];
    return entry.serial == value >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x14062e610 symbol=UpdateWeaponPoses_14062E610 status=cleaned name=UpdateWeaponPoses subsys=client_entities
extern "C" void UpdateWeaponPoses_14062E610(ViewModel *self)
{
    Studio *studio = self->GetStudio();
    if (!studio)
        return;
    auto* owner = static_cast<Weapon*>(Resolve(self->weapon->playerHandle));
    Player* player = owner ? owner->vt->GetPlayer(owner) : nullptr;
    if (player)
    {
        int index = self->crouch;
        if (index >= 0)
            SetPose_1405FA340(self,studio,index,Crouch_140869500(player));
        if (self->oneHand >= 0)
            SetPose_1405FA340(self,studio,self->oneHand,player->oneHand);
        if (self->pitch >= 0)
            SetPose_1405FA340(self,studio,self->pitch,player->pitch);
        if (self->yaw >= 0)
            SetPose_1405FA340(self,studio,self->yaw,player->yaw);
        index = self->charge;
        if (index >= 0)
            SetPose_1405FA340(self,studio,index,Charge_140A50AA0(self->weapon));
        if (self->ads >= 0)
        {
            index = self->ads;
            Studio *model = self->GetStudio();
            float low,high;
            if (model && index >= 0 && index < model->Count())
            {
                Pose *pose = GetPose_14033DD80(model,index);
                low = pose->start;
                high = pose->end;
            }
            else
            {
                low = 0.0f;
                high = 1.0f;
            }
            float value = Ads_140865D90(player);
            float t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value),_mm_set_ss(low)));
            t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t),_mm_set_ss(high)));
            SetPose_1405FA340(self,studio,self->ads,t);
        }
    }
    else if (self->ads >= 0)
    {
        float value;
        if (owner && owner->vt->IsWeapon(owner))
        {
            Weapon* weapon = owner->vt->IsWeapon(owner) ? owner : nullptr;
            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(weapon->flags >> 12)) & 1)
            {
                value = 1.0f;
                goto fallbackPose;
            }
        }
        value = 0.0f;
    fallbackPose:
        SetPose_1405FA340(self,studio,self->ads,value);
    }
}
}
} // namespace src_m2

// --- Merged from zqui_hud_clamp_ellipse.cpp ---
namespace src_m3 {
namespace
{
extern "C" const __m128 g_Sign_141312B70;
extern "C" const __m128 g_Quarter_141312C50;
extern "C" const __m128 g_Eighth_1415BD340;
extern "C" const __m128d C15_1415BDE20, C13_1415BD6C0, C11_1415BDE90, C9_1415BD890;
extern "C" const __m128d C7_1415BDEA0, C5_1415BD8A0, C3_1415BDEC0, C1_1415BD8D0;
}

static DECOMP_NOINLINE __m128 Atan2Turns_1402FE780(const float* input)
{
    __m128 y = _mm_loadu_ps(input);
    __m128 x = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(y), 0x4e));
    __m128 signY = _mm_and_ps(g_Sign_141312B70, y);
    __m128 sign = _mm_xor_ps(_mm_and_ps(g_Sign_141312B70, x), signY);
    x = _mm_xor_ps(sign, x);
    __m128d t = _mm_cvtps_pd(_mm_div_ps(_mm_sub_ps(y, x), _mm_add_ps(x, y)));
    __m128d t2 = _mm_mul_pd(t, t);
    __m128d t4 = _mm_mul_pd(t2, t2);
    __m128d t8 = _mm_mul_pd(t4, t4);
    __m128d a = _mm_add_pd(_mm_mul_pd(C15_1415BDE20, t2), C13_1415BD6C0);
    __m128d b = _mm_add_pd(_mm_mul_pd(C11_1415BDE90, t2), C9_1415BD890);
    __m128d c = _mm_add_pd(_mm_mul_pd(C7_1415BDEA0, t2), C5_1415BD8A0);
    __m128d d = _mm_add_pd(_mm_mul_pd(C3_1415BDEC0, t2), C1_1415BD8D0);
    __m128d hi = _mm_add_pd(_mm_mul_pd(a, t4), b);
    __m128d lo = _mm_add_pd(_mm_mul_pd(c, t4), d);
    __m128d value = _mm_mul_pd(_mm_add_pd(_mm_mul_pd(hi, t8), lo), t);
    __m128 angle = _mm_sub_ps(_mm_cvtpd_ps(value), g_Eighth_1415BD340);
    return _mm_add_ps(_mm_xor_ps(angle, sign), _mm_xor_ps(g_Quarter_141312C50, signY));
}

namespace
{
struct Vector { float x, y, z; };

static FORCEINLINE __m128 AtanPair(float y, float x)
{
    __m128 arguments = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
    return Atan2Turns_1402FE780(reinterpret_cast<const float*>(&arguments));
}

static FORCEINLINE float Degrees(__m128 turns)
{
    return _mm_cvtss_f32(turns) * 6.2831854820251465f * 57.295780181884766f;
}

static FORCEINLINE float Abs(float value)
{
    return static_cast<float>(fabs(static_cast<double>(value)));
}
}

static DECOMP_NOINLINE void VectorsToAngles_14042C710(const Vector* forward, const Vector* up, Vector* angles)
{
    const float fy = forward->y;
    const float fx = forward->x;
    const float uz = up->z;
    const float uy = up->y;
    const float cx = uy * forward->z - uz * fy;
    const float cy = fx * uz - up->x * forward->z;
    const float cz = up->x * fy - fx * uy;
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fy * fy + fx * fx)));
    if (horizontal > 0.001f)
    {
        angles->y = Degrees(AtanPair(fy, fx));
        const __m128 pitch = AtanPair(-forward->z, horizontal);
        angles->x = Degrees(pitch);
        const float rollTerm = cy * fx - cx * fy;
        const float scale = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(Abs(cz)), _mm_set_ss(Abs(rollTerm))));
        float roll = 0.0f;
        if (scale != 0.0f)
            roll = Degrees(AtanPair(cz, rollTerm));
        angles->z = roll;
    }
    else
    {
        const float scale = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(Abs(cx)), _mm_set_ss(Abs(cy))));
        float yaw = 0.0f;
        if (scale != 0.0f)
            yaw = Degrees(AtanPair(-cx, cy));
        angles->y = yaw;
        angles->x = Degrees(AtanPair(-forward->z, horizontal));
        angles->z = 0.0f;
    }
}

extern "C" float Atan2_1412003A4(float, float);
extern "C" float Cos_141200FF0(float);
extern "C" float Sin_141203360(float);

// @decomp va=0x14098e650 symbol=Hud_ClampEllipse_14098E650 status=cleaned name=Hud::ClampToScreenEllipse subsys=hud_and_rui
extern "C" float Hud_ClampEllipse_14098E650(const Vector* forward, const Vector* direction, int* x, int* y, int width, int height, float scaleX, float scaleY)
{
    Vector up = { 0, 0, 1 };
    Vector view, target;
    VectorsToAngles_14042C710(forward, &up, &view);
    VectorsToAngles_14042C710(direction, &up, &target);
    float pitch = view.x + target.x;
    if (pitch < -75.0f)
        pitch = -75.0f;
    else if (pitch > 75.0f)
        pitch = 75.0f;
    pitch *= 2.0f;
    float yaw = view.y - target.y;
    if (yaw < 0)
        yaw += 360.0f;
    float angle = Atan2_1412003A4(pitch, 150.0f) * 57.2957763671875f;
    if (yaw > 30.0f && yaw < 330.0f) {
        angle = Atan2_1412003A4(pitch, yaw - 180.0f) * 57.2957763671875f;
    } else if (yaw >= 330.0f) {
        angle -= ((yaw - 360.0f + 30.0f) / 30.0f) * (90.0f + angle);
    } else {
        angle = (180.0f - angle - 270.0f) * (yaw / 30.0f) + 270.0f;
    }
    float radians = angle * 0.01745329238474369f;
    int cx = width / 2;
    *x = cx + int(Cos_141200FF0(radians) * (cx * scaleX));
    int cy = height / 2;
    *y = cy - int(Sin_141203360(radians) * (cy * scaleY));
    return angle;
}
} // namespace src_m3

// --- Merged from zqui_listener.cpp ---
namespace src_m4 {
// Client UI: computes listener basis vectors and updates Miles 3D audio listener state.
struct Vector { float x, y, z; };
namespace
{
extern "C" __m128 TwoOverPi_1415BD5A0, HalfPiHi_1415BD8E0, HalfPiMid_1415BDD50, HalfPiLo_1415BDD40;
extern "C" __m128i LowBit_1415BCD60, SecondBit_1415BCDB0;
extern "C" __m128 Cos8_1415BD1F0, Cos6_1415BDD70, Cos4_1415BD2D0, Cos2_1415BDE00, One_141312BB0;
extern "C" __m128 Sin7_1415BDD60, Sin5_1415BD280, Sin3_1415BDDD0;


static FORCEINLINE void SinCos(__m128 x, __m128& sine, __m128& cosine)
{
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(TwoOverPi_1415BD5A0, x));
    __m128 q = _mm_cvtepi32_ps(quadrant);
    __m128 even = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(LowBit_1415BCD60, quadrant), _mm_setzero_si128()));
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(SecondBit_1415BCDB0, quadrant), 30));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiHi_1415BD8E0, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiMid_1415BDD50, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiLo_1415BDD40, q));
    __m128 x2 = _mm_mul_ps(x, x);
    __m128 c = _mm_add_ps(_mm_mul_ps(Cos8_1415BD1F0, x2), Cos6_1415BDD70);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos4_1415BD2D0);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos2_1415BDE00);
    c = _mm_add_ps(_mm_mul_ps(c, x2), One_141312BB0);
    __m128 s = _mm_add_ps(_mm_mul_ps(Sin7_1415BDD60, x2), Sin5_1415BD280);
    s = _mm_add_ps(_mm_mul_ps(s, x2), Sin3_1415BDDD0);
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, x)), x);
    __m128 signC = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(SecondBit_1415BCDB0, _mm_add_epi32(quadrant, LowBit_1415BCD60)), 30));
    cosine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(c, even), _mm_andnot_ps(even, s)), signC);
    sine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(s, even), _mm_andnot_ps(even, c)), sign);
}
}


static DECOMP_NOINLINE void AngleVectors_14042C3A0(const Vector* a, Vector* forward, Vector* right, Vector* up)
{
    __m128 s, c;
    SinCos(_mm_mul_ps(_mm_set_ps(0.f, a->z, a->y, a->x), _mm_set1_ps(0.0174532925f)), s, c);
    float sp = s.m128_f32[0], sy = s.m128_f32[1], sr = s.m128_f32[2];
    float cp = c.m128_f32[0], cy = c.m128_f32[1], cr = c.m128_f32[2];
    if (forward)
        *forward = {cp*cy, cp*sy, -sp};
    if (right)
        *right = {cr*sy - sr*sp*cy, -cr*cy - sr*sp*sy, -sr*cp};
    if (up)
        *up = {cr*sp*cy + sr*sy, cr*sp*sy - sr*cy, cr*cp};
}

struct ListenerConfig { byte reserved[0x6c]; int disabled; };
struct Listener { Vector position, forward, up; };
extern "C" ListenerConfig* g_ListenerConfig_142334AA8;
extern "C" Listener g_Listener_1655B9BB0;
extern "C" void* g_Miles_1655B96F8;
extern "C" __declspec(dllimport) void MilesQueueListener3DPosition(void*, int, float, float, float);
extern "C" __declspec(dllimport) void MilesQueueListener3DOrientation(void*, int, float, float, float, float, float, float);

// @decomp va=0x140956720 symbol=UpdateListener_140956720 status=cleaned name=UpdateListener subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateListener_140956720(const Vector* position, const Vector* angles)
{
    int disabled = g_ListenerConfig_142334AA8->disabled;
    if (disabled)
        return;
    Vector forward, up;
    AngleVectors_14042C3A0(angles, &forward, reinterpret_cast<Vector*>(static_cast<uintptr_t>(disabled)), &up);
    Listener& listener = g_Listener_1655B9BB0;
    listener.position.x = position->x;
    listener.position.y = position->y;
    listener.position.z = position->z;
    listener.forward.x = forward.x;
    listener.forward.y = forward.y;
    listener.forward.z = forward.z;
    listener.up.x = up.x;
    listener.up.y = up.y;
    listener.up.z = up.z;
    MilesQueueListener3DPosition(g_Miles_1655B96F8, 0, listener.position.x, listener.position.y, listener.position.z);
    MilesQueueListener3DOrientation(g_Miles_1655B96F8, 0, listener.forward.x, listener.forward.y,
        listener.forward.z, listener.up.x, listener.up.y, listener.up.z);
}
} // namespace src_m4

namespace src_m0
{
extern "C" bool HasAction_1405F5580(u8*);
extern "C" void UpdateBase_1407D73F0(u8*, void*);
extern "C" void UpdateAction_140743C10(void*, void*);
extern "C" void FinishAction_1405F5D00(u8*);
extern "C" bool CheckState_14084CE00(u8*);

// @decomp va=0x1407edac0 symbol=UpdateEntityAction_1407EDAC0 status=cleaned name=UpdateEntityAction subsys=animation
extern "C" DECOMP_NOINLINE void UpdateEntityAction_1407EDAC0(u8* self, void* data)
{
    using GetOrigin = const Vec* (*)(u8*);
    const Vec* pos = (*reinterpret_cast<GetOrigin**>(self))[0x40 / 8](self);
    if (IsFinite_1401F9060(pos) &&
        pos->x >= -65536.0f && pos->x <= 65536.0f &&
        pos->y >= -65536.0f && pos->y <= 65536.0f &&
        pos->z >= -65536.0f && pos->z <= 65536.0f)
    {
        if (HasAction_1405F5580(self))
        {
            UpdateAction_140743C10(*reinterpret_cast<void**>(self + 0xb88), data);
            FinishAction_1405F5D00(self);
            if (CheckState_14084CE00(self) && !self[0x1041])
                self[0x1041] = 1;
        }
        else
            UpdateBase_1407D73F0(self, data);
    }
    else
    {
        using Release = void (*)(u8*);
        (*reinterpret_cast<Release**>(self + 0x18))[2](self + 0x18);
    }
}
}
