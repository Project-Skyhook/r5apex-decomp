// Server create item physics.
// @decomp-flags /volatile:iso
namespace ItemPhysics
{
struct Vector { float x, y, z; Vector(float a, float b, float c) : x(a), y(b), z(c) {} };
struct Object
{
    struct Methods { void* pad[23]; void (*Wake)(Object*); };
    Methods* methods;
};
struct Collision
{
    char pad[0x28];
    unsigned flags;
    unsigned char solid;
};
struct Item
{
    struct Methods { void* pad[174]; void (*Prepare)(Item*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0xde - 0x5a];
    short model;
    char gap2[0x230 - 0xe0];
    unsigned flags;
    char gap3[0x328 - 0x234];
    Collision collision;
    char gap4[0x11f0 - 0x328 - sizeof(Collision)];
    bool trigger;
};
extern void SetSolid_140B72690(Collision*, int);
extern void SetSolidFlags_140B72A90(Collision*, unsigned);
extern Vector& GetOrigin_140B38600(Item*);
extern Vector& GetAngles_140B38640(Item*);
extern Object* CreatePhysics_140BD60B0(Item*, int, Vector&, Vector&, void*);
extern void SetObject_140B5D5E0(Item*, Object*);
extern void SetMoveType_140CFA4A0(Item*, int, int);
extern void DropToFloor_140E36C90(Item*, unsigned, Vector);
}
using namespace ItemPhysics;

// @decomp va=0x140d66340 symbol=CreateItemPhysics status=cleaned name=CreateItemPhysics subsys=server_and_world
extern "C" bool CreateItemPhysics(Item* self)
{
    unsigned flags = self->collision.flags | (self->trigger ? 16 : 24);
    if (self->index != -1 && !(self->flags & 1))
    {
        self->methods->Prepare(self);
        int oldSolid = self->collision.solid;
        unsigned oldFlags = self->collision.flags;
        SetSolid_140B72690(&self->collision, 6);
        SetSolidFlags_140B72A90(&self->collision, flags);
        int model = self->model;
        Object* obj = CreatePhysics_140BD60B0(self, model, GetOrigin_140B38600(self), GetAngles_140B38640(self), nullptr);
        if (obj)
        {
            SetObject_140B5D5E0(self, obj);
            SetMoveType_140CFA4A0(self, 7, 0);
            obj->methods->Wake(obj);
            return true;
        }
        SetSolid_140B72690(&self->collision, oldSolid);
        SetSolidFlags_140B72A90(&self->collision, oldFlags);
    }
    SetSolid_140B72690(&self->collision, 2);
    SetSolidFlags_140B72A90(&self->collision, static_cast<volatile Item*>(self)->collision.flags | flags);
    DropToFloor_140E36C90(self, 0x200420b, Vector{0, 0, 1});
    return true;
}
