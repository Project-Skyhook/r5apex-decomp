// Server CTriggerSoundscape vector cleanup helper.
#include "game/shared/entity_release.h"

#include "tier1/utl_buffer_purge.h"

extern "C" void DestroyBase_140E26BD0(void*);

// @decomp va=0x140e08fa0 symbol=CTriggerSoundscape_ReleaseVector_140E08FA0 status=cleaned name=CTriggerSoundscape::ReleaseVector subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CTriggerSoundscape_ReleaseVector_140E08FA0(u8* self, unsigned flags)
{
    auto& storage = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0xd78);
    *reinterpret_cast<int*>(self + 0xd90) = 0;
    BufferCleanup::Purge(storage);
    BufferCleanup::Purge(storage);
    DestroyBase_140E26BD0(self);
    FreeEntity(self, flags, 0xda0);
    return self;
}
