#include "tier1/symbol_lock.h"

// @decomp va=0x140d8f8e0 size=145 symbol=PilotActivityModOps_Restore_140D8F8E0 status=cleaned name=PilotClassActivityModifierSaveRestoreDataOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PilotActivityModOps_Restore_140D8F8E0(u8* self, u16** target, u8* pRestore)
{
    u16* out = *target;
    char buf[1024];
    (*reinterpret_cast<void (**)(u8*, char*, s32, s32)>(*reinterpret_cast<u8**>(pRestore) + 0xa0))(pRestore, buf, sizeof(buf), 0);
    LockSymbolTable(g_SymbolLock_1634F4388);
    u16 modId;
    FindSymbol_140480280(g_SymbolTable_1634F4328, &modId, buf);
    g_SymbolLock_1634F4388.word = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
    *out = modId;
}
