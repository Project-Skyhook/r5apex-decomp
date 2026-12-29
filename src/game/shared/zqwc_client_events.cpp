// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponEvents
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


struct SavedTags
{
    int count;
    byte* state;
};
struct Event { byte data[52]; };
struct TimedEvent
{
    double start;
    Event event;
};
extern "C" double Now_140466C00();
extern "C" void Clear_140A5DF00(Weapon*);
extern "C" void SaveTags_14086FEA0(byte*, SavedTags*, Weapon*);
extern "C" void Trigger_1406814B0(byte*, int, int);
extern "C" void PlayEvent_140A3FC40(Weapon*, Event*);

// @decomp va=0x140a5e110 symbol=ClientEvents_140A5E110 status=cleaned name=ClientEvents subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientEvents_140A5E110(Weapon* self)
{
    if (self->Field<byte>(0x3204) && Now_140466C00() > self->Field<double>(0x3208) + double(0.1f))
    {
        Clear_140A5DF00(self);
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        using Player = bool (*)(byte*);
        if (owner && (*reinterpret_cast<Player**>(owner))[0x4b8 / 8](owner))
        {
            SavedTags saved;
            SaveTags_14086FEA0(owner, &saved, self);
            Trigger_1406814B0(owner, self->Field<int>(0x29c0) ? 3 : 2, (self->Field<unsigned>(0x3210) >> 14) & 1023);
            if (saved.state)
                *reinterpret_cast<int*>(saved.state + 0x12c) = saved.count;
            if (self->Field<byte>(0xff0))
            {
                int index = self->Field<int>(0x24e4);
                int activity = unsigned(index) - 1 <= 2 && self->Field<byte>(0x29e2 + index) ? 468 + index : 468;
                int selected = Activity_140A57DC0(self, activity);
                if (selected == 468 || !Play_140A35C70(self, selected))
                    Play_140A35C70(self, 468);
                selected = Activity_140A57DC0(self, 499);
                if (selected == 499 || !Play_140A35C70(self, selected))
                    Play_140A35C70(self, 499);
            }
        }
        self->Field<byte>(0x3204) = 0;
        return;
    }
    if (self->Field<int>(0x2abc))
    {
        auto& record = (&self->Field<TimedEvent>(0x2ac0))[self->Field<int>(0x2ab8)];
        double start = record.start;
        double baseline = self->Field<float>(0x29fc);
        double delay = (*reinterpret_cast<u16*>(record.event.data + 0x1e) & 8191) * 0.0001f;
        if (Now_140466C00() >= start && delay + baseline < Now_140466C00())
        {
            int next = (self->Field<int>(0x2ab8) + 1) % 16;
            --self->Field<int>(0x2abc);
            self->Field<int>(0x2ab8) = next;
            if (&record.event)
                PlayEvent_140A3FC40(self, &record.event);
        }
    }
    for (int i = 0; i < self->Field<int>(0x2ec0); ++i)
        PlayEvent_140A3FC40(self, &self->Field<Event>(0x2ec4) + i);
    self->Field<int>(0x2ec0) = 0;
}
}


