// @decomp-flags /fp:precise /d2SSAOptimizer-
// Server entity script binding: offset mode query.
#include "tier0/platform.h"

namespace AgNm1ServerNoSSA
{
struct SqVM
{
    u8 pad00[0x60];
    u8* m_pSharedState; // +0x60
};
} // namespace AgNm1ServerNoSSA

extern "C" bool SqGetEntity_1410586E0(AgNm1ServerNoSSA::SqVM* vm, u8** outEnt);
extern "C" void SqPushStringAlt_141061A50(AgNm1ServerNoSSA::SqVM* vm, const char* s, s32 len);
extern "C" void SqRaiseError_141055B50(u8* ctx, AgNm1ServerNoSSA::SqVM* vm);

// @decomp va=0x140e7be10 symbol=Sq_GetOffsetMode_140E7BE10 status=cleaned name=sub_140e7be10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_GetOffsetMode_140E7BE10(AgNm1ServerNoSSA::SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    const char* s;
    if (ent[0x65a7] != 0)
    {
        if (ent[0x65a8] != 0)
            s = "scriptOffsetClientOnly";
        else
            s = "scriptOffset";
    }
    else
    {
        s = "convar";
    }
    s32 len = -1;
    SqPushStringAlt_141061A50(vm, s, len);
    u8* ss = vm->m_pSharedState;
    if (*reinterpret_cast<s32*>(ss + 0x4438) == 0)
        len = 1;
    else
        SqRaiseError_141055B50(*reinterpret_cast<u8**>(ss + 0x4428), vm);
    return len;
}
