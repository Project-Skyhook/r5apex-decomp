// Server AI movement yaw update helper.
// @decomp-flags /fp:precise
namespace AIMovementYaw
{
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Header { void* data; void* studio; };
struct NPC
{
    char pad[0xde];
    short modelIndex;
    char pad2[0x230 - 0xe0];
    unsigned flags;
    char pad3[0x460 - 0x234];
    float yaw;
    char pad4[0xd04 - 0x464];
    int activity;
    char pad5[0xfd8 - 0xd08];
    Header* header;
    int sequence;
    char pad6[0x59b7 - 0xfe4];
    bool changed;
    char pad7[0x59e0 - 0x59b8];
    int pose;
    char pad8[0x5b90 - 0x59e4];
    int direction;
};
extern ModelInfo* models_14D4EC360;
extern void LockStudioHdr_140B4F170(NPC*);
struct Motor
{
    char pad[8];
    NPC* owner;
    char pad2[0x9c - 0x10];
    float yaw, offset;
};
struct Vector { float x, y, z; };
struct Move { Vector position, direction; };
extern float VecYaw_140C40E80(const Vector*);
extern float SequenceYaw_140B4CA90(NPC*, int);
extern bool HasPose_140CC6E70(NPC*, int, int);
extern float Floor_141201848(float);
extern void CalcAbsPosition_140D00790(NPC*);
extern float AngleDiff_14042FF30(float, float);
extern void SetPoseParameter_140CC6BD0(NPC*, Header*, int, float);
}
using namespace AIMovementYaw;

// @decomp va=0x140f04d50 symbol=AI_UpdateMovementYaw_140F04D50 status=cleaned name=AI_UpdateMovementYaw subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_UpdateMovementYaw_140F04D50(Motor* self, const Move* move)
{
    float yaw = VecYaw_140C40E80(&move->direction);
    int sequence = self->owner->sequence;
    float offset = SequenceYaw_140B4CA90(self->owner, sequence);
    if (offset == 99999.0f)
        offset = 0;
    if (!HasPose_140CC6E70(self->owner, sequence, self->owner->pose))
    {
        float turns = (yaw - offset) / 360.0f;
        self->yaw = (turns - Floor_141201848(turns)) * 360.0f;
        self->offset = offset;
        self->owner->changed = true;
        return;
    }
    else
    {
        NPC* owner = self->owner;
        float desired = 0;
        int activity = owner->activity;
        if ((activity >= 12 && activity <= 16) || (activity >= 27 && activity <= 31))
        {
            switch (owner->direction)
            {
            case 1: desired = yaw; break;
            case 2: desired = yaw - 180.0f; break;
            case 3: desired = yaw - 90.0f; break;
            case 4: desired = yaw + 90.0f; break;
            }
        }
        else
            desired = yaw;
        self->yaw = desired;
        NPC* actor = owner;
        if ((unsigned char)(owner->flags >> 11) & 1)
        {
            CalcAbsPosition_140D00790(owner);
            actor = self->owner;
        }
        float diff = AngleDiff_14042FF30(yaw, owner->yaw);
        int pose = actor->pose;
        if (!actor->header && models_14D4EC360->GetModel(actor->modelIndex))
            LockStudioHdr_140B4F170(actor);
        Header* header = actor->header;
        if (!header || !header->studio)
            header = nullptr;
        SetPoseParameter_140CC6BD0(actor, header, pose, diff);
        self->offset = diff;
    }
    self->owner->changed = true;
}
