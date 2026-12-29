// Server CAI_DynamicLinkController vector cleanup helper.
#include "game/shared/entity_release.h"

#include "tier1/utl_buffer_purge.h"

extern "C" void DestroyBase_140CE49C0(void*);

// @decomp va=0x140f37d20 symbol=CAI_DynamicLinkController_ReleaseVector_140F37D20 status=cleaned name=CAI_DynamicLinkController::ReleaseVector subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_DynamicLinkController_ReleaseVector_140F37D20(u8* self, unsigned flags)
{
    auto& storage = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0xb10);
    *reinterpret_cast<int*>(self + 0xb28) = 0;
    BufferCleanup::Purge(storage);
    BufferCleanup::Purge(storage);
    DestroyBase_140CE49C0(self);
    FreeEntity(self, flags, 0xb50);
    return self;
}
