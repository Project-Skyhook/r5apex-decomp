// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponUpdate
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


extern "C" void Base_1407C8F70(Weapon*);
extern "C" bool Update_140A41450(Weapon*, Weapon*);
extern "C" void Finalize_14085AA60(Weapon*, Weapon*);
extern "C" bool Active_140A50FE0(Weapon*);
extern "C" void SetActive_140A50ED0(Weapon*, bool);
extern "C" bool Advance_140A3DEB0(Weapon*, Weapon*);
extern "C" bool Adjust_140A3E410(Weapon*, Weapon*);
extern "C" bool Complete_140A3DA70(Weapon*, Weapon*);
extern "C" bool CanPlay_140A393D0(Weapon*);
extern "C" int Lookup_140A582A0(Weapon*, int);
extern "C" bool Play_140A35C70(Weapon*, int);

static FORCEINLINE float EffectiveTime(Weapon* self)
{
    float time = Time();
    if ((self->Field<int>(0x18a4) > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        time = self->Field<float>(0x1310);
    return time;
}

static FORCEINLINE void Decay(Weapon* self, int offset)
{
    float& value = self->Field<float>(offset);
    if (value > 0.f)
    {
        float amount = self->Field<float>(0x2028) * *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x30);
        value = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value - amount), _mm_set_ss(0.f)));
    }
}

// @decomp va=0x140a3dfb0 symbol=WeaponUpdate_140A3DFB0 status=cleaned name=WeaponUpdate subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponUpdate_140A3DFB0(Weapon* self)
{
    using Get = Weapon* (*)(Weapon*);
    Weapon* owner = reinterpret_cast<Weapon*>(Resolve(self->Field<unsigned>(0x1300)));
    Weapon* player = owner ? owner->Field<Get*>(0)[0x550 / 8](owner) : nullptr;
    if (EffectiveTime(self) >= self->Field<float>(0x202c) + self->Field<float>(0x1388))
    {
        Decay(self, 0x1380);
        Decay(self, 0x1384);
    }
    Base_1407C8F70(self);
    if (Update_140A41450(self, player))
        return;
    if (self->Field<byte>(0x1349))
        goto finalize;
    if (self->Field<int>(0x1344) == 11)
    {
        if (Time() >= self->Field<float>(0x1308))
        {
finalize:
            self->Field<byte>(0x1349) = 1;
            Finalize_14085AA60(player, self);
        }
        return;
    }
    unsigned slot = self->Field<unsigned>(0x29c0);
    bool busy = (player->Field<byte>(0x1751) & byte(1 << byte(slot))) || player->Field<int>(0x1724);
    if (!busy)
    {
        Weapon* inventory = player->Field<Get*>(0)[0x850 / 8](player);
        auto* other = reinterpret_cast<Weapon*>(Resolve((&inventory->Field<unsigned>(0x44))[slot]));
        busy = other && other->Field<int>(0x1354) != -1 && (other->Field<byte>(0x1364) & 4);
    }
    if (busy && !self->Field<byte>(0x1349))
    {
        int state = self->Field<int>(0x1344);
        if ((state == 2 || state == 4 || state == 11) && player->Field<int>(0x2c90) != 4 && self->Field<float>(0x1340) > Time())
            return;
        if (self->Field<int>(0x1328) != 541 && Active_140A50FE0(self))
            SetActive_140A50ED0(self, false);
        return;
    }
    if (Advance_140A3DEB0(player, self) || Adjust_140A3E410(self, player))
        return;
    if (self->Field<int>(0x1344) == 21 && !(Time() >= self->Field<float>(0x1308)))
        return;
    if (Complete_140A3DA70(player, self))
        return;
    if (self->Field<int>(0x132c) == 6 &&
        (self->Field<int>(0x1328) != 6 || self->Field<int>(0xf2c) != self->Field<int>(0x1324)) && CanPlay_140A393D0(self))
    {
        int activity = self->Field<int>(0x1328);
        int selected = Lookup_140A582A0(self, activity);
        if (selected == activity || !Play_140A35C70(self, selected))
            Play_140A35C70(self, activity);
    }
}
}
