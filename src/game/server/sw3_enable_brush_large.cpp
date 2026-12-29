// Server enable brush.
#include <intrin.h>
namespace BrushVisibility
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct Physics
{
    struct Methods
    {
        void* pad[2];
        bool (*IsMoveable)(Physics*);
        void* gap[6];
        void (*EnableCollisions)(Physics*, bool);
        void* gap2[13];
        void (*Wake)(Physics*);
    };
    Methods* methods;
};
struct Brush
{
    struct Methods { void* pad[223]; void (*Changed)(Brush*, unsigned*); };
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
    char gap5[0x3b8 - 0x354];
    Physics* physics;
    char gap6[0xb10 - 0x3c0];
    int solidity;
    int disabled;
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
extern void Update_140D649B0(Brush*);
inline void RemoveSolidFlags(Collision* collision, unsigned flags)
{
    SetSolidFlags_140B72A90(collision, collision->flags & ~flags);
}
}
using namespace BrushVisibility;

// @decomp va=0x140d6ad00 symbol=EnableBrush status=cleaned name=EnableBrush subsys=server_and_world
extern "C" void EnableBrush(Brush* self)
{
    if (static_cast<unsigned char>(~(self->effects >> 5)) & 1)
        return;
    if (self->solidity != 1)
        RemoveSolidFlags(&self->collision, 4);
    if (self->effects & 32)
        self->Set(self->effects, self->effects & ~32u);
    _InterlockedAnd16(&gpGlobals_14D4EC368->edicts->flags[self->index], ~64);
    Update_140D649B0(self);
    Physics* obj = self->physics;
    if (obj)
    {
        obj->methods->EnableCollisions(obj, true);
        if (obj->methods->IsMoveable(obj))
            obj->methods->Wake(obj);
    }
    self->disabled = 0;
}
