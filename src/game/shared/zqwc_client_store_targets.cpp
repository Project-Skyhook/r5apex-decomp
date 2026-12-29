// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientSmartTargets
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


extern "C" byte* g_Client_14D415040;
extern "C" const char* Name_1407DC230(Weapon*);
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140a55060 symbol=StoreSmartTargets_140A55060 status=matched name=StoreSmartTargets subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StoreSmartTargets_140A55060(Weapon* self)
{
    if (!self->Field<byte>(0x1448))
    {
        Error_1408DDB70("Can only store smart ammo targets while the smart ammo system is enabled\n");
        return;
    }
    if (!self->Field<byte>(0x7fc))
    {
        using Check = bool (*)(byte*);
        if (!(*reinterpret_cast<Check**>(g_Client_14D415040))[0x7e8 / 8](g_Client_14D415040))
            Error_1408DDB70("Can't store smart ammo targets on nonpredicted weapon (%s)\n", Name_1407DC230(self));
        return;
    }
    for (int i = 0; i < 8; ++i)
    {
        const unsigned& handle = self->Field<unsigned>(0x145c + i * 4);
        byte* target;
        if (handle == ~0u)
            target = nullptr;
        else
        {
            const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
            target = entry.serial == (handle >> 16) ? entry.entity : nullptr;
            _ReadWriteBarrier();
            if (target && self->Field<float>(0x147c + i * 4) < 1.f)
                target = nullptr;
        }
        unsigned& stored = self->Field<unsigned>(0x153c + i * 4);
        if (Resolve(stored) != target)
        {
            if (target)
                stored = *reinterpret_cast<unsigned*>(target + 8);
            else
                stored = ~0u;
        }
    }
}
}


