// Server player obstacle pushaway think helper.
// @decomp-flags /fp:precise

namespace
{
struct Globals
{
    char pad[16];
    float time;
    char pad14[0x30];
    float interval;
};
struct ThinkContext
{
    char pad[24];
    int tick;
    int lastTick;
};
struct Player
{
    char pad[0x98];
    ThinkContext* contexts;
};
}
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void PushAway_140BC0790(Player*);
extern "C" int FindContext_140B5CCB0(Player*, const char*);
extern "C" int RegisterContext_140B5CD50(Player*, const char*);
extern "C" void CheckThink_140B5D0B0(Player*, bool);

// @decomp va=0x140dd63d0 symbol=ObstaclePushawayThink_140DD63D0 status=cleaned name=ObstaclePushawayThink subsys=server_and_world
extern "C" void ObstaclePushawayThink_140DD63D0(Player* self)
{
    PushAway_140BC0790(self);
    float next = g_Globals_14D4EC368->time + 0.05f;
    int tick = next == -1.0f ? -1 : (int)(next / g_Globals_14D4EC368->interval + 0.5f);
    int index = FindContext_140B5CCB0(self, "ObstaclePushawayThink");
    if (index == -1)
        index = RegisterContext_140B5CD50(self, "ObstaclePushawayThink");
    if (self->contexts[index].tick != tick)
        self->contexts[index].tick = tick;
    CheckThink_140B5D0B0(self, tick != -1);
}
