#include "render_task_queue.h"

using namespace RenderTaskQueue;

namespace
{
extern "C" void PresentHide_140406220();
struct DisplayState { u32 data[15]; };
extern "C" DisplayState g_Display_14C1DB068;
extern "C" bool QueueDisplay_1403CAD20(bool, DisplayState);
}

// @decomp va=0x140407330 symbol=SetDisplayActive status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void SetDisplayActive(bool active)
{
    if (active)
    {
        QueueDisplay_1403CAD20(active, g_Display_14C1DB068);
        return;
    }
    Queue(PresentHide_140406220);
    Flush_1403DF090();
}
