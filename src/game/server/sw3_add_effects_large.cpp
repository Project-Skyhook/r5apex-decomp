// Server add player effects.
#include <intrin.h>
namespace AddedEffects
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct Player
{
    struct Methods { void* pad[223]; void (*Changed)(Player*, unsigned*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0xc8 - 0x5a];
    unsigned effects;
    char gap2[0xd8 - 0xcc];
    unsigned state;
    char gap3[0x234 - 0xdc];
    unsigned flags;
    char gap4[0x328 - 0x238];
    Collision collision;
    char gap5[0x4a8 - 0x354];
    unsigned count;
    void Set(unsigned& field, unsigned value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            field = value;
        }
    }
};
extern void SetSolidFlags_140B72A90(Collision*, unsigned);
extern void AddEffects_140B59DB0(Player*, int);
inline void AddSolidFlags(Collision* collision, unsigned flags)
{
    SetSolidFlags_140B72A90(collision, collision->flags | flags);
}
}
using namespace AddedEffects;

// @decomp va=0x140dc64e0 symbol=AddPlayerEffects status=cleaned name=AddPlayerEffects subsys=server_and_world
extern "C" void AddPlayerEffects(Player* self)
{
    AddSolidFlags(&self->collision, 4);
    AddEffects_140B59DB0(self, 32);
    AddEffects_140B59DB0(self, 4);
    self->Set(self->count, self->count + 1);
    unsigned flags = self->flags | 0x8000u;
    if (self->flags != flags)
    {
        self->methods->Changed(self, &self->flags);
        self->flags = flags;
    }
    self->Set(self->state, self->state | 0x100u);
}
