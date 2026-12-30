// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
#include <intrin.h>
namespace PlayerMode
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern "C" Globals* gpGlobals_14D4EC368;
struct Player
{
    struct Methods { void* pad[223]; void (*Changed)(Player*, unsigned*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0x1704 - 0x5a];
    int mode;
    float time;
    char gap2[2];
    bool blocked;
    char gap3[0x6bd0 - 0x170f];
    int pending;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
struct ConVar { char pad[0x48]; ConVar* parent; char gap[0x1c]; int value; };
extern "C" ConVar* g_Mode_14D4EC390;
extern "C" void SetMode_140DC2CB0(Player*, int);
extern "C" unsigned char GetType_140B550F0(Player*);
extern "C" void Update_140B55190(Player*, bool);

__forceinline void Apply(Player* self, int mode)
{
    bool sameTime = self->time == -1;
    if (self->mode != mode || !sameTime)
    {
        if (self->mode != mode)
        {
            self->Changed();
            self->mode = mode;
        }
        if (self->time != -1)
        {
            self->Changed();
            self->time = -1;
        }
        Update_140B55190(self, true);
    }
}
}
using namespace PlayerMode;

// @decomp va=0x140dc2b30 size=375 symbol=ApplyPendingPlayerMode status=cleaned name=sub_140dc2b30 subsys=server_and_world
extern "C" void ApplyPendingPlayerMode(Player* self)
{
    if (self->pending != 200)
        SetMode_140DC2CB0(self, self->pending);
    else if (g_Mode_14D4EC390->parent->value)
    {
        if (GetType_140B550F0(self) == 3)
        {
            if (!self->blocked)
                Apply(self, 0);
        }
        else
            Apply(self, 1);
    }
    self->pending = 0;
}
