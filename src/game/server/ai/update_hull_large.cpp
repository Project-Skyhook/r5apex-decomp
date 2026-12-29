// Server AI collision hull update helper.
// @decomp-flags /fp:precise
namespace AIHull
{
struct Vector { float x, y, z; };
struct Hull
{
    char pad[12];
    Vector mins, maxs;
    char pad2[28];
};
struct NPC
{
    char pad[0x328];
    char collision[0x90];
    void* physics;
    char pad2[0xb44 - 0x3c0];
    float scale;
    char pad3[0x15f4 - 0xb48];
    int hull;
    char pad4[0x63f0 - 0x15f8];
    bool dirty;
};
extern Hull hulls_1427C2860[];
extern __declspec(noalias) void SetCollisionBounds_140B73330(void*, const Vector&, const Vector&);
extern void UpdatePhysics_140E977D0(NPC*);
}
using namespace AIHull;

// @decomp va=0x140e97b00 symbol=AI_UpdateHull_140E97B00 status=cleaned name=AI_UpdateHull subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_UpdateHull_140E97B00(NPC* self, bool force)
{
    if (!self->dirty && !force)
        return;

    float scale = 1.0f < self->scale ? 1.0f : self->scale;
    const Vector& lo = hulls_1427C2860[self->hull].mins;
    const Vector& hi = hulls_1427C2860[self->hull].maxs;
    Vector mins = { lo.x * scale, lo.y * scale, lo.z * scale };
    Vector maxs;
    maxs.y = hi.y * scale;
    maxs.x = hi.x * scale;
    maxs.z = hi.z * scale;
    SetCollisionBounds_140B73330(self->collision, mins, maxs);
    self->dirty = false;
    if (self->physics)
        UpdatePhysics_140E977D0(self);
}
