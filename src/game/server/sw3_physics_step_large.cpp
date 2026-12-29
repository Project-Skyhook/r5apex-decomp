// Server advance physics state.
// @decomp-flags /fp:precise
namespace PhysicsStep
{
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};
struct Quaternion { float x, y, z, w; };
struct Globals { char pad[0x40]; int tick; };
extern Globals* gpGlobals_14D4EC368;
struct State
{
    int tick;
    Vector origin;
    Quaternion rotation;
    float scale, cycle;
    int sequence;
};
struct History
{
    int frame;
    bool pending, dirty, active;
    State previous, current, interpolated, next;
    Vector angles, linear, reserved, angular;
    float cycle;
    int pad, sequence;
};
struct Animation { char pad[0xfe0]; int sequence; float cycle; };
struct Entity
{
    struct Methods
    {
        void* pad[0x188 / 8];
        Animation* (*Animating)(Entity*);
        void* gap[(0x618 - 0x190) / 8];
        Vector* (*Angles)(Entity*, Vector*);
    };
    Methods* methods;
    char pad[0xc4 - 8];
    int nextTick;
    char gap[0x22c - 0xc8];
    unsigned flags;
    bool Recording() const { return static_cast<unsigned char>(flags >> 2) & 1; }
};
struct Manager
{
    struct Methods
    {
        void* pad;
        History* (*Get)(Manager*, Entity*);
        void (*Add)(Manager*, Entity*);
    };
    Methods* methods;
};
extern Manager* g_Manager_14238DC98;
extern bool g_Recording_14D4EBF4C;
extern void ClearFlag_140BCC1D0(Entity*, int);
extern void Capture_140D81730(Entity*, State*, int);
extern void Move_140D82010(Entity*, float);
extern void Update_140B4A780(Animation*, float);
extern void Prepare_140BCEA50(Entity*, int);
}
using namespace PhysicsStep;

// @decomp va=0x140d817d0 symbol=AdvancePhysicsState status=cleaned name=AdvancePhysicsState subsys=server_and_world
extern "C" void AdvancePhysicsState(Entity* self, float delay)
{
    bool recording = self->Recording();
    if (g_Recording_14D4EBF4C)
    {
        if (!recording)
        {
            self->flags |= 4;
            if (g_Manager_14238DC98)
                g_Manager_14238DC98->methods->Add(g_Manager_14238DC98, self);
        }
    }
    else if (recording)
        ClearFlag_140BCC1D0(self, 2);

    History* history = nullptr;
    if (self->Recording() && g_Manager_14238DC98)
        history = g_Manager_14238DC98->methods->Get(g_Manager_14238DC98, self);
    if (history)
    {
        history->active = history->dirty = history->pending = true;
        history->frame = -1;
        history->linear.z = history->linear.y = history->linear.x = 0;
        history->angular.z = history->angular.y = history->angular.x = 0;
        history->previous = history->current;
        Capture_140D81730(self, &history->current, gpGlobals_14D4EC368->tick);
        Move_140D82010(self, delay);
        Animation* animation = self->methods->Animating(self);
        if (animation)
            Update_140B4A780(animation, delay);
        Prepare_140BCEA50(self, 1);
        if (animation)
        {
            history->sequence = animation->sequence;
            history->cycle = animation->cycle;
        }
        Capture_140D81730(self, &history->next, self->nextTick == -1 ? -1 : self->nextTick);
        Vector angles;
        history->angles = *self->methods->Angles(self, &angles);
    }
    else
    {
        Move_140D82010(self, delay);
        Animation* animation = self->methods->Animating(self);
        if (animation)
            Update_140B4A780(animation, delay);
        Prepare_140BCEA50(self, 1);
    }
}
