// Server set player link flags.
#include <intrin.h>
namespace LinkFlags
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
    char gap[0x310 - 0x5a];
    Handle target;
    char tail[0x6d44 - 0x314];
    unsigned char enabled, linked;
    void Set(unsigned char& field, unsigned char value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            field = value;
        }
    }
};
extern void Update_140DD4B30(Player*);
}
using namespace LinkFlags;

// @decomp va=0x140dd4800 symbol=SetPlayerLinkFlags status=cleaned name=SetPlayerLinkFlags subsys=server_and_world
extern "C" void SetPlayerLinkFlags(Player* self, int enabled)
{
    self->Set(self->enabled, static_cast<unsigned char>(enabled));
    if (static_cast<unsigned char>(enabled))
    {
        Update_140DD4B30(self);
        if (self->target.Get())
        {
            self->Set(self->linked, true);
            return;
        }
    }
    self->Set(self->linked, false);
}
