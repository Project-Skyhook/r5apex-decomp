// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientQueue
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


struct PackedWeaponState
{
    u32 values[7];
    u32 index : 14;
    u32 mode : 2;
    u32 sequence : 13;
    u32 flagA : 1;
    u32 flagB : 1;
    u32 flagC : 1;
    u32 flagD : 1;
    u32 target : 14;
    u32 slot : 11;
    byte state;
    u32 tail[3];
};

static DECOMP_NOINLINE PackedWeaponState* CopyWeaponState_140A5E030(PackedWeaponState* dst, const PackedWeaponState* src)
{
    dst->values[0] = src->values[0];
    dst->values[1] = src->values[1];
    dst->values[2] = src->values[2];
    dst->values[3] = src->values[3];
    dst->values[4] = src->values[4];
    dst->values[5] = src->values[5];
    dst->values[6] = src->values[6];
    dst->index = src->index;
    dst->mode = src->mode;
    dst->sequence = src->sequence;
    dst->flagA = src->flagA;
    dst->flagB = src->flagB;
    dst->flagC = src->flagC;
    dst->flagD = src->flagD;
    dst->target = src->target;
    dst->slot = src->slot;
    dst->state = src->state;
    dst->tail[0] = src->tail[0];
    dst->tail[1] = src->tail[1];
    dst->tail[2] = src->tail[2];
    return dst;
}


struct TimedState
{
    double time;
    PackedWeaponState state;
};
extern "C" byte g_Pending_142342EF0[];
extern "C" byte* g_Delay_142342FF8;
extern "C" void Append_1404D4880(void*, int*);
extern "C" double Now_140466C00();
extern "C" bool Blocked_14066CE30(byte*);

static FORCEINLINE void Register(Weapon* self)
{
    if (self->Field<int>(0x2abc) <= 0 && self->Field<int>(0x2ec0) <= 0 && !self->Field<byte>(0x3204))
    {
        int id = self->Field<int>(8);
        Append_1404D4880(g_Pending_142342EF0, &id);
    }
}

// @decomp va=0x140a3fa80 symbol=QueueState_140A3FA80 status=matched name=QueueState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void QueueState_140A3FA80(Weapon* self, const PackedWeaponState* state)
{
    if (state->sequence)
    {
        if (self->Field<int>(0x2abc) >= 16)
            return;
        Register(self);
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        using Check = bool (*)(byte*);
        bool delayed = owner && (*reinterpret_cast<Check**>(owner))[0x4b8 / 8](owner) && owner[0x3a92] ? !Blocked_14066CE30(owner) : false;
        int& index = self->Field<int>(0x2ab4);
        auto* queue = &self->Field<TimedState>(0x2ac0);
        CopyWeaponState_140A5E030(&queue[index].state, state);
        float delay = delayed ? *reinterpret_cast<float*>(g_Delay_142342FF8 + 0x68) : 0.f;
        double now = Now_140466C00();
        reinterpret_cast<TimedState*>(self)[s64(index) + 0xab].time = delay + now;
        index = (index + 1) % 16;
        ++self->Field<int>(0x2abc);
    }
    else
    {
        int count = self->Field<int>(0x2ec0);
        if (count >= 16)
            return;
        if (self->Field<int>(0x2abc) <= 0 && count <= 0 && !self->Field<byte>(0x3204))
        {
            int id = self->Field<int>(8);
            Append_1404D4880(g_Pending_142342EF0, &id);
            count = self->Field<int>(0x2ec0);
        }
        self->Field<int>(0x2ec0) = count + 1;
        auto* queue = &self->Field<PackedWeaponState>(0x2ec4);
        CopyWeaponState_140A5E030(&queue[count], state);
    }
}
}


