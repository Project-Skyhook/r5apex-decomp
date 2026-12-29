// Server start observer mode.
// @decomp-ltcg
// @decomp-flags /fp:precise
namespace ObserverMode
{
struct Vector { float x, y, z; };
struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Player* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x68 - 0x5a];
    const char* model;
    void* reserved;
    const char* className;
    char gap2[0x310 - 0x80];
    Handle parent;
    char gap3[0x628c - 0x314];
    Vector position;
};
struct Engine
{
    struct Methods { void* pad[0x1b0/8]; float (*Replay)(Engine*, int); };
    Methods* methods;
};
extern Engine* g_Engine_14D4EC388;
extern Vector g_Invalid_141F06DE0;
extern const char* Name_140B61E30(Player*);
extern void Warning_1408DDB70(const char*, ...);
extern void SetMode_140DBC760(Player*, int);
extern void Update_140DBD0C0(Player*);
inline const char* String(const char* name) { if (!name) return ""; return name; }
}
using namespace ObserverMode;

// @decomp va=0x140dd5f20 symbol=StartObserverMode status=cleaned name=StartObserverMode subsys=server_and_world
extern "C" void StartObserverMode(Player* self, int mode)
{
    if (mode < 1 || mode > 8)
    {
        Warning_1408DDB70("Invalid mode %d specified", mode);
        return;
    }
    if ((mode == 2 || mode == 3) && g_Invalid_141F06DE0.x == self->position.x &&
        g_Invalid_141F06DE0.y == self->position.y && g_Invalid_141F06DE0.z == self->position.z)
    {
        Warning_1408DDB70("Cannot start a static observer mode until the static position/angles have been initialized. See SetObserverModeStaticPosition");
        return;
    }
    if (Player* parent = self->parent.Get())
    {
        const char* name = Name_140B61E30(self);
        const char* type = String(self->className);
        const char* model = String(self->model);
        const char* parentName = Name_140B61E30(parent);
        const char* parentType = String(parent->className);
        const char* parentModel = String(parent->model);
        Warning_1408DDB70("Cannot enter observer mode while parented. %s (class %s, model %s) is still parented to %s (class %s, model %s).",
            name, type, model, parentName, parentType, parentModel);
        return;
    }
    if (mode == 5 && g_Engine_14D4EC388->methods->Replay(g_Engine_14D4EC388, self->index != -1 ? self->index : 0) == 0)
    {
        Warning_1408DDB70("Cannot enter OBS_MODE_IN_EYE without being in a replay.");
        return;
    }
    SetMode_140DBC760(self, mode);
    Update_140DBD0C0(self);
}
