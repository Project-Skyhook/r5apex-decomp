#include "tier0/platform.h"

namespace
{
struct EngineState
{
    byte pad[8];
    int state8;
    int stateC;
};
extern "C" int InitGame_1402958D0(EngineState*, const char*, int);
extern "C" void Refresh_14024AE00();
}

// @decomp va=0x140296c00 symbol=CEngine_vfunc_1 status=cleaned name=CEngine::Init subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngine_vfunc_1(EngineState* self, bool flag, const char* path)
{
    self->stateC = 1;
    self->state8 = 1;
    if (InitGame_1402958D0(self, path, flag))
    {
        Refresh_14024AE00();
        return true;
    }
    return false;
}
