// Server AI enable behavior.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Behavior
{
    struct Methods
    {
        void* slots[7];
        const char* (*GetName)(Behavior*);
        bool (*Enable)(Behavior*);
    }* methods;
};
struct NPC
{
    byte reserved[0x5978];
    void* previous;
    void* current;
    void* pending;
    u64 taskTime;
    u64 taskState;
    byte pad[16];
    int task;
    u16 status;
    byte active, completed, failed, interrupted, paused;
    byte pad2[0x5a08 - 0x59bb];
    Behavior* selected;
    Behavior** behaviors;
    size_t capacity, grow;
    int count;
    byte pad3[0x5a6c - 0x5a2c];
    int state;
    byte pad4[0x5bfc - 0x5a70];
    int flags;
    byte pad5[0x63fe - 0x5c00];
    bool moving;
};
struct Message
{
    byte reserved[9];
    char text[0x117];
};
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" Message* Format_140222110(Message*, const char*, ...);
extern "C" void* g_VM_14D4EA680;
extern "C" void RaiseError_141057610(void*, const char*);
extern "C" bool Interruptible_140ED66E0(NPC*);

static FORCEINLINE void ClearSchedule(NPC* npc)
{
    npc->taskState = 0;
    npc->active = 0;
    npc->completed = 0;
    npc->failed = 0;
    npc->interrupted = 1;
    _ReadWriteBarrier();
    npc->previous = npc->current;
    npc->taskTime = 0;
    npc->current = nullptr;
    npc->task = 0;
    npc->status = 0;
    npc->paused = 0;
    npc->moving = false;
}
}

// @decomp va=0x140ebce70 symbol=EnableBehavior_140EBCE70 status=cleaned name=EnableBehavior subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void EnableBehavior_140EBCE70(NPC* npc, const char* name)
{
    for (int i = 0; i < npc->count; ++i)
    {
        Behavior* b = npc->behaviors[i];
        if (!Compare_140466D30(b->methods->GetName(b), name))
        {
            b = npc->behaviors[i];
            if (b == npc->selected)
                return;
            if (!b->methods->Enable(b))
                break;
            if (npc->state < 3 && !(npc->flags & 0xc00) && Interruptible_140ED66E0(npc))
                ClearSchedule(npc);
            return;
        }
    }
    Message msg;
    const char* error = Format_140222110(&msg, "Behavior %s can't be enabled\n", name)->text;
    RaiseError_141057610(g_VM_14D4EA680, error);
}
