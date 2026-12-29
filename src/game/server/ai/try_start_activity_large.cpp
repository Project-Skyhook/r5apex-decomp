// Server AI activity start attempt helper.
namespace AITryActivity
{
struct Settings { char pad[0x1a4b]; bool enabled; char tail[0x1e10 - 0x1a4c]; };
struct Globals { char pad[0x10]; float curtime; };
struct NPC;
struct Navigator { void* table; NPC* owner; char pad[0x6c]; int state; };
struct NPC
{
    void** methods;
    char pad[0xd04 - 8];
    int activity;
    char pad2[0x59b7 - 0xd08];
    bool moving;
    char pad3[0x5a34 - 0x59b8];
    unsigned flags;
    char pad4[0x5b40 - 0x5a38];
    int settings;
    char pad5[0x5bfc - 0x5b44];
    unsigned state;
    char pad6[0x28];
    Navigator* navigator;
    char pad7[0x5cd8 - 0x5c30];
    unsigned conditions;
    char pad8[0x18];
    float startTime;
};
extern Settings* settings_165E4B850;
extern Globals* globals_14D4EC368;
extern bool IsInterruptable_140ED66E0(NPC*);
extern bool Start_140E97140(NPC*, int, int, int, int);
}
using namespace AITryActivity;

// @decomp va=0x140ecb460 symbol=AI_TryStartActivity_140ECB460 status=cleaned name=AI_TryStartActivity subsys=ai_and_nav
extern "C" __declspec(noinline) bool AI_TryStartActivity_140ECB460(NPC* self)
{
    if (!settings_165E4B850[self->settings].enabled)
        return false;
    if ((self->state & 0xc00) || !IsInterruptable_140ED66E0(self))
        return false;
    if (static_cast<unsigned char>(self->flags >> 17) & 1)
        return false;
    switch (self->activity)
    {
    case 248:
    case 249:
        return false;
    }
    using CanStart = bool (*)(NPC*);
    if (!reinterpret_cast<CanStart>(self->methods[356])(self))
        return false;
    if (!Start_140E97140(self, 248, 249, 24, 8))
        return false;
    self->conditions |= 0x40;
    self->startTime = globals_14D4EC368->curtime;
    Navigator* nav = self->navigator;
    nav->owner->moving = false;
    nav->state = 1;
    return true;
}
