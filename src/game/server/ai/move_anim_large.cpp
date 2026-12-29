// Server AI movement animation sequence setter.
namespace AIMoveAnim
{
struct Path
{
    char pad[0x64];
    int sequence;
    char pad2[0xf8 - 0x68];
    int state;
};
struct Navigator
{
    char pad[0x40];
    Path* path;
    char pad2[0x7c - 0x48];
    int flags;
};
struct NPC
{
    char pad[0xd04];
    int activity;
    char pad2[0xdc0 - 0xd08];
    bool blocked;
    char pad3[0x5c28 - 0xdc1];
    Navigator* navigator;
};
extern void Error_1408DDB70(const char*, ...);
extern int LookupSequence_140B48740(NPC*, const char*);
extern void SetMovementActivity_140F0F660(Navigator*, int);
}
using namespace AIMoveAnim;

// @decomp va=0x140ebff40 symbol=AI_SetMoveAnim_140EBFF40 status=cleaned name=AI_SetMoveAnim subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_SetMoveAnim_140EBFF40(NPC* self, const char* name)
{
    if (!name)
    {
        Error_1408DDB70("SetMoveAnim : null sequence");
        return;
    }
    int index = LookupSequence_140B48740(self, name);
    if (index == -1)
    {
        Error_1408DDB70("SetMoveAnim : invalid sequence %s", name);
        return;
    }

    self->navigator->path->sequence = index;
    Navigator* nav = self->navigator;
    if (nav->path->state && !nav->flags && !self->blocked)
    {
        self->activity = 0;
        SetMovementActivity_140F0F660(nav, 43);
    }
}
