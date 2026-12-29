// Server AI assault behavior schedule selection helper.
// @decomp-flags /fp:precise
namespace AIAssaultSchedule
{
struct Behavior
{
    char pad[0x49];
    bool enabled;
    int type;
    char pad2[0xa4 - 0x50];
    float goalRadius;
};
struct NPC
{
    void** methods;
    char pad[0x59a0 - 8];
    int failed;
    char pad2[0x5a08 - 0x59a4];
    Behavior* current;
    char pad3[0x5b40 - 0x5a10];
    int settings;
};
struct Settings { char pad[0x1884]; float distance; char tail[0x1e10 - 0x1888]; };
struct Entity { char pad[0x3c4]; unsigned handle; };
struct Entry { Entity* entity; unsigned serial; char pad[36]; };
extern Settings* settings_165E4B850;
extern Entry entries_14241F1A8[];
extern bool GetBehavior_140D10580(NPC*, Behavior**);

static __forceinline Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = entries_14241F1A8[(unsigned short)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}
using namespace AIAssaultSchedule;

// @decomp va=0x140edb300 symbol=AI_SelectAssaultSchedule_140EDB300 status=cleaned name=AI_SelectAssaultSchedule subsys=ai_and_nav
extern "C" __declspec(noinline) int AI_SelectAssaultSchedule_140EDB300(NPC* self)
{
    if (self->failed == 88)
        return 0;
    if (self->current && self->current->type == 2)
        return 0;
    Settings& settings = settings_165E4B850[self->settings];
    if (settings.distance > 0.0f)
    {
        Behavior* behavior;
        GetBehavior_140D10580(self, &behavior);
        if (behavior && behavior->enabled && settings.distance > behavior->goalRadius * 2.0f)
            return 0;
    }
    using GetEnemy = Entity* (*)(NPC*);
    Entity* enemy = reinterpret_cast<GetEnemy>(self->methods[127])(self);
    if (enemy && Resolve(enemy->handle))
        return 88;
    return 0;
}
