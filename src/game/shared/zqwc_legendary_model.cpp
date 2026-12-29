// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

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


