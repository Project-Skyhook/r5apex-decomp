#include "render_state_record.h"

using namespace QueuedRenderBlock;

// @decomp va=0x1403cb1d0 symbol=RenderRecord_Assign status=cleaned name=RenderRecord_Assign subsys=rendering
extern "C" DECOMP_NOINLINE RenderRecord* RenderRecord_Assign(RenderRecord* dst, const RenderRecord* src)
{
    return AssignRecord(dst, src);
}

// @decomp va=0x1403caf40 symbol=RenderBlockRecord_Assign status=cleaned name=RenderBlockRecord_Assign subsys=rendering
extern "C" DECOMP_NOINLINE RenderBlockRecord* RenderBlockRecord_Assign(RenderBlockRecord* dst, const RenderBlockRecord* src)
{
    return AssignBlock(dst, src);
}
