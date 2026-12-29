// Server player run command.
namespace PlayerCommands
{
struct Vector
{
    float x, y, z;
    void Assign(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct Command
{
    char pad[12];
    Vector angles;
    char gap[12];
    float forward, side, up;
    unsigned buttons;
    char impulse;
};
struct Globals { char pad[0x44]; float interval; };
extern Globals* gpGlobals_14D4EC368;
struct ConVar
{
    struct Methods { void* pad[16]; void (*Set)(ConVar*, int); };
    Methods* methods;
    char gap[0x6c - 8];
    int value;
};
extern ConVar* g_ForceDuck_1427BA268;
struct Entry { void* entity; unsigned serial; char pad[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    void* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Local
{
    struct Methods { void (*Changed)(Local*, bool*); };
    Methods* methods;
};
struct Duck
{
    bool value;
    void Clear()
    {
        if (value)
        {
            Local* owner = reinterpret_cast<Local*>(reinterpret_cast<char*>(this) - 0x18);
            owner->methods->Changed(owner, &value);
            value = false;
        }
    }
};
struct Player;
extern void Calculate_140D00790(Player*);
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x230 - 0x5a];
    unsigned flags, effects;
    char gap1[0x3c4 - 0x238];
    Handle ground;
    char gap2[0x450 - 0x3c8];
    Vector origin;
    char gap3[0x48c - 0x45c];
    int health;
    char gap4[0x5aa8 - 0x490];
    Duck duck;
    char gap5[0x5e60 - 0x5aa9];
    Vector angles;
    char gap6[0x6000 - 0x5e6c];
    int mode;
    char gap7[0x6128 - 0x6004];
    unsigned state;
    char gap8[0x6201 - 0x612c];
    bool canDuck;
    char gap9[0x62ac - 0x6202];
    int viewMode;
    char gap10[0x62c8 - 0x62b0];
    void* controller;
    char gap11[0x62f8 - 0x62d0];
    bool touched;
    char gap12[0x65f0 - 0x62f9];
    int movement;
    char gap13[0x6c3c - 0x65f4];
    Vector first, second, third;
    char gap14[0x78e8 - 0x6c60];
    unsigned buttons;
};
struct Movement
{
    struct Methods { void* pad; void (*Run)(Movement*, Player*, Command*, void*); };
    Methods* methods;
};
struct Engine
{
    struct Methods
    {
        void* pad[0x6e0/8];
        void (*Update)(Engine*, int, Vector*, Vector*, int, bool, bool, bool);
    };
    Methods* methods;
};
extern Movement g_Movement_1423A4B38;
extern Engine* g_Engine_14D4EC388;
extern void Update_140BF0600(Player*, Vector*, Vector*, Vector*, float);
}
using namespace PlayerCommands;

// @decomp va=0x140dbeb70 symbol=PlayerRunCommand status=cleaned name=PlayerRunCommand subsys=server_and_world
extern "C" void PlayerRunCommand(Player* self, Command* cmd, void* helper)
{
    self->touched = false;
    if (self->state & 1 || self->effects & 16)
    {
        cmd->forward = 0;
        cmd->side = 0;
        cmd->up = 0;
        cmd->buttons = 0;
        cmd->impulse = 0;
        cmd->angles.Assign(self->angles);
    }
    else if (!self->canDuck)
    {
        cmd->buttons &= ~4;
        self->duck.Clear();
    }
    else if (self->duck.value && g_ForceDuck_1427BA268->value)
    {
        self->duck.Clear();
        g_ForceDuck_1427BA268->methods->Set(g_ForceDuck_1427BA268, 0);
    }
    g_Movement_1423A4B38.methods->Run(&g_Movement_1423A4B38, self, cmd, helper);
    if (self->controller && self->viewMode != 2)
        Update_140BF0600(self, &self->first, &self->second, &self->third, gpGlobals_14D4EC368->interval);
    self->buttons |= cmd->buttons;
    bool mode = self->mode == 2;
    void* ground = self->ground.Get();
    bool movement = self->movement == 2;
    int health = self->health;
    if (static_cast<unsigned char>(self->flags >> 11) & 1)
        Calculate_140D00790(self);
    g_Engine_14D4EC388->methods->Update(g_Engine_14D4EC388, self->index - 1,
        &self->origin, &self->angles, health, movement, mode, !ground);
}
