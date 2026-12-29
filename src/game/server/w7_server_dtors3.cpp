// CVScriptServerGameSystem scalar deleting destructor.

#include "tier0/platform.h"

extern "C" void operator_delete_sized(void* p, size_t sz);
extern "C" void GameSystem_Unregister(void* self);
extern "C" void* g_vt_IGameSystemPerFrame;
extern "C" void* g_vt_CVScriptServerGameSystem;

// Unregisters from both game system interfaces and optionally frees 0x20 bytes.
// @decomp va=0x140e51a60 symbol=CVScriptServerGameSystem_ScalarDtor status=cleaned name=CVScriptServerGameSystem::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CVScriptServerGameSystem_ScalarDtor(void** self, u32 flags)
{
    *self = &g_vt_CVScriptServerGameSystem;
    GameSystem_Unregister(self);
    *self = &g_vt_IGameSystemPerFrame;
    GameSystem_Unregister(self);
    if (flags & 1)
        operator_delete_sized(self, 0x20);
    return self;
}
