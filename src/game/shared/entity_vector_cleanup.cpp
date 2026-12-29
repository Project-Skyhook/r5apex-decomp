// Source Engine: Vector/scalar deleting destructors for wallrun curve entities.
#include "game/shared/entity_release.h"

#include "tier1/utl_buffer_purge.h"

extern "C" void DestroyBase_140616890(void*);

// @decomp va=0x1409ce970 symbol=C_WallrunCurve_ReleaseVector_1409CE970 status=cleaned name=C_WallrunCurve::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WallrunCurve_ReleaseVector_1409CE970(u8* self, unsigned flags)
{
    auto& storage = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0xa48);
    *reinterpret_cast<int*>(self + 0xa60) = 0;
    BufferCleanup::Purge(storage);
    BufferCleanup::Purge(storage);
    DestroyBase_140616890(self);
    FreeEntity(self, flags, 0xa80);
    return self;
}

extern "C" void DestroyBase_140CE49C0(void*);

// @decomp va=0x140f95ea0 symbol=CWallrunCurve_ReleaseVector_140F95EA0 status=cleaned name=CWallrunCurve::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CWallrunCurve_ReleaseVector_140F95EA0(u8* self, unsigned flags)
{
    auto& storage = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0xb28);
    *reinterpret_cast<int*>(self + 0xb40) = 0;
    BufferCleanup::Purge(storage);
    BufferCleanup::Purge(storage);
    DestroyBase_140CE49C0(self);
    FreeEntity(self, flags, 0xb50);
    return self;
}
