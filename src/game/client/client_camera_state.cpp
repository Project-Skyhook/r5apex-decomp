#include "tier0/platform.h"
#include <intrin.h>
#include "game/client/player_view_checks.h"

namespace
{
struct CameraTrack
{
    byte reserved[0x80];
    byte* flags;
};
struct CameraEntity
{
    struct Methods
    {
        void* reserved[0x150 / 8];
        bool (*IsDisabled)(CameraEntity*);
    }* methods;
    byte reserved[0xe0 - 8];
    CameraTrack* first;
    CameraTrack* second;
    byte padding[0xb88 - 0xf0];
    void* camera;
};
}

// @decomp va=0x1405f5580 symbol=HasCamera_1405F5580 status=cleaned name=HasCamera subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasCamera_1405F5580(void* entity)
{
    auto* self = static_cast<CameraEntity*>(entity);
    if (self->methods->IsDisabled(self) || !self->camera || !self->first)
        return false;
    if (self->first->flags[0x84] != 0 || self->second->flags[0x84] != 0)
        return true;
    _ReadBarrier();
    return false;
}
