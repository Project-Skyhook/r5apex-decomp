// Server CWindowPane window pane spawn.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* g_Globals_14D4EC368;

struct WindowPane;
struct Methods
{
    void* slots[24];
    void (*precache)(WindowPane*);
    void* gap[0x6f8 / 8 - 25];
    void (*changed)(WindowPane*, unsigned*);
};
struct WindowPane
{
    Methods* methods;
    byte pad[0x58 - 8];
    short index;
    byte gap[0x234 - 0x5a];
    unsigned flags;
    byte base[0x328 - 0x238];
    byte collision[0x3a4 - 0x328];
    int group;
    byte reserved[0x4a4 - 0x3a8];
    byte state;
    byte reserved2[3];
    int field;

    template<class T>
    FORCEINLINE void Set(T& target, const T& value)
    {
        if (target != value)
        {
            if (index != -1)
                _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
            target = value;
        }
    }
};
extern "C" void SetSolid_140B72690(void*, int);
extern "C" void SetMoveType_140CFA4A0(WindowPane*, int, int);
extern "C" void SetModel_140B61AB0(WindowPane*, const char*);
}

// @decomp va=0x140d4d9a0 symbol=WindowPaneSpawn_140D4D9A0 status=cleaned name=CWindowPane::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void WindowPaneSpawn_140D4D9A0(WindowPane* self)
{
    self->methods->precache(self);
    SetSolid_140B72690(self->collision, 0);
    SetMoveType_140CFA4A0(self, 5, 0);
    self->Set(self->state, byte(2));
    unsigned flags = self->flags | 0x800;
    if (self->flags != flags)
    {
        self->methods->changed(self, &self->flags);
        self->flags = flags;
    }
    self->Set(self->field, 0);
    self->Set(self->group, 7);
    SetModel_140B61AB0(self, "models/gibs/glass_shard01.mdl");
}
