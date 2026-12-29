// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Validates ammo capacity and state flags before initiating a weapon reload sequence.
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


