// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zqwc_fallback.cpp ---
namespace src_m0 {
// Resets a weapon to its fallback/idle activity state when owner or ammo constraints prevent continuation.

extern "C" byte* g_WeaponGlobals_14D4EC368;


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

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}
struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetState_141007750(byte*, int);
extern "C" bool TryActivity_14101B220(byte*, int);
extern "C" float Duration_14100F5F0(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void ResetActivity_1410078B0(byte*);
extern "C" int AmmoType_14101DA20(byte*);
extern "C" int AmmoCount_14101DD30(byte*, int);
extern "C" void Notify_141001430(byte*);
extern "C" void SetFinish_140E85E50(byte*, float);
extern "C" bool CheckPool_14101E070(byte*);
extern "C" bool CanAct_14101DFA0(byte*);
extern "C" bool StartActivity_1410087B0(byte*, bool, bool);

using Change = void (*)(void*, byte*);
static FORCEINLINE void SetFlag(byte* self, int offset, byte value)
{
    if (self[offset] != value)
    {
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, self + offset);
        self[offset] = value;
    }
}

template<class T>
static FORCEINLINE void SetValue(byte* self, int offset, T value)
{
    if (Field<T>(self, offset) != value)
    {
        Changed(self);
        Field<T>(self, offset) = value;
    }
}

// @decomp va=0x141007ad0 symbol=Fallback_141007AD0 status=cleaned name=Fallback subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Fallback_141007AD0(byte* self, bool force)
{
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    if (!owner)
        return false;
    if (Field<int>(self, 0x1234) == 1 && !force)
        return true;
    if (owner[0x499])
        return false;
    SetTime(self, 0x1230, 0.f);
    ResetActivity_1410078B0(self);
    if (self[0x1961] && Field<float>(self, 0x1ca4) == 0.f && !(Field<float>(self, 0x1d58) > 0.f))
        SetFlag(self, 0x1294, 1);
    if (Field<int>(self, 0x1ac8) > 0 && !AmmoCount_14101DD30(self, AmmoType_14101DA20(self)) && Field<unsigned>(self, 0x1224) > 0)
        SetFlag(self, 0x129d, 0);
    SetValue<byte>(self, 0x1530, 1);
    SetValue<byte>(self, 0x1531, 0);
    SetFlag(self, 0x1297, 0);
    byte* flag = self + 0x12ac;
    if (*flag)
    {
        auto* field = reinterpret_cast<Change**>(flag - 0x54);
        (*field)[0](field, flag);
        *flag = 0;
    }
    SetValue<byte>(self, 0x1240, 0);
    self[0x29e4] = 0;
    SetValue(self, 0x123c, 0);
    if (force)
    {
        Notify_141001430(self);
        return true;
    }

    bool active = false;
    if (self[0x129c])
        active = TryActivity_14101B220(self, 0x1c4);
    byte* player = Resolve(Field<unsigned>(self, 0x11f0));
    using IsPlayer = bool (*)(byte*);
    if (!player || !Field<IsPlayer*>(player, 0)[0x2e8 / 8](player))
        player = nullptr;
    if (player && player[0x6d24] && unsigned(Field<int>(self, 0x2750)) - 1 > 4 && !self[0x1dbc])
    {
        active = TryActivity_14101B220(self, 0x1c2);
        if (!active)
            return true;
    }
    else if (!active)
    {
        if (!self[0x129b])
            active = TryActivity_14101B220(self, 0x1c3);
        if (!active)
            active = TryActivity_14101B220(self, 0x1c1);
    }
    float duration = 0.f;
    if (active)
        duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
    SetFlag(self, 0x129b, 1);
    SetFlag(self, 0x129c, 0);
    SetFinish_140E85E50(self, duration + Field<float>(g_WeaponGlobals_14D4EC368, 0x28));
    SetState_141007750(self, 1);
    Notify_141001430(self);
    if (Field<int>(self, 0x1ac8) > 0 && !CheckPool_14101E070(self) && CanAct_14101DFA0(self) &&
        unsigned(Field<int>(self, 0x2750)) - 1 > 4)
        StartActivity_1410087B0(self, player && player[0x6d24], false);
    return true;
}
} // namespace src_m0

// --- Merged from zqwc_finish_activity.cpp ---
namespace src_m1 {
// Clears activity timers, invokes finish callbacks, and transitions the weapon to its next animation.

extern "C" byte* g_WeaponGlobals_14D4EC368;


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

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}
namespace
{
struct ScriptArg
{
    union { void* object; bool value; float real; int number; };
    int pad;
    union { int type; struct { short flags; short tag; }; };
};
struct Random
{
    void (**methods)(Random*, int);
};
}
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(byte*);
extern "C" void InvokeCallback_141055BF0(void*, void*, ScriptArg*, int, ScriptArg*, void*);


struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" int g_StageSeed_14172CA94;
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16))) ? entry.entity : nullptr;
}

struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
extern "C" float SequenceDuration_140CC5940(byte*, byte*, int);
extern "C" void SetFinish_140E85E50(byte*, float);
extern "C" void Reset_1410078B0(byte*);
extern "C" bool CanUpdate_14100EF00(byte*);
extern "C" void Update_141009AB0(byte*);
extern "C" float Rate_14101BE50(byte*);
extern "C" bool IsSelected_140B52D20(void*, byte*);
extern "C" void Select_141008170(byte*, bool);

// @decomp va=0x14100b7c0 symbol=FinishActivity_14100B7C0 status=cleaned name=FinishActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FinishActivity_14100B7C0(byte* self)
{
    SetTime(self, 0x1230, 0.f);
    Reset_1410078B0(self);
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    if (Field<void*>(self, 0x16e8))
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_StageSeed_14172CA94, 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        ScriptArg arg;
        void* handle = ScriptHandle_140B5EB70(self);
        arg.flags = 0;
        arg.tag = 35;
        arg.object = handle;
        void* vmachine = g_ScriptVM_14D4EA680;
        void* callback = Field<void*>(self, 0x16e8);
        InvokeCallback_141055BF0(vmachine, callback, &arg, 1, nullptr, nullptr);
    }
    if (self[0x1d66] && Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x1568) && CanUpdate_14100EF00(self))
    {
        if (self[0x1570] != 1)
        {
            Changed(self);
            self[0x1570] = 1;
        }
        Update_141009AB0(self);
        if (self[0x1570])
        {
            Changed(self);
            self[0x1570] = 0;
        }
    }
    float now = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    float rate = Rate_14101BE50(self);
    float delay = rate != 0.f ? 1.f / rate : 0.f;
    SetFinish_140E85E50(self, delay + Field<float>(self, 0x180c) + now);
    int sequence = Field<int>(self, 0xfe0);
    if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
        LoadModel_140B4F170(self);
    byte* model = Field<byte*>(self, 0xfd8);
    if (!model || !Field<void*>(model, 8))
        model = nullptr;
    SetTime(self, 0x1230, SequenceDuration_140CC5940(self, model, sequence) + now);
    SetTime(self, 0x11f4, now);
    SetTime(self, 0x1568, now);
    if (unsigned(Field<int>(self, 0x2750)) - 1 <= 4 && owner)
    {
        using Inventory = void* (*)(byte*);
        if (IsSelected_140B52D20(Field<Inventory*>(owner, 0)[0xa58 / 8](owner), self))
            Select_141008170(self, true);
    }
}
} // namespace src_m1

// --- Merged from zqwc_fire_event.cpp ---
namespace src_m2 {
// Resolves muzzle attachment position and angles, consumes ammo, and triggers a weapon fire event.

extern "C" byte* g_WeaponGlobals_14D4EC368;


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
} // namespace src_m2

// --- Merged from zqwc_geometry_create.cpp ---
namespace src_m3 {
namespace GeometryCreate
{
template<class T> FORCEINLINE T& Field(byte* p,size_t n)
{
    return *reinterpret_cast<T*>(p+n);
}
struct Allocator
{
    virtual void Reserved();
    virtual byte* Allocate(size_t);
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
FORCEINLINE byte* Allocate(size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538->Allocate(size);
}

extern "C" byte* g_Physics_1417242E8;
extern "C" byte* g_Materials_14D413E20;
extern "C" byte* CreateBody_140AA5BB0(byte*);
extern "C" byte g_ObjectTable_1414BE298[];
extern "C" byte g_SpaceTable_1414BDF10[];
extern "C" float g_Time_165710400;
extern "C" void InitGeom_140A81060(byte*,byte*,int);
extern "C" void Attach_140A811D0(byte*,byte*);
extern "C" byte* g_Bounds_141723888;
extern "C" void Reset_140F6A260(byte*);
extern "C" void FreeNode_140F6C360(byte*,int);

static DECOMP_NOINLINE int Update_140AA3070(void*,byte* handle)
{
    int index = Field<int>(handle,0);
    byte* bounds = g_Bounds_141723888;
    if (unsigned(index) > 1023 || Field<u16>(bounds,0x3e81e + 2*index)!=0xfffe)
        return -2;
    byte* sweep = bounds + 0x41020;
    byte* node = sweep + 0x2e48 + index*0xb8;
    for (int axis=0; axis<3; ++axis)
    {
        for (int end=0; end<2; ++end)
        {
            byte* edge = node + end*0x50;
            byte*& next = Field<byte*>(edge,0x28+8*axis);
            byte*& prev = Field<byte*>(edge,0x10+8*axis);
            if (prev)
                Field<byte*>(prev,0x28+8*axis) = next;
            else
                Field<byte*>(sweep,0x2d90+8*axis) = next;
            if (!end || next)
                Field<byte*>(next,0x10+8*axis) = prev;
        }
    }
    Reset_140F6A260(node);
    FreeNode_140F6C360(sweep,index);
    index = Field<int>(handle,0);
    Field<u16>(bounds,0x3e81e + 2*index) = Field<u16>(bounds,0x3e81c);
    --Field<int>(bounds,0x3e818);
    Field<u16>(bounds,0x3e81c) = u16(index);
    Field<byte*>(bounds,0x3f020+8*Field<int>(handle,0)) = nullptr;
    Field<int>(handle,0) = -1;
    return 1;
}
extern "C" void InvalidateGeometrySpace_140A816D0(byte*);
extern "C" void Configure_140A889B0(byte*,void*,void*,int,bool);
extern "C" void UnlinkBody_140AA66A0(byte*);
extern "C" void Destroy_140A87FA0(byte*);

FORCEINLINE void SetBits(byte* geometry,size_t off,int bits)
{
    if (Field<int>(geometry,off) != bits)
    {
        Update_140AA3070(geometry,geometry+0x14);
        InvalidateGeometrySpace_140A816D0(geometry);
        Field<int>(geometry,off) = bits;
    }
}

// @decomp va=0x140a8a090 symbol=CreateGeometry_140A8A090 status=cleaned name=CreateGeometry subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* CreateGeometry_140A8A090(byte* source, void* position, void* angles)
{
    byte* body = CreateBody_140AA5BB0(Field<byte*>(g_Physics_1417242E8,0x10));
    if (!body)
        return nullptr;
    byte* object = Allocate(0xa0);
    if (object)
    {
        Field<byte* volatile>(object,0) = g_ObjectTable_1414BE298;
        Field<byte* volatile>(object,0x70) = nullptr;
        Field<byte* volatile>(object,0x78) = nullptr;
        Field<byte* volatile>(object,0x80) = nullptr;
        Field<volatile int>(object,0x88) = 0;
    }
    else
        object = nullptr;
    Field<byte*>(object,0x10) = nullptr;
    Field<int>(object,0x28) = 0;
    Field<int>(object,0x2c) = 0;
    Field<short>(object,0x24) = 0;
    Field<short>(object,0x20) = 0;
    Field<void(*)(byte*,byte*)>(Field<byte*>(object,0),0x68)(object,source);
    Field<void(*)(byte*,const char*)>(Field<byte*>(object,0),0x78)(object,"");
    Allocator* alloc = g_Allocator_14D40B538;
    Field<short>(object,0x22) = 0;
    Field<int>(object,0x90) = 0;
    Field<int>(object,0x94) = 0;
    _ReadWriteBarrier();
    Field<byte>(object,0x98) = 0;
    Field<byte>(object,0x99) = 0;
    Field<float>(object,0x9c) = g_Time_165710400 - 1.f/60.f;
    Field<unsigned>(body,0x40) |= 0x800;
    if (!alloc)
    {
        alloc = GetAllocator_140462930();
        g_Allocator_14D40B538 = alloc;
    }
    byte* geometry = alloc->Allocate(0x2e90);
    if (geometry)
    {
        InitGeom_140A81060(geometry,Field<byte*>(g_Physics_1417242E8,0x18),0);
        Field<int>(geometry,0x10) = 7;
        Field<byte*>(geometry,0) = g_SpaceTable_1414BDF10;
    }
    else
        geometry = nullptr;
    Field<byte*>(body,0xd0) = Allocate(8);
    Field<byte*>(Field<byte*>(body,0xd0),0) = geometry;
    Field<int>(body,0xd8) = 1;
    Attach_140A811D0(geometry,body);
    SetBits(geometry,0x114,4);
    SetBits(geometry,0x118,0x10d7);
    Configure_140A889B0(body,position,angles,0,true);
    if (!(Field<int>(body,0x40)&4))
    {
        ++Field<int>(Field<byte*>(body,0),0x48);
        UnlinkBody_140AA66A0(body);
        byte* current = (byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(body)));
        --Field<int>(Field<byte*>(current,0),0x48);
    }
    Field<byte*>(object,8) = body;
    Field<byte*>(body,0x270) = object;
    int index = Field<short>(source,0xa8);
    byte* methods = Field<byte*>(g_Materials_14D413E20,0);
    byte* material = Field<byte*(*)(byte*,int)>(methods,8)(g_Materials_14D413E20,index);
    if (Field<int(*)(byte*,byte*)>(methods,0x60)(g_Materials_14D413E20,material)==1)
    {
        int bits = Field<int(*)(byte*,int)>(Field<byte*>(g_Materials_14D413E20,0),0xf0)(g_Materials_14D413E20,index);
        if (!bits)
        {
            Destroy_140A87FA0(object);
            return nullptr;
        }
        if (bits&0x30)
            bits |= 1;
        if (bits!=Field<int(*)(byte*)>(Field<byte*>(object,0),0x100)(object))
            Field<void(*)(byte*,int)>(Field<byte*>(object,0),0x108)(object,bits);
    }
    else
        Field<void(*)(byte*,int)>(Field<byte*>(object,0),0x108)(object,1);
    return object;
}
}
} // namespace src_m3

// --- Merged from zqwc_legendary_model.cpp ---
namespace src_m4 {
namespace LegendaryModel
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void SetState_140A43910(Weapon*, int);
extern "C" bool Play_140A35C70(Weapon*, int);
extern "C" int Activity_140A57DC0(Weapon*, int);
extern "C" float Duration_140A4C820(Weapon*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


struct Models;
struct Methods
{
    void* pad[2];
    int (*Index)(Models*, const char*);
    void* reserved;
    const char* (*Name)(Models*, int);
};
struct Models { Methods* methods; };
extern "C" Models* g_Models_14D413E20;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void* GetModel_1407DBCC0(Weapon*);
extern "C" Weapon* ViewModel_140678300(byte*, Weapon*);
extern "C" void SetModel_1407DBE00(Weapon*, int);
extern "C" void Update_140A394C0(Weapon*);
extern "C" int Lookup_140A582A0(Weapon*, int);
extern "C" void Sequence_1407C9A70(Weapon*, int);

static FORCEINLINE const char* ModelBase(const char* address)
{
    return reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(address))));
}

static FORCEINLINE int ModelIndex(const char* name)
{
    int model = 0;
    if (name && *name)
    {
        int index = g_Models_14D413E20->methods->Index(g_Models_14D413E20, name);
        model = index < 0 ? 0 : index;
    }
    return model;
}

// @decomp va=0x140a3cf80 symbol=SetLegendaryModel_140A3CF80 status=cleaned name=SetLegendaryModel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetLegendaryModel_140A3CF80(Weapon* self, int index)
{
    if (index >= 8)
    {
        Warning_1408DDB70("Invalid legendary model index. Trying to set model index %d when max is %d.", index, 8);
        return;
    }
    auto* data = self->Field<const char*>(0x16b8);
    self->Field<int>(0x1434) = index;
    self->Field<int>(0x1314) = g_Models_14D413E20->methods->Index(g_Models_14D413E20, data + 0x581d8 + ptrdiff_t(index) * 256);
    if (GetModel_1407DBCC0(self))
    {
        int sequence = 0;
        Weapon* view = nullptr;
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        using Player = byte* (*)(byte*);
        byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
        if (player)
        {
            view = ViewModel_140678300(player, self);
            if (view)
                sequence = view->Field<int>(0xf2c);
        }

        int model = self->Field<int>(0x1434);
        data = ModelBase(self->Field<const char*>(0x16b8));
        const char* name;
        if (model < 0 || !*(name = data + 0x579d8 + _mm_cvtsi128_si64(_mm_cvtsi64_si128(ptrdiff_t(model))) * 256))
            name = ModelBase(data + 0x6e4) + self->Field<u16>(0x2804);
        SetModel_1407DBE00(self, ModelIndex(name));
        Update_140A394C0(self);
        int activity = self->Field<int>(0x132c);
        int selected = Lookup_140A582A0(self, activity);
        if (selected == activity || !Play_140A35C70(self, selected))
            Play_140A35C70(self, activity);
        if (view && sequence)
            Sequence_1407C9A70(view, sequence);
    }
    else
    {
        int id = self->Field<int>(0x1314);
        data = self->Field<const char*>(0x16b8);
        const char* name = id > 0 ? g_Models_14D413E20->methods->Name(g_Models_14D413E20, id) :
            data + 0x6e4 + self->Field<u16>(0x2806);
        SetModel_1407DBE00(self, ModelIndex(name));
    }
}
}
} // namespace src_m4

// --- Merged from zqwc_optics.cpp ---
namespace src_m5 {
// Validates an optic appearance override name/index and updates the weapon bodygroup.

extern "C" byte* g_WeaponGlobals_14D4EC368;

namespace WeaponOptics
{


template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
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

struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
struct Appearance
{
    unsigned count;
    int uiCount;
    int indices[4];
    char name[128];
    char bodygroups[4][128];
    char uiData[4][128];
};
struct Settings
{
    byte prefix[0x45a0];
    unsigned count;
    Appearance appearances[32];
    Appearance overrides[32 * 8];
};
extern "C" const char* WeaponName_140B61E30(byte*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int Slot_140B545F0(byte*, byte*);
extern "C" int FindGroup_140B4F470(byte*, const char*);
extern "C" void SetGroup_140B4F520(byte*, int, int);
extern "C" void Refresh_141001EF0(byte*);
extern "C" void Update_140B69A90(byte*, byte*, Settings*, byte*);

// @decomp va=0x141001ff0 symbol=SetOpticAppearanceOverride_141001FF0 status=cleaned name=SetOpticAppearanceOverride subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetOpticAppearanceOverride_141001FF0(byte* self, const char* name, int index)
{
    if (!name || !name[0])
    {
        Warning_1408DDB70("Setting optic appearance override for weapon \"%s\". Optic appearance name is not valid.", WeaponName_140B61E30(self));
        return;
    }
    if (unsigned(index) + 1 > 32)
    {
        Warning_1408DDB70("Setting optic appearance override for weapon \"%s\", for optic appearance \"%s\". Override index [%d] is out of range [%d to %d]. %d is used to clear the override.", WeaponName_140B61E30(self), name, index, 0, 32, -1);
        return;
    }
    Settings* settings = Field<Settings*>(self, 0x15a8);
    int found = -1;
    for (unsigned i = 0; i < settings->count; ++i)
    {
        if (!strcmp(name, settings->appearances[i].name))
        {
            found = i;
            break;
        }
    }
    if (found < 0)
    {
        Warning_1408DDB70("Setting optic appearance override for weapon \"%s\", for optic appearance \"%s\". Optic appearance with the given name Not found in the weapon file", WeaponName_140B61E30(self), name, index);
        return;
    }
    Appearance* previous;
    if (index == -1)
        previous = &settings->overrides[size_t(found) * 8 + Field<int>(self, 0x15a0)];
    else
    {
        Appearance* replacement = &settings->overrides[size_t(found) * 8 + index];
        if (strcmp(name, replacement->name))
        {
            Warning_1408DDB70("Setting optic appearance override for weapon \"%s\", for optic appearance \"%s\". The override at that index( name: \"%s\" ) does not have the same name as the override you are trying to set. Make sure the override for that index has been set up for the weapon type.", WeaponName_140B61E30(self), name, replacement->name);
            return;
        }
        previous = &settings->appearances[found];
    }
    reinterpret_cast<int*>(self + 0x15f4)[found] = index;
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    int slot = Slot_140B545F0(owner + 0x1688, self);
    byte* view = unsigned(slot) < 3 ? Resolve(reinterpret_cast<unsigned*>(owner + 0x6390)[slot]) : nullptr;
    for (unsigned i = 0; i < previous->count; ++i)
    {
        if (!previous->bodygroups[i][0])
            continue;
        if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
            LoadModel_140B4F170(self);
        byte* model = Field<byte*>(self, 0xfd8);
        if (!model || !Field<void*>(model, 8))
            continue;
        int group = FindGroup_140B4F470(self, previous->bodygroups[i]);
        if (group < 0)
            continue;
        if (view)
            SetGroup_140B4F520(view, group, 0);
        SetGroup_140B4F520(self, group, 0);
    }
    Refresh_141001EF0(self);
    Update_140B69A90(view, self, settings, self + 0x17e0);
}
}
} // namespace src_m5

// --- Merged from zqwc_play_activity.cpp ---
namespace src_m6 {
// Resolves a weapon activity to a sequence (with fallback) and starts playback for the specified duration.

extern "C" byte* g_WeaponGlobals_14D4EC368;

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

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}
struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
extern "C" float SequenceDuration_140CC5940(byte*, byte*, int);

template<class T>
static FORCEINLINE void SetValue(byte* self, int offset, T value)
{
    if (Field<T>(self, offset) != value)
    {
        Changed(self);
        Field<T>(self, offset) = value;
    }
}
extern "C" int FindSequence_140CC53A0(byte*, int);
extern "C" void SetSequence_140B488B0(byte*, int);
extern "C" void Invalidate_140B5DFD0(byte*, int);
extern "C" void StopSequence_140CCCCA0(byte*);
extern "C" void Refresh_140B4E700(byte*);

// @decomp va=0x140ffcd40 symbol=PlayActivity_140FFCD40 status=cleaned name=PlayActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayActivity_140FFCD40(byte* self, int activity, float time)
{
    int index = Field<int>(self, 0x1324);
    if ((index < 0 || !Field<byte*>(self, 0x15a8)[0x578a4 + size_t(index) * 256]) && !Field<short>(self, 0x2776))
        return;
    int sequence = FindSequence_140CC53A0(self, activity);
    if (sequence == -1)
    {
        activity = 0x1d4;
        sequence = FindSequence_140CC53A0(self, activity);
        if (sequence == -1)
            return;
    }
    if (sequence >= 0)
        SetSequence_140B488B0(self, sequence);
    SetValue(self, 0x121c, activity);
    if (Field<float>(self, 0xfe4) != 0.f)
    {
        Field<float>(self, 0xfe4) = 0.f;
        Invalidate_140B5DFD0(self, 8);
        StopSequence_140CCCCA0(self);
    }
    if (time > 0.f)
    {
        if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
            LoadModel_140B4F170(self);
        byte* model = Field<byte*>(self, 0xfd8);
        if (!model || !Field<void*>(model, 8))
            model = nullptr;
        SetTime(self, 0xff4, SequenceDuration_140CC5940(self, model, sequence) / time);
        StopSequence_140CCCCA0(self);
        SetTime(self, 0xff4, _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(Field<float>(self, 0xff4)), _mm_set_ss(12.f))));
    }
    else
        SetTime(self, 0xff4, 1.f);
    StopSequence_140CCCCA0(self);
    Refresh_140B4E700(self);
}
} // namespace src_m6

// --- Merged from zqwc_reload.cpp ---
namespace src_m7 {
// Validates ammo capacity and state flags before initiating a weapon reload sequence.

extern "C" byte* g_WeaponGlobals_14D4EC368;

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

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}
namespace
{
struct ScriptArg
{
    union { void* object; bool value; float real; int number; };
    int pad;
    union { int type; struct { short flags; short tag; }; };
};

}
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(byte*);
extern "C" void InvokeCallback_141055BF0(void*, void*, ScriptArg*, int, ScriptArg*, void*);

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetState_141007750(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

using Change = void (*)(void*, byte*);
static FORCEINLINE void SetFlag(byte* self, int offset, byte value)
{
    if (self[offset] != value)
    {
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, self + offset);
        self[offset] = value;
    }
}
extern "C" int AmmoType_14101DA20(byte*);
extern "C" int AmmoCount_14101DD30(byte*, int);
extern "C" void* g_CheckReload_141726238;
extern "C" void* g_Reload_141729868;
extern "C" void OnStage_14100EF90(byte*);
extern "C" void Stop_14100B790(byte*);
extern "C" void Prepare_14100E810(byte*);
extern "C" bool CanStart_14101AB30(byte*);
extern "C" bool TryReload_14100DD30(byte*, bool, byte, int);
extern "C" void Animate_14100E1C0(byte*, bool);

// @decomp va=0x14100de00 symbol=Reload_14100DE00 status=cleaned name=Reload subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Reload_14100DE00(byte* self)
{
    SetFlag(self, 0x1297, 0);
    SetFlag(self, 0x12a1, 1);
    SetFlag(self, 0x12a2, 1);
    if (!Field<int>(self, 0x12ec) && !self[0x129e])
        SetFlag(self, 0x129f, 0);
    if (!self[0x266c])
        return false;
    if (unsigned(Field<int>(self, 0x2750)) - 1 <= 4 ||
        !AmmoCount_14101DD30(self, AmmoType_14101DA20(self)))
        return false;
    int capacity = Field<int>(self, 0x1ac8);
    bool empty = false;
    int missing = 0;
    if (capacity > 0)
    {
        int count = Field<int>(self, 0x1224);
        missing = capacity - count;
        if (!count || (self[0x129f] && Field<int>(self, 0x12ec)) || self[0x1296])
            empty = true;
    }
    if (!missing)
        return false;

    void* check = g_CheckReload_141726238;
    ScriptArg args[3];
    if (check)
    {
        byte* player = Resolve(Field<unsigned>(self, 0x11f0));
        using IsPlayer = bool (*)(byte*);
        if (!player || !Field<IsPlayer*>(player, 0)[0x2e8 / 8](player))
            player = nullptr;
        args[0].type = 0x60000;
        args[0].value = true;
        args[1].object = ScriptHandle_140B5EB70(player);
        args[1].flags = 0;
        args[1].tag = 35;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, check, &args[1], 1, &args[0], nullptr);
        if (!args[0].value)
            return false;
    }
    OnStage_14100EF90(self);
    if (self[0x1cce] && Field<float>(self, 0x1544) == 1.f)
        return false;
    Stop_14100B790(self);
    Prepare_14100E810(self);
    SetTime(self, 0x154c, 0.f);
    SetState_141007750(self, 10);
    bool value = CanStart_14101AB30(self);
    byte* flag = self + 0x12a0;
    if (*flag != value)
    {
        auto* field = reinterpret_cast<Change**>(flag - 0x48);
        (*field)[0](field, flag);
        *flag = value;
    }
    byte mode = self[0x1c8a];
    if (empty && TryReload_14100DD30(self, true, mode, Field<int>(self, 0x12ec)))
        SetFlag(self, 0x129f, 1);
    else
        TryReload_14100DD30(self, false, mode, Field<int>(self, 0x12ec));
    Animate_14100E1C0(self, true);
    if (!Field<int>(self, 0x12ec))
    {
        float now = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
        if (Field<float>(self, 0x12f8) != now)
        {
            auto* field = &Field<Change*>(self, 0x1258);
            (*field)[0](field, self + 0x12f8);
            Field<float>(self, 0x12f8) = now;
        }
    }
    if (g_Reload_141729868)
    {
        void* handle = ScriptHandle_140B5EB70(self);
        args[2].flags = 0;
        args[2].tag = 35;
        args[2].object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, g_Reload_141729868, &args[2], 1, nullptr, nullptr);
    }
    return true;
}
} // namespace src_m7
