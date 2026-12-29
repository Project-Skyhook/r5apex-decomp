// Server set server view and reset server view.
namespace ServerView
{
struct Vector
{
    float x, y, z;
    void Assign(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
struct Player
{
    char pad[0x58];
    short index;
    char pad2[0x230 - 0x5a];
    unsigned flags;
    char pad3[0x45c - 0x234];
    Vector angles;
    char pad4[0x5e18 - 0x468];
    int mode;
    Vector view;
    int target;
    Vector original;
    int tick;
    char gap[0x5e60 - 0x5e3c];
    Vector previous;
    char tail[0x6128 - 0x5e6c];
    unsigned state;
};
struct Globals { char pad[0x40]; int tick; };
extern Globals* gpGlobals_14D4EC368;
extern void GetAngles_140BF6A20(Player*, Vector*);
extern void CalcOrigin_140D00790(Player*);
}
using namespace ServerView;

// @decomp va=0x140db85c0 symbol=SetServerView status=cleaned name=SetServerView subsys=server_and_world
extern "C" __declspec(noinline) void SetServerView(Player* self, const Vector& angles)
{
    self->mode = 1;
    self->view.Assign(angles);
    self->target = self->index != -1 ? self->index : 0;
    self->original.Assign(angles);
    self->tick = gpGlobals_14D4EC368->tick;
    if (static_cast<unsigned char>(self->state >> 8) & 1)
        self->previous.Assign(angles);
    else
    {
        Vector previous;
        GetAngles_140BF6A20(self, &previous);
        self->previous.Assign(previous);
    }
}

// @decomp va=0x140db8b50 symbol=ResetServerView status=cleaned name=ResetServerView subsys=server_and_world
extern "C" void ResetServerView(Player* self)
{
    if (static_cast<unsigned char>(self->flags >> 11) & 1)
        CalcOrigin_140D00790(self);
    Vector angles = self->angles;
    SetServerView(self, angles);
}
