// Server CAI_RadialLinkController initialization and origin start helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace AILink
{
struct Vector
{
    float x, y, z;
    void copy(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};
struct Entity;
extern void Update_140D00790(Entity*);
struct Entry { Entity* ptr; unsigned serial; byte pad[36]; };
extern Entry entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = entries_14241F1A8[static_cast<unsigned short>(value)];
        return entry.serial == (value >> 16) ? entry.ptr : nullptr;
    }
};
struct Entity
{
    byte pad[0x38];
    void (*think)(Entity*);
    byte pad2[0x230 - 0x40];
    unsigned flags;
    byte pad3[0x310 - 0x234];
    Handle parent;
    byte pad4[0x450 - 0x314];
    Vector origin;
    Vector angles;

    void update()
    {
        if (static_cast<byte>(flags >> 11) & 1)
            Update_140D00790(this);
    }
};
struct RadialLink : Entity
{
    byte pad5[0xb14 - 0x468];
    Vector lastPosition;
    bool moved;
};
struct NPC : Entity
{
    byte pad5[0x5a50 - 0x468];
    Handle reference;
};
struct Globals { byte pad[16]; float time; };
extern Globals* globals_14D4EC368;
struct Random { void** methods; };
extern Random random_14241D000;
extern Vector invalid_141F06DE0;
extern void Think_140EFAFE0(Entity*);
extern void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern void Start_140EBE920(NPC*, const Vector&, Entity*, float, int, float, float, int, void*);
}
using namespace AILink;

// @decomp va=0x140efaef0 symbol=AI_InitRadialLink_140EFAEF0 status=cleaned name=CAI_RadialLinkController::InitRadialLink subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_InitRadialLink_140EFAEF0(RadialLink* self)
{
    self->moved = false;
    self->lastPosition.copy(invalid_141F06DE0);
    self->think = Think_140EFAFE0;
    using Uniform = float (*)(Random*, float, float);
    float interval = reinterpret_cast<Uniform>(random_14241D000.methods[2])(&random_14241D000, 0.0f, 1.0f);
    SetNextThink_140B5CEC0(self, globals_14D4EC368->time + interval, nullptr);
    if (self->parent.get())
    {
        self->parent.get()->update();
        self->update();
    }
}

// @decomp va=0x140ebe820 symbol=AI_StartAtOrigin_140EBE820 status=cleaned name=AI_StartAtOrigin subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_StartAtOrigin_140EBE820(NPC* self, int mode, float a, float b, int flags, void* context)
{
    self->update();
    float yaw = self->angles.y;
    Entity* reference = self->reference.get();
    self->update();
    Start_140EBE920(self, self->origin, reference, yaw, mode, a, b, flags, context);
}
