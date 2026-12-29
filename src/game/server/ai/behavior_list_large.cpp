// Server AI behavior key-value, lookup, and schedule selection helpers.
namespace AIBehaviorList
{
struct Behavior
{
    void** methods;
    char pad[0x41];
    bool enabled;
};
struct NPC
{
    void** methods;
    char pad[0x5a08 - 8];
    Behavior* current;
    Behavior** list;
    char pad2[0x10];
    int count;
    char pad3[4];
    bool consulted;
    char pad4[0x5a6c - 0x5a31];
    int state;
};
using List = Behavior** (*)(NPC*);
using Count = int (*)(NPC*);
using Check = bool (*)(Behavior*);
using Start = void (*)(Behavior*);
using Select = int (*)(Behavior*);
using Handle = bool (*)(Behavior*, const char*, const char*);
extern bool BaseHandle_140B5B2E0(NPC*, const char*, const char*);
extern int BaseSelect_140EDC5B0(NPC*);
extern char behaviorType_142897D80[];
extern char followType_14289DB98[];
extern void* DynamicCast_14119FA5C(void*, int, void*, void*, int);
}
using namespace AIBehaviorList;

// @decomp va=0x140eb6db0 symbol=AI_BehaviorKeyValue_140EB6DB0 status=cleaned name=AI_BehaviorKeyValue subsys=ai_and_nav
extern "C" __declspec(noinline) bool AI_BehaviorKeyValue_140EB6DB0(NPC* self, const char* key, const char* value)
{
    bool handled = BaseHandle_140B5B2E0(self, key, value);
    if (!handled)
    {
        Behavior** list = reinterpret_cast<List>(self->methods[415])(self);
        for (int i = 0; i < reinterpret_cast<Count>(self->methods[416])(self); ++i)
        {
            Behavior* behavior = list[i];
            if (reinterpret_cast<Handle>(behavior->methods[11])(behavior, key, value))
                return true;
        }
    }
    return handled;
}

// @decomp va=0x140f36d80 symbol=AI_GetFollowBehavior_140F36D80 status=cleaned name=AI_GetFollowBehavior subsys=ai_and_nav
extern "C" __declspec(noinline) bool AI_GetFollowBehavior_140F36D80(NPC* self, Behavior** __restrict output)
{
    Behavior** list = reinterpret_cast<List>(self->methods[415])(self);
    *output = nullptr;
    for (int i = 0; i < reinterpret_cast<Count>(self->methods[416])(self); ++i)
    {
        *output = static_cast<Behavior*>(DynamicCast_14119FA5C(list[i], 0, behaviorType_142897D80, followType_14289DB98, 0));
        if (*output)
            return true;
    }
    return false;
}

// @decomp va=0x140ede2b0 symbol=AI_SelectBehaviorSchedule_140EDE2B0 status=cleaned name=AI_SelectBehaviorSchedule subsys=ai_and_nav
extern "C" __declspec(noinline) int AI_SelectBehaviorSchedule_140EDE2B0(NPC* self)
{
    if (self->state != 6)
    {
        for (int i = 0; i < self->count; ++i)
        {
            Behavior* behavior = self->list[i];
            if (!behavior->enabled || !reinterpret_cast<Check>(behavior->methods[12])(behavior))
                continue;
            if (self->current != behavior)
            {
                self->current = behavior;
                reinterpret_cast<Start>(behavior->methods[13])(behavior);
            }
            self->consulted = true;
            Behavior* current = self->current;
            if (current)
                return reinterpret_cast<Select>(current->methods[28])(current);
            return BaseSelect_140EDC5B0(self);
        }
        if (self->current)
            self->current = nullptr;
    }
    return 0;
}
