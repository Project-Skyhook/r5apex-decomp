// @decomp-flags /fp:precise /d2SSAOptimizer-
// Wave 8 server_and_world (< 400 B) exact match: save/restore block header writer.

#include "tier0/platform.h"

namespace AgS2HSaveHeaders
{
// @decomp va=0x140c11f70 symbol=CSaveRestoreBlockSet_WriteSaveHeaders_140C11F70 status=cleaned name=CSaveRestoreBlockSet::vfunc_7 subsys=server_and_world
// Iterates registered save/restore block handlers to write headers relative to the current save buffer offset.
extern "C" DECOMP_NOINLINE void CSaveRestoreBlockSet_WriteSaveHeaders_140C11F70(u8* self, u8* pSave, bool bFlag)
{
    s32 base = (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(pSave)))(pSave);
    s32 count = *reinterpret_cast<s32*>(self + 0x40);
    for (s32 i = 0; i < count; ++i)
    {
        void** handlers = *reinterpret_cast<void***>(self + 0x28);
        (*reinterpret_cast<void (**)(u8*, void*, s32, u8*, bool)>(*reinterpret_cast<u8**>(self) + 0x58))(
            self, handlers[i], base, pSave, bFlag);
        count = *reinterpret_cast<s32*>(self + 0x40);
    }
    s32 total = base + *reinterpret_cast<s32*>(self + 0x4c);
    (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(pSave) + 8))(pSave, total);
}

} // namespace AgS2HSaveHeaders
