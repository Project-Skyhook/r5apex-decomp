// Server CBoneFollower helper: add bone follower shape.
#include <intrin.h>
namespace BoneFollower
{
struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Vector { float x, y, z; };
struct Shape
{
    int type;
    unsigned data, indices, geometry;
    Vector center;
    float radius;
};
struct CollisionData
{
    int vertices, planes, edges, count;
    Shape shapes[1];
};
struct Bone { char pad[0xb4]; int shape; };
struct Studio
{
    char pad[0xa4];
    int boneOffset;
    char gap[0x214 - 0xa8];
    int collisionOffset;
    Bone* Bones() { return reinterpret_cast<Bone*>(reinterpret_cast<char*>(this) + boneOffset); }
};
struct Header { void* methods; Studio* studio; };
struct Entity
{
    char pad[0xde];
    short model;
    char gap[0xfd8 - 0xe0];
    Header* header;
};
struct ModelInfo
{
    struct Methods { void* reserved; void* (*GetModel)(ModelInfo*, int); };
    Methods* methods;
};
struct Follower
{
    char pad[0x10];
    void* user;
    char gap[0x328 - 0x18];
    char collision[0x78];
    Handle owner;
    char gap2[0xb14 - 0x3a4];
    int bone;
};
struct ShapeInfo
{
    char *data, *planes, *geometry, *indices, *vertices, *edges;
    int type, flags;
    Vector center;
    float radius;
};
struct Matrix { float transform[3][4]; };
extern ModelInfo* modelinfo_14D4EC360;
extern void LoadHeader_140B4F170(Entity*);
extern Matrix* GetTransform_140B72D70(void*, Matrix*);
extern void AddShape_1402DCBF0(void*, ShapeInfo*, Matrix*, void*, int);
}
using namespace BoneFollower;

// @decomp va=0x140d7c050 symbol=AddBoneFollowerShape status=cleaned name=CBoneFollower::vfunc_10 subsys=server_and_world
extern "C" void AddBoneFollowerShape(Follower* self, void* output)
{
    Entity* entity = self->owner.Get();
    if (!entity->header && modelinfo_14D4EC360->methods->GetModel(modelinfo_14D4EC360, entity->model))
        LoadHeader_140B4F170(entity);
    Header* header = entity->header;
    if (!header || !header->studio)
        header = nullptr;
    Studio* studio = header->studio;
    if (!studio->collisionOffset)
        return;
    int index = studio->Bones()[self->bone].shape;
    if (index < 0)
        return;
    char* base = reinterpret_cast<char*>(studio) + studio->collisionOffset;
    CollisionData* collision = reinterpret_cast<CollisionData*>(base);
    Shape& shape = collision->shapes[index];
    ShapeInfo info;
    info.data = base + shape.data;
    info.planes = base + collision->planes;
    info.geometry = base + shape.geometry;
    info.indices = base + shape.indices;
    info.vertices = base + collision->vertices;
    info.edges = base + collision->edges;
    info.type = shape.type;
    info.flags = 0;
    info.center = shape.center;
    info.radius = shape.radius;
    Matrix matrix;
    AddShape_1402DCBF0(output, &info, GetTransform_140B72D70(self->collision, &matrix), self->user, 0);
}
