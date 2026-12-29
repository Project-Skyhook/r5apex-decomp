// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponReload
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


struct Tags
{
    byte pad[0xe2];
    short tags[37];
    unsigned count;
};
extern "C" int Sequence_1405FA240(Weapon*, int);
extern "C" size_t GetTags_140A25FB0(Weapon*, short*);
extern "C" void* Copy_14119E100(void*, const void*, size_t);
extern "C" void Trigger_1406814B0(byte*, int, int);

// @decomp va=0x140a4bd40 symbol=ClientReload_140A4BD40 status=matched name=ClientReload subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientReload_140A4BD40(Weapon* self, bool notify)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Player = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    float duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
    if (notify)
    {
        int length = _mm_cvttss_si32(_mm_set_ss(duration * 100.f));
        if (self->Field<byte>(0x1d18))
        {
            byte alternate = self->Field<byte>(0x13af);
            int loop = Sequence_1405FA240(self, 523);
            int end = Sequence_1405FA240(self, alternate ? 525 : 524);
            int maximum = self->Field<int>(0x1b58);
            unsigned capacity = maximum <= 0 ? 0 : maximum;
            unsigned ammo = self->Field<unsigned>(0x1334);
            unsigned missing = ammo > capacity ? 0 : capacity - ammo;
            int repeats = missing / self->Field<unsigned>(0x1b80);
            float total = Duration_140A4C820(self, loop) * repeats + duration;
            length = int((Duration_140A4C820(self, end) + total) * 100.f);
        }
        auto* tags = *reinterpret_cast<Tags**>(player + 0x3068);
        size_t previous;
        if (!tags)
        {
            previous = 0;
            tags = nullptr;
        }
        else
        {
            short extra[6] = { -1, -1, -1, -1, -1, -1 };
            size_t count = GetTags_140A25FB0(self, extra);
            previous = tags->count;
            Copy_14119E100(tags->tags + previous, extra, count * sizeof(short));
            tags->count += unsigned(count);
        }
        Trigger_1406814B0(player, self->Field<int>(0x29c0) ? 3 : 2, length);
        if (tags)
            tags->count = unsigned(previous);
    }
    float end = duration + Time();
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x1340) = end;
}
}


