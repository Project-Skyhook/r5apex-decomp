// Server AI navigation stop helper.
namespace AINavStop
{
struct Navigator;
struct NPC
{
    void** methods;
    char pad[0x5c28 - 8];
    Navigator* navigator;
    char pad2[0x5e02 - 0x5c30];
    bool moving;
    char pad3[0x63fd - 0x5e03];
    bool special;
};
struct Path { char pad[0x10]; void* goal; char pad2[0x9c - 0x18]; int activity; };
struct Navigator
{
    void* table;
    NPC* owner;
    char pad[8];
    int mode;
    bool stopped, dirty;
    char pad2[0x40 - 0x1e];
    Path* path;
};
extern void Reset_140F11410(Navigator*);
extern void SetMode_140F11590(Navigator*, int);
extern void Clear_140F19760(Navigator*);
extern int Translate_140E96610(NPC*, int, int);
extern void Finish_140E9A0D0(NPC*, void*);
}
using namespace AINavStop;

// @decomp va=0x140f11370 symbol=AI_StopNavigation_140F11370 status=cleaned name=AI_StopNavigation subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_StopNavigation_140F11370(Navigator* self, void* goal)
{
    Reset_140F11410(self);
    self->stopped = true;
    self->dirty = true;
    self->owner->moving = false;
    if (self->mode == 5)
        SetMode_140F11590(self, 0);
    Clear_140F19760(self);

    NPC* owner = self->owner;
    Path* path = owner->navigator->path;
    int activity;
    if (path->goal && path->activity > 0)
        activity = path->activity;
    else
        activity = Translate_140E96610(owner, owner->special ? 74 : 2, 0);
    owner = self->owner;
    using SetActivity = void (*)(NPC*, int);
    reinterpret_cast<SetActivity>(owner->methods[422])(owner, activity);
    Finish_140E9A0D0(self->owner, goal);
}
