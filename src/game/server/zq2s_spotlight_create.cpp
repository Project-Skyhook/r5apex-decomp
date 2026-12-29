// @decomp-flags /fp:precise
#include <intrin.h>
#include <cstring>

namespace Spotlight
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        std::memcpy(&position, &rhs.position, sizeof(position));
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Endpoint;
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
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
extern float g_Epsilon_163FEA524;
struct Entry { Endpoint* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    template<class Index = unsigned> __forceinline Endpoint* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Index index = value == ~0u ? 65535 : value & 65535;
        Entry& entry = g_Entries_14241F1A8[index];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
extern void Calculate_140D00790(Entity*);
struct Entity
{
    char pad[0x230];
    unsigned flags;
    char gap[0x450 - 0x234];
    Vector origin;
    char gap2[0xb18 - 0x45c];

    const Vector& Origin()
    {
        if (static_cast<unsigned char>(flags >> 11) & 1)
            Calculate_140D00790(this);
        return origin;
    }
};
struct Endpoint : Entity
{
    Vector direction, source;
};
struct Light : Entity
{
    char gap3[8];
    Vector destination;
    char gapEnd[0xb40 - 0xb2c];
    Handle endpoint;
    int reserved;
    float length;
    char gap4[0xb58 - 0xb4c];
    Output onOn;

};
extern void Create_140DEC220(Light*);
extern Vector* EndPosition_140DECF20(Light*, Vector*);
extern void SetOrigin_140D01340(Entity*, const Vector&);
extern void SetMoveType_140CFA4A0(Entity*, int, int);
extern void Update_140DEB900(Light*);
inline float Normalize(Vector& v)
{
    float squared = v.x * v.x + v.y * v.y + v.z * v.z;
    float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(len), _mm_set_ss(g_Epsilon_163FEA524)));
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
    return len;
}
}
using namespace Spotlight;

// @decomp va=0x140debd10 symbol=CreateSpotlight status=cleaned name=CreateSpotlight subsys=server_and_world
extern "C" void CreateSpotlight(Light* self)
{
    if (self->endpoint.Get())
        return;
    Create_140DEC220(self);
    {
        Vector result;
        self->destination.Assign(*EndPosition_140DECF20(self, &result));
    }
    SetOrigin_140D01340(self->endpoint.Get(), self->destination);
    const Vector& start = self->Origin();
    self->endpoint.Get()->source.Assign(start);
    Endpoint* target = self->endpoint.Get<int>();
    const Endpoint* base = self->endpoint.Get();
    const Vector& origin = self->endpoint.Get()->Origin();
    target->direction.x = origin.x - base->source.x;
    target->direction.y = origin.y - base->source.y;
    target->direction.z = origin.z - base->source.z;
    self->length = Normalize(self->endpoint.Get()->direction);
    SetMoveType_140CFA4A0(self->endpoint.Get(), 0, 0);
    Update_140DEB900(self);
    Variant value;
    Fire_140D0D140(&self->onOn, value, self, self, 0);
}
