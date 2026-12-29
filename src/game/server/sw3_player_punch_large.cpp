// Server apply player punch.
// @decomp-flags /fp:precise
namespace PlayerPunch
{
struct Vector
{
    float x, y, z;
    Vector operator+(const Vector& v) const { return {x + v.x, y + v.y, z + v.z}; }
    Vector operator*(float f) const { return {x * f, y * f, z * f}; }
};
struct Local
{
    struct Methods { void (*Changed)(Local*, void*); };
    Methods* methods;
};
template<int Offset>
struct NetworkVector
{
    Vector value;
    __forceinline void operator+=(const Vector& v)
    {
        Vector result = value + v;
        if (result.x != value.x || result.y != value.y || result.z != value.z)
        {
            Local* owner = reinterpret_cast<Local*>(reinterpret_cast<char*>(this) - Offset);
            owner->methods->Changed(owner, this);
            value.x = result.x;
            value.y = result.y;
            value.z = result.z;
        }
    }
};
struct Player
{
    char pad[0x6b74];
    NetworkVector<0x2c> angles;
    NetworkVector<0x38> velocity;
    Vector Calculate_140DB97E0(Vector direction, float amount, float scale);
};
}
using namespace PlayerPunch;

// @decomp va=0x140db9b90 symbol=ApplyPlayerPunch status=cleaned name=ApplyPlayerPunch subsys=server_and_world
extern "C" void ApplyPlayerPunch(Player* self, const Vector& direction, float impulse, float angle, float scale)
{
    {
        Vector velocity = self->Calculate_140DB97E0(direction, impulse, scale);
        self->velocity += velocity * 20.0f;
    }
    self->angles += self->Calculate_140DB97E0(direction, angle, scale);
}
