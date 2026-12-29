// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /fp:precise /D_ITERATOR_DEBUG_LEVEL=0
// Origin SDK worker thread launch helpers (squirrel_vm).
#include "tier0/platform.h"
#include <thread>

namespace OriginThreadW5K
{
struct Worker
{
    void Run();
};

struct WorkerFn
{
    Worker* w;
    void operator()() const { w->Run(); }
};

extern "C" void KeepLaunch(Worker* w)
{
    std::thread t(WorkerFn{w});
    t.detach();
}
} // namespace OriginThreadW5K

// @decomp va=0x1410a5160 size=390 symbol=??$_Launch@V?$unique_ptr@V?$tuple@UWorkerFn@OriginThreadW5K@@@std@@U?$default_delete@V?$tuple@UWorkerFn@OriginThreadW5K@@@std@@@2@@std@@@std@@YAXPEAU_Thrd_imp_t@@$$QEAV?$unique_ptr@V?$tuple@UWorkerFn@OriginThreadW5K@@@std@@U?$default_delete@V?$tuple@UWorkerFn@OriginThreadW5K@@@std@@@2@@0@@Z status=cleaned name=sub_1410a5160 subsys=squirrel_vm
// @decomp va=0x1410b1800 size=142 symbol=?_Go@?$_LaunchPad@V?$unique_ptr@V?$tuple@UWorkerFn@OriginThreadW5K@@@std@@U?$default_delete@V?$tuple@UWorkerFn@OriginThreadW5K@@@std@@@2@@std@@@std@@UEAAXXZ status=cleaned name=sub_1410b1800 subsys=squirrel_vm
