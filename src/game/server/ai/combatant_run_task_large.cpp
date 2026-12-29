// Server CAI_Combatant task execution handler.
// @decomp-flags /fp:precise
#include <float.h>

namespace AICombatTask
{
struct NPC
{
    void** methods;
    char pad[0x5994 - 8];
    int status;
    char pad2[0x5e14 - 0x5998];
    float deadline;
    char pad3[8];
    char task[1];
};
struct Task { int id; };
struct Setting { char pad[0x6c]; int value; };
struct Globals { char pad[0x10]; float curtime; };
extern Setting* setting_1427C3148;
extern Globals* globals_14D4EC368;
extern void RunBaseTask_140EDE470(NPC*, Task*);
extern void ResetTask_140F0C730(void*);

static __forceinline void Complete(NPC* self)
{
    ResetTask_140F0C730(self->task);
    if (self->status != 4)
        self->status = 3;
}
}
using namespace AICombatTask;

// @decomp va=0x140ef3480 symbol=AI_CombatantRunTask_140EF3480 status=cleaned name=CAI_Combatant::CombatantRunTask subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_CombatantRunTask_140EF3480(NPC* self, Task* task)
{
    if (task->id != 3)
    {
        RunBaseTask_140EDE470(self, task);
        return;
    }
    if (setting_1427C3148->value)
    {
        Complete(self);
        return;
    }
    using GetEntity = NPC* (*)(NPC*);
    using Check = bool (*)(NPC*, NPC*);
    NPC* other = nullptr;
    if (reinterpret_cast<GetEntity>(self->methods[127])(self))
    {
        NPC* entity = reinterpret_cast<GetEntity>(self->methods[127])(self);
        other = reinterpret_cast<GetEntity>(entity->methods[72])(entity);
    }
    if (!other || reinterpret_cast<Check>(other->methods[308])(other, self))
        Complete(self);

    if (globals_14D4EC368->curtime >= self->deadline)
    {
        self->deadline = FLT_MAX;
        Complete(self);
    }
}
