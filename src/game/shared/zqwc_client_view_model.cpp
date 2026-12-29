// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponViewModel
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
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}



extern "C" void BaseUpdate_1405F81D0(Weapon*, int);
extern "C" byte* g_Clients_16570C5C0;
extern "C" bool InFirst_1407D48A0(Weapon*);
extern "C" int g_Allocating_14D4138EC;
extern "C" void* Alloc_14061E330(int);
extern "C" Weapon* Construct_14062C860(void*, Weapon*);
extern "C" void Release_1405FA430(byte*);
extern "C" void SetModel_1407DBE00(Weapon*, int);
extern "C" void Create_140A3D190(Weapon*);
extern "C" bool g_Release_14D41277E;
extern "C" bool Check_140A5BF30(Weapon*);
extern "C" void Refresh_140620230(Weapon*);

static FORCEINLINE bool HasOwner(const unsigned& handle)
{
    if (handle == ~0u)
        return 0;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) && entry.entity;
}

// @decomp va=0x140a3a3e0 symbol=ViewModelUpdate_140A3A3E0 status=cleaned name=ViewModelUpdate subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ViewModelUpdate_140A3A3E0(Weapon* view, int update)
{
    BaseUpdate_1405F81D0(view, update);
    auto* owner = reinterpret_cast<Weapon*>(Resolve(view->Field<unsigned>(0x12e8)));
    bool needed = false;
    using Check = bool (*)(Weapon*);
    if (owner && owner->Field<Check*>(0)[0x598 / 8](owner))
    {
        Weapon* player = owner->Field<Check*>(0)[0x598 / 8](owner) ? owner : nullptr;
        if (g_Clients_16570C5C0[s64(player->Field<int>(0x1a34)) * 0x1ac8 + 0x95c] &&
            (!view->Field<Weapon*>(0x16a0)->Field<int>(0x264) ||
             InFirst_1407D48A0(reinterpret_cast<Weapon*>(reinterpret_cast<byte*>(view) - 0x18))))
            needed = true;
    }
    Weapon* self = reinterpret_cast<Weapon*>(reinterpret_cast<byte*>(view) - 0x18);
    int model;
    if (!HasOwner(view->Field<unsigned>(0x12e8)) && view->Field<int>(0x1308))
        model = view->Field<int>(0x12fc) > 0 ? view->Field<int>(0x12fc) : view->Field<int>(0x1308);
    else
        model = view->Field<int>(0x12fc) > 0 ? view->Field<int>(0x12fc) : view->Field<int>(0x1300);
    Weapon*& child = view->Field<Weapon*>(0x2a68);
    int index = view->Field<int>(0x141c);
    if ((view->Field<short>(0x90) != model || needed) &&
        ((index >= 0 && view->Field<byte*>(0x16a0)[s64(index) * 256 + 0x581d8]) || view->Field<u16>(0x27ee)))
    {
        if (!child)
        {
            ++g_Allocating_14D4138EC;
            void* memory = Alloc_14061E330(0x13c0);
            Weapon* created = memory ? Construct_14062C860(memory, self) : nullptr;
            --g_Allocating_14D4138EC;
            view->Field<Weapon* volatile>(0x2a68) = created;
            if (view->Field<byte>(0xfd8))
                created->Field<byte>(0xff0) = 1;
        }
    }
    else if (child)
    {
        Release_1405FA430(&child->Field<byte>(0x18));
        child = nullptr;
    }
    int id = view->Field<int>(0x1420);
    Weapon*& secondary = view->Field<Weapon*>(0x63d8);
    if (id >= 0)
    {
        if (secondary)
        {
            if (secondary->Field<short>(0xa8) != id)
                SetModel_1407DBE00(secondary, id);
        }
        else
            Create_140A3D190(self);
    }
    else if (secondary)
    {
        using Release = void (*)(byte*);
        if (g_Release_14D41277E)
            secondary->Field<Release*>(0x18)[2](&secondary->Field<byte>(0x18));
        secondary = nullptr;
    }
    if (update == 1 || !owner || !owner->Field<byte>(0x98e))
        view->Field<byte>(0x976) = 1;
    if (child)
        child->Field<byte>(0x1300) = 1;
    view->Field<int>(0x2a64) = view->Field<int>(0x1318);
    if (view->Field<byte>(0x7e4) && !Check_140A5BF30(self))
        Refresh_140620230(self);
}
}


