// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"
struct Session { void* methods; void* store; int action; };
extern int (*g_actions_141306FE8[])(void*, int);

// @decomp va=0x14039c610 symbol=ImeEditSession_Invoke status=matched name=ImeEditSession::DoEditSession subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int ImeEditSession_Invoke(Session* self, int cookie)
{
    if (!self->store)
        return 0;
    return g_actions_141306FE8[self->action](self->store, cookie);
}
