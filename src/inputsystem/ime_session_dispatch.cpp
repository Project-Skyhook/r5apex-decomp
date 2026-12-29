// Win32 TSF IME edit session dispatch helper
#include "tier0/platform.h"
struct Session { void* methods; void* store; int action; };
extern int (*g_actions_141306FE8[])(void*, int);

// @decomp va=0x14039c610 symbol=ImeEditSession_Invoke status=cleaned name=ImeEditSession::DoEditSession subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int ImeEditSession_Invoke(Session* self, int cookie)
{
    if (!self->store)
        return 0;
    return g_actions_141306FE8[self->action](self->store, cookie);
}
