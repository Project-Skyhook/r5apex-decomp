// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Resolves muzzle attachment position and angles, consumes ammo, and triggers a weapon fire event.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>


template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}


struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static DECOMP_NOINLINE void Consume_14101CD40(byte* self, unsigned amount)
{
    if (self[0x1af4])
        return;
    unsigned cur = Field<unsigned>(self, 0x1224);
    unsigned next = amount > cur ? 0 : cur - amount;
    if (cur != next)
    {
        Changed(self);
        Field<unsigned>(self, 0x1224) = next;
    }
}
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

struct Vector { float x, y, z; };

static FORCEINLINE float Degrees(float y, float x)
{
    float xy[4] = {y, y, x, x};
    float turns = _mm_cvtss_f32(Atan2Turns_1402FE780(xy));
    float result = turns * 6.28318548f * 180.f / 3.14159274f;
    return result < 0.f ? result + 360.f : result;
}

static DECOMP_NOINLINE void VectorAngles_14042C5D0(const Vector* v, Vector* a)
{
    float pitch, yaw;
    if (v->y == 0.f && v->x == 0.f)
    {
        yaw = 0.f;
        pitch = v->z > 0.f ? 270.f : 90.f;
    }
    else
    {
        yaw = Degrees(v->y, v->x);
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v->x*v->x + v->y*v->y)));
        pitch = Degrees(-v->z, length);
    }
    a->x = pitch;
    a->y = yaw;
    a->z = 0.f;
}

static FORCEINLINE float CurrentTime(byte* self)
{
    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    return time;
}
struct Event
{
    unsigned handle;
    float time;
    int method;
    Vector position;
    Vector direction;
    int command;
    int value;
    int reserved;
    bool mode;
};
struct Matrix { float m[3][4]; };
using Check = bool (*)(byte*);
using Model = byte* (*)(byte*);
using Transform = void (*)(byte*, int, Matrix*);
using Record = void (*)(byte*, int, Vector*, Vector*, int, u16, u16);
extern "C" byte* g_Recorder_14D4EC388;
extern "C" void Begin_140DD6E00(byte*);
extern "C" void End_140DD7210(byte*);
extern "C" byte* GetObject_140FF8BA0(byte*);
extern "C" int Attachment_140FF8B50(byte*);
extern "C" const char* Name_140B61E30(byte*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void Position_14100AA40(byte*, byte*, Vector*, Vector*);
extern "C" void Action_14100A860(byte*, byte*, int, Vector*, Vector*, int);
extern "C" int ModelId_140472500(byte*);
extern "C" int Command_1410099D0(byte*);
extern "C" void Fire_141015250(byte*, Vector*, Vector*, float, float, int, bool);
extern "C" int DispatchEvent_14100B230(byte*, Event*);
extern "C" int AmmoType_14101DA20(byte*);
extern "C" void ConsumePool_14101DC30(byte*, int, int);

// @decomp va=0x14100abe0 symbol=FireEvent_14100ABE0 status=cleaned name=FireEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool FireEvent_14100ABE0(byte* self, int method)
{
    byte* player = Resolve(Field<unsigned>(self, 0x11f0));
    if (!player || !Field<Check*>(player, 0)[0x2e8 / 8](player))
        player = nullptr;
    Begin_140DD6E00(player);
    Vector position, direction;
    if (Resolve(Field<unsigned>(player, 0x6890)) && Field<int>(player, 0x68c0) > 0)
    {
        byte* object = GetObject_140FF8BA0(self);
        object = (byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)object));
        byte* model = object ? Field<Model*>(object, 0)[0x188 / 8](object) : nullptr;
        int attachment = Attachment_140FF8B50(self);
        if (attachment == -1)
        {
            End_140DD7210(player);
            Warning_1408DDB70("Couldn't find attachment to fire from for %s %s", Name_140B61E30(player), Name_140B61E30(self));
            return false;
        }
        Matrix matrix;
        Field<Transform*>(model, 0)[0x920 / 8](model, attachment, &matrix);
        position.x = matrix.m[0][3];
        direction.x = matrix.m[0][0];
        direction.y = matrix.m[1][0];
        direction.z = matrix.m[2][0];
        position.z = matrix.m[2][3];
        position.y = matrix.m[1][3];
    }
    else
        Position_14100AA40(self, player, &position, &direction);
    float dx = direction.x, dy = direction.y, dz = direction.z;
    auto* callbacks = reinterpret_cast<void**>(self + 0x1678);
    if (!callbacks[method] && Field<int>(Field<byte*>(self, 0x15a8), 0x290) != 2)
    {
        if (method >= 4)
            Action_14100A860(player, self, 1, &position, &direction, method);
        End_140DD7210(player);
        return true;
    }
    End_140DD7210(player);
    byte* settings = Field<byte*>(self, 0x15a8);
    int amount = Field<int>(self, 0x1ad8);
    Vector angles;
    VectorAngles_14042C5D0(&direction, &angles);
    u16 type = Field<u16>(settings, 0x268);
    u16 id = ModelId_140472500(self + 0x15b0);
    auto recorder = Field<Record*>(g_Recorder_14D4EC388, 0);
    int slot = Field<short>(player, 0x58);
    recorder[0x6e8 / 8](g_Recorder_14D4EC388, slot - 1, &position, &angles, Command_1410099D0(player), id, type);
    if (!callbacks[method])
        Fire_141015250(self, &position, &direction, 1.f, 1.f, Field<int>(self, 0x19a8), !self[0x1fa4]);
    else
    {
        Event event;
        event.handle = Field<unsigned>(self, 8);
        event.time = CurrentTime(self);
        event.method = method;
        event.position.x = position.x;
        event.position.y = position.y;
        event.position.z = position.z;
        event.direction.x = dx;
        event.direction.y = dy;
        event.direction.z = dz;
        event.mode = true;
        int* command = Field<int*>(player, 0x6578);
        event.command = _mm_cvtsi128_si32(_mm_cvtsi32_si128(!command ? 0 : *command));
        event.value = Field<int>(self, 0x1560);
        amount = DispatchEvent_14100B230(self, &event);
    }
    int count = Field<int>(self, 0x122c);
    if (amount > 0 && count > 0)
    {
        int next = count - 1;
        if (count != next)
        {
            Changed(self);
            Field<int>(self, 0x122c) = next;
        }
    }
    if ((!settings[0x27b] && !self[0x1570]) || unsigned(method) - 4 > 1)
    {
        if (!amount)
        {
            if (self[0x1961] && self[0x1294] != 1)
            {
                using Change = void (*)(void*, byte*);
                auto* field = &Field<Change*>(self, 0x1258);
                (*field)[0](field, self + 0x1294);
                self[0x1294] = 1;
            }
            return false;
        }
        if (amount > 0)
        {
            if (Field<int>(self, 0x1ac8) > 0)
            {
                Consume_14101CD40(self, amount);
                if (unsigned(Field<int>(self, 0x2750)) - 1 <= 4)
                    ConsumePool_14101DC30(self, AmmoType_14101DA20(self), amount);
            }
            else
                ConsumePool_14101DC30(self, AmmoType_14101DA20(self), amount);
        }
    }
    if (method >= 4)
        Action_14100A860(player, self, amount >= 0 ? amount : 0, &position, &direction, method);
    return true;
}




