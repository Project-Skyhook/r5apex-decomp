#include "tier0/platform.h"

extern "C" s32 CBaseAnimating_LookupSeqChecked(u8* self, const char* name); // 0x140b48740

// @decomp va=0x140b487c0 symbol=Method_LookupSequence_140B487C0 status=cleaned name=sub_140b487c0 subsys=particles
extern "C" DECOMP_NOINLINE s32 Method_LookupSequence_140B487C0(u8* self, const char* name)
{
    return CBaseAnimating_LookupSeqChecked(self, name);
}
