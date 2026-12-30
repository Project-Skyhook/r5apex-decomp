#include "tier0/platform.h"

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

namespace
{
struct DataManager
{
    byte pad[0x80];
    byte lock[0x28];
};
}

// @decomp va=0x1401d7230 symbol=DataManager_Leave_1401D7230 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void DataManager_Leave_1401D7230(DataManager* self)
{
    LeaveCriticalSection(self->lock);
}

// @decomp va=0x1401d7260 symbol=DataManager_Enter_1401D7260 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void DataManager_Enter_1401D7260(DataManager* self)
{
    EnterCriticalSection(self->lock);
}
