// Server apply local offset.
namespace OffsetPosition
{
struct Vector { float x, y, z; };
struct Entity
{
    char pad[0x230];
    unsigned flags;
    char gap[0x450 - 0x234];
    Vector origin;
};
extern void CalcOrigin_140D00790(Entity*);
extern void Apply_140D80D50(Entity*, const Vector&, void*);
}
using namespace OffsetPosition;

// @decomp va=0x140d80cc0 symbol=ApplyLocalOffset status=cleaned name=ApplyLocalOffset subsys=server_and_world
extern "C" void ApplyLocalOffset(Entity* self, const Vector& delta, void* context)
{
    if (static_cast<unsigned char>(self->flags >> 11) & 1)
        CalcOrigin_140D00790(self);
    const Vector& p = self->origin;
    Vector target = { p.x + delta.x, p.y + delta.y, p.z + delta.z };
    Apply_140D80D50(self, target, context);
}
