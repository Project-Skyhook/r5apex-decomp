// Server detach linked player.
// @decomp-flags /fp:precise
#include <intrin.h>
namespace PlayerDetachParent
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Entity { void* methods; unsigned handle; char gap[0x58 - 0xc]; short index; };
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x2f8 - 0x5a];
    int type, attachment;
    char gap2[0x1704 - 0x300];
    int mode;
    float time;
    char gap3[2];
    bool blocked;
    char gap4[0x633c - 0x170f];
    Handle owner;
    char gap5[0x6914 - 0x6340];
    int state;
    char gap6[0x6d44 - 0x6918];
    bool enabled, linked;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
    template<class T>
    void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
};
extern void Reset_140DC5320(Player*, bool);
extern void Update_140B55190(Player*, bool);
extern void Release_140B468C0(Entity*);
extern void Detach_140F937B0(Entity*);
extern void SetParent_140CE6680(Player*, Entity*, int, int);
extern void Finish_140DDCF50(Player*);
}
using namespace PlayerDetachParent;

// @decomp va=0x140ddc5d0 symbol=DetachLinkedPlayer status=cleaned name=DetachLinkedPlayer subsys=server_and_world
extern "C" void DetachLinkedPlayer(Player* self, bool keep)
{
    Reset_140DC5320(self, keep);
    if (!keep)
    {
        if (!self->blocked)
        {
            bool sameTime = self->time == -1;
            if (self->mode || !sameTime)
            {
                self->Set(self->mode, 0);
                self->Set(self->time, -1.0f);
                Update_140B55190(self, false);
            }
        }
        Entity* owner = self->owner.Get();
        if (owner)
        {
            Detach_140F937B0(owner);
        }
    }
    self->Set(self->enabled, false);
    self->Set(self->linked, false);
    int attachment = 0;
    if (!self->type)
        attachment = self->attachment;
    SetParent_140CE6680(self, nullptr, 0, attachment);
    Finish_140DDCF50(self);
    self->Changed();
    self->state = 0;
}
