// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponModels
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
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


static DECOMP_NOINLINE bool GraceWindow_140A25F50(Weapon* self)
{
    float start = self->Field<float>(0x164c);
    bool active = start > self->Field<float>(0x1650) && start != 0.f;
    if (self->Field<byte>(0x1d5c))
    {
        float duration = self->Field<float>(0x1d34);
        if ((Time() - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}

struct Models;
struct Methods
{
    void* reserved[2];
    int (*Index)(Models*, const char*);
};
struct Models { Methods* methods; };
extern "C" Models* g_Models_14D413E20;
extern "C" byte g_Active_1423312E8;
extern "C" int Find_140A58480(byte*, const char*);
extern "C" void Update_140A394C0(Weapon*);
extern "C" void ClientIdle_140A439B0(Weapon*);
extern "C" void SetModel_1407DBFA0(Weapon*, const char*);
extern "C" bool ClientStart_140A43B60(Weapon*, bool);

static DECOMP_NOINLINE const char* ViewName_140A50E50(Weapon* self)
{
    int index = self->Field<int>(0x1434);
    const char* info = self->Field<const char*>(0x16b8);
    if (index >= 0)
    {
        const char* name = info + ((s64)index << 8) + 0x579d8;
        if (*name)
            return name;
    }
    return info + self->Field<u16>(0x2804) + 0x6e4;
}

static FORCEINLINE bool HasPlayer(Weapon* self)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Check = bool (*)(byte*);
    return owner && (*reinterpret_cast<Check**>(owner))[0x4b8 / 8](owner);
}

// @decomp va=0x140a584f0 symbol=ClientModels_140A584F0 status=matched name=ClientModels subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientModels_140A584F0(Weapon* self)
{
    const char* key = self->Field<const char*>(0x2820);
    self->Field<int>(0x38c8) = key && *key ? Find_140A58480(&self->Field<byte>(0x16c0), key) : -1;

    const char* model = reinterpret_cast<Weapon*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))))->Field<const char*>(0x2870);
    self->Field<int>(0x169c) = model && *model ? g_Models_14D413E20->methods->Index(g_Models_14D413E20, model) : 0;
    if (!self->Field<byte>(0x7fc) || !g_Active_1423312E8)
        return;
    if ((unsigned(self->Field<int>(0x1344)) - 5 <= 1 || GraceWindow_140A25F50(self) || self->Field<byte>(0x1661)) &&
        self->Field<float>(0x1d34) == 0.f)
    {
        self->Field<float>(0x1340) = 0.f;
        Update_140A394C0(self);
        ClientIdle_140A439B0(self);
    }
    float value = self->Field<float>(0x24a0);
    if (self->Field<float>(0x141c) != value)
        value = self->Field<float>(0x249c);
    self->Field<int>(0x1690) = self->Field<int>(0x1bd8);
    self->Field<float>(0x141c) = value;
    int maxAmmo = self->Field<int>(0x1b58);
    if (self->Field<int>(0x1334) > maxAmmo)
        self->Field<int>(0x1334) = maxAmmo > 0 ? maxAmmo : 0;

    const char* info = self->Field<const char*>(0x16b8);
    if (self->Field<u16>(0x2a10) && self->Field<u16>(0x2a10) != self->Field<u16>(0x2804))
    {
        self->Field<u16>(0x2a10) = self->Field<u16>(0x2804);
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        if (owner)
        {
            using Check = bool (*)(byte*);
            if ((*reinterpret_cast<Check**>(owner))[0x4b8 / 8](owner))
            {
                Update_140A394C0(self);
                SetModel_1407DBFA0(self, ViewName_140A50E50(self));
            }
            if (unsigned(self->Field<int>(0x27e0)) - 1 > 4 && self->Field<int>(0x1330) == 2)
                ClientStart_140A43B60(self, false);
        }
    }
    u16 world = self->Field<u16>(0x2806);
    if (self->Field<u16>(0x2a12) != world)
    {
        self->Field<u16>(0x2a12) = world;
        self->Field<int>(0x1318) = g_Models_14D413E20->methods->Index(g_Models_14D413E20, info + 0x6e4 + world);
        if (!HasPlayer(self))
            SetModel_1407DBFA0(self, info + 0x6e4 + world);
    }
    u16 other = self->Field<u16>(0x2808);
    if (self->Field<u16>(0x2a14) != other)
    {
        self->Field<u16>(0x2a14) = other;
        const char* path = info + 0x6e4 + self->Field<u16>(0x2806);
        self->Field<int>(0x131c) = g_Models_14D413E20->methods->Index(g_Models_14D413E20, path);
    }
}
}


