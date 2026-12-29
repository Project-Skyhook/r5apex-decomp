// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponRelease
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


extern "C" bool g_Predict_1423312E8;
extern "C" bool g_First_1423312F8;
extern "C" void ClientIdle_140A439B0(Weapon*);
extern "C" void ReleaseEffects_140A4A080(Weapon*);
extern "C" void Clear_140A46B10(Weapon*);
extern "C" float Charge_140A50AA0(Weapon*);
extern "C" bool Fire_140A45380(Weapon*);
extern "C" float Delay_140A58FB0(Weapon*);
extern "C" void Studio_1407CA870(Weapon*);
extern "C" float SequenceTime_1401D6100(byte*, int, float*);
extern "C" bool IsActive_1407CF1D0(void*, Weapon*);
extern "C" void ClientSelect_140A440A0(Weapon*, bool);

static FORCEINLINE float Duration(Weapon* self, int sequence)
{
    using Model = void* (*)(void*);
    if (!self->Field<byte*>(0x10e0) && self->Field<Model*>(0x10)[11](&self->Field<Model*>(0x10)))
        Studio_1407CA870(self);
    byte* studio = self->Field<byte*>(0x10e0);
    if (studio)
    {
        byte* group = *reinterpret_cast<byte**>(studio + 0x10);
        int count = !group ? *reinterpret_cast<int*>(*reinterpret_cast<byte**>(studio + 8) + 0xc0) :
            *reinterpret_cast<int*>(group + 0x20);
        if (sequence < count && sequence >= 0)
            return SequenceTime_1401D6100(studio, sequence, &self->Field<float>(0xf34));
    }
    return 0.1f;
}

// @decomp va=0x140a46bb0 symbol=ClientRelease_140A46BB0 status=cleaned name=ClientRelease subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientRelease_140A46BB0(Weapon* self)
{
    if (!g_Predict_1423312E8 || g_First_1423312F8)
    {
        if (!self->Field<byte>(0x3969))
            return;
        self->Field<byte>(0x3969) = 0;
        if (self->Field<byte>(0x1df7))
            ReleaseEffects_140A4A080(self);
    }
    if (g_Predict_1423312E8)
    {
        self->Field<float>(0x1340) = 0.f;
        ClientIdle_140A439B0(self);
    }
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Get = byte* (*)(byte*);
    if (owner)
    {
        byte* player = (*reinterpret_cast<Get**>(owner))[0x550 / 8](owner);
        if (!player)
        {
            const unsigned& handle = *reinterpret_cast<unsigned*>(owner + 0x124);
            if (handle == ~0u)
                goto resolved;
            const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
            player = entry.serial == (handle >> 16) ? entry.entity : nullptr;
            _ReadWriteBarrier();
            if (!player)
                goto resolved;
        }
        if (player[0x3a93])
            Clear_140A46B10(self);
    }
resolved:
    if (!g_Predict_1423312E8)
        return;
    if (self->Field<byte>(0x1df6) && Time() >= self->Field<float>(0x1678) &&
        (!self->Field<byte>(0x1d5f) || !(Charge_140A50AA0(self) < 1.f)))
    {
        self->Field<byte>(0x1680) = 1;
        Fire_140A45380(self);
        self->Field<byte>(0x1680) = 0;
    }
    float now = Time();
    float end = now + Delay_140A58FB0(self);
    float next = self->Field<float>(0x130c);
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x130c) = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), _mm_set_ss(self->Field<float>(0x1308))));
    float duration = Duration(self, self->Field<int>(0xf2c));
    self->Field<float>(0x1304) = now;
    self->Field<float>(0x1678) = now;
    self->Field<float>(0x1340) = now + duration;
    if (unsigned(self->Field<int>(0x27e0)) - 1 <= 4 && owner &&
        IsActive_1407CF1D0((*reinterpret_cast<Get**>(owner))[0x848 / 8](owner), self))
        ClientSelect_140A440A0(self, true);
}
}


