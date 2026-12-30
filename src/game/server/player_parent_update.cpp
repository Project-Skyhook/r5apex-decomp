#include "game/server/entity_handle_cast.h"
#include "game/server/entity_slot_handle.h"
#include "mathlib/vector.h"

namespace
{
using ServerHandles::SlotHandle;
struct Player
{
    byte pad[0x310];
    SlotHandle parent;
    byte gap[0x5e60 - 0x314];
    Vector position;
    byte gap2[0x6114 - 0x5e6c];
    Vector saved;
    byte gap3[0x6578 - 0x6120];
    struct View { Vector angles, position; }* view;
    byte gap4[0x67d4 - 0x6580];
    SlotHandle target;
    byte gap5[12];
    int mode;
};
extern "C" void* GetTarget_140FD89F0(byte*);
extern "C" void RefreshLinks_140DE7370();
extern "C" void SetPosition_140D01340(Player*, Vector*);
extern "C" void ResetView_140BFCD70(Player*);
}

// @decomp va=0x140dd7210 size=384 symbol=CheckPlayerParent_140DD7210 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void CheckPlayerParent_140DD7210(Player* self)
{
    byte* target = ServerHandles::ResolveEntity<byte>(self->target.index);
    if (target && GetTarget_140FD89F0(target))
    {
        target = self->target.Resolve();
        if (!target || !GetTarget_140FD89F0(target) || self->mode != 2)
        {
            target = self->target.Resolve();
            using Query = bool (*)(byte*);
            using GetPlayer = Player* (*)(byte*);
            if (target && (*reinterpret_cast<Query**>(target))[0x310 / 8](target) &&
                (*reinterpret_cast<GetPlayer**>(target))[0x880 / 8](target) != self)
            {
                RefreshLinks_140DE7370();
                SetPosition_140D01340(self, &self->saved);
            }
            return;
        }
    }
    if (self->parent.Resolve<false>())
    {
        RefreshLinks_140DE7370();
        ResetView_140BFCD70(self);
        self->position.x = self->view->position.x;
        self->position.y = self->view->position.y;
        self->position.z = self->view->position.z;
    }
}
