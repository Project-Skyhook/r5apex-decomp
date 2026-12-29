// Server read pose.
namespace ServerPose
{
struct Vector { float x, y, z; };
struct Quaternion { float x, y, z, w; };
struct Model
{
    char pad[0xfe0];
    int first, second;
};
struct Entity { void** methods; };
struct Pose
{
    int id;
    Vector position;
    Quaternion rotation;
    float scale;
    int second, first;
};
extern void AngleQuaternion_14042EB10(const Vector&, Quaternion&);
}
using namespace ServerPose;

// @decomp va=0x140d81730 symbol=ReadPose_140D81730 status=cleaned name=ReadPose subsys=server_and_world
extern "C" void ReadPose_140D81730(Entity* self, Pose* pose, int id)
{
    using GetVector = Vector* (*)(Entity*, Vector*);
    using GetScale = float (*)(Entity*);
    using GetModel = Model* (*)(Entity*);
    pose->id = id;
    Vector pos;
    Vector* origin = reinterpret_cast<GetVector>(self->methods[0x610 / 8])(self, &pos);
    pose->position.x = origin->x;
    pose->position.y = origin->y;
    pose->position.z = origin->z;
    Vector angles;
    reinterpret_cast<GetVector>(self->methods[0x618 / 8])(self, &angles);
    AngleQuaternion_14042EB10(angles, pose->rotation);
    pose->scale = reinterpret_cast<GetScale>(self->methods[0x5e0 / 8])(self);
    Model* model = reinterpret_cast<GetModel>(self->methods[0x188 / 8])(self);
    if (model)
    {
        pose->second = model->second;
        pose->first = model->first;
    }
}
