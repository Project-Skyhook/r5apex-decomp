// Server AI get assault behavior.
namespace AssaultBehaviorList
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
extern char assaultType_142898288[];
extern void* DynamicCast_14119FA5C(void*, int, void*, void*, int);
}
using namespace AssaultBehaviorList;

// @decomp va=0x140d10580 symbol=AI_GetAssaultBehavior_140D10580 status=cleaned name=AI_GetAssaultBehavior subsys=server_and_world
extern "C" __declspec(noinline) bool AI_GetAssaultBehavior_140D10580(NPC* self, Behavior** __restrict output)
{
    Behavior** list = reinterpret_cast<List>(self->methods[415])(self);
    *output = nullptr;
    for (int i = 0; i < reinterpret_cast<Count>(self->methods[416])(self); ++i)
    {
        *output = static_cast<Behavior*>(DynamicCast_14119FA5C(list[i], 0, behaviorType_142897D80, assaultType_142898288, 0));
        if (*output)
            return true;
    }
    return false;
}
