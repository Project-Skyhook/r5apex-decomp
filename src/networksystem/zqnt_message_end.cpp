// Network: finalizes and dispatches the active filtered user message.
// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>

struct Filter
{
    bool (**vtable)(Filter*);
};

struct BitWriter
{
    byte pad[16];
    int position;
    bool overflow;
    byte reserved[11];
    byte debugName[16];
};

struct UserMessage
{
    void* vtable;
    int flags;
    byte reserved[20];
    int type;
    byte pad[0x44];
    BitWriter writer;
};

struct MessageState
{
    Filter* filter;
    bool reliable;
    UserMessage* current;
    int count;
    bool active;
    int index;
    void* data;
    UserMessage message;
};

extern "C" MessageState g_State_141843660;
extern "C" void Warning_140295820(const char*, ...);

struct ServerDLL
{
    bool (**vtable)(ServerDLL*, int, char*, int, int*);
};

extern "C" ServerDLL* g_ServerDLL_141732048;
extern "C" byte g_Server_16073AE00[];
extern "C" void SendFiltered_140312760(int, UserMessage*, Filter*);
extern "C" void SendAll_140312470(void*, UserMessage*, bool, bool);

// @decomp va=0x140314760 symbol=MessageEnd_140314760 status=cleaned name=MessageEnd subsys=network
extern "C" DECOMP_NOINLINE void MessageEnd_140314760(void*)
{
    auto& state = g_State_141843660;
    if (!state.active)
    {
        Warning_140295820("MESSAGE_END called with no active message\n");
        return;
    }

    if (state.current == &state.message)
    {
        char name[256];
        int size = -1;
        if (g_ServerDLL_141732048->vtable[20](g_ServerDLL_141732048, state.message.type, name, sizeof(name), &size))
        {
            int bytes = (state.message.writer.position + 7) >> 3;
            if (size == -1)
            {
                if (bytes <= 511)
                    goto valid;
                goto finish;
            }
            else if (size != bytes)
                goto finish;
valid:
            if (bytes >= 0)
            {
                if (state.filter)
                    SendFiltered_140312760(size, state.current, state.filter);
                else
                    SendAll_140312470(g_Server_16073AE00, state.current, true, state.reliable);
            }
        }
    }

finish:
    state.index = -1;
    state.current = nullptr;
    state.data = nullptr;
    state.active = false;
    state.count = 0;
    state.reliable = false;
    state.filter = nullptr;
}
