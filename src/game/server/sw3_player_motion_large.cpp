// Server update player motion.
// @decomp-flags /fp:precise
namespace PlayerMotion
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
struct Listener
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Notify(const void*) = 0;
};
struct Player
{
    char pad[0x234];
    unsigned flags;
    char gap[0x5f08 - 0x238];
    char* data;
    char gap2[0x62c8 - 0x5f10];
    Listener* listener;
    void* state;
    char tail[0x6c3c - 0x62d8];
    Vector origin, angles, velocity;
};
struct ConVar { char pad[0x6c]; int value; };
extern ConVar* g_Mode_1427BC988;
extern unsigned g_Offset_1422E3848;
extern Vector g_Zero_167215060;
extern char g_Event_1423A2B08;
extern void Update_140DD3F80(Player*, const Vector&, const Vector&);
extern void* GetState_140B5DB50(Player*);
extern void Apply_140BF06A0(Player*, const Vector&, const Vector&, unsigned);
}
using namespace PlayerMotion;

// @decomp va=0x140dd3e50 symbol=UpdatePlayerMotion status=cleaned name=UpdatePlayerMotion subsys=server_and_world
extern "C" void UpdatePlayerMotion(Player* self, const Vector& origin, const Vector& angles)
{
    Update_140DD3F80(self, origin, angles);
    if (g_Mode_1427BC988->value)
    {
        self->state = GetState_140B5DB50(self);
        return;
    }
    if (*reinterpret_cast<float*>(self->data + g_Offset_1422E3848) != 0.0f)
    {
        self->state = GetState_140B5DB50(self);
        Apply_140BF06A0(self, origin, angles, (self->flags >> 1) & 1);
        self->origin.Assign(origin);
        self->angles.Assign(angles);
        self->velocity.Assign(g_Zero_167215060);
        if (self->listener)
            self->listener->Notify(&g_Event_1423A2B08);
    }
}
