// Server AI pose parameter decay helper.
// @decomp-flags /fp:precise
namespace AIPoseDecay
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
    char pad2[0xfd8 - 0xe0];
    Header* header;
    char pad3[0x59d8 - 0xfe0];
    int yaw, pitch;
    char pad4[12];
    bool active;
};
extern ModelInfo* models_14D4EC360;
extern void LockStudioHdr_140B4F170(NPC*);
extern float GetPoseParameter_140CC6D30(NPC*, int);
extern void SetPoseParameter_140CC6BD0(NPC*, Header*, int, float);
extern float Approach_14042FE50(float, float, float);
extern float Mod_141201D94(float, float);

static __forceinline void DecayPose(NPC* self, const int& pose, float speed)
{
    float value = GetPoseParameter_140CC6D30(self, pose);
    if (value * value > 0.001)
    {
        float angle = Mod_141201D94(Approach_14042FE50(0.0f, value, speed), 360.0f);
        if (angle > 180.0f)
            angle -= 360.0f;
        else if (angle < -180.0f)
            angle += 360.0f;

        int index = pose;
        if (!self->header && models_14D4EC360->GetModel(self->modelIndex))
            LockStudioHdr_140B4F170(self);
        Header* header = self->header;
        if (!header || !header->studio)
            header = nullptr;
        SetPoseParameter_140CC6BD0(self, header, index, angle);
    }
}
}
using namespace AIPoseDecay;

// @decomp va=0x140e8a640 symbol=AI_DecayPose_140E8A640 status=cleaned name=AI_DecayPose subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_DecayPose_140E8A640(NPC* self)
{
    DecayPose(self, self->yaw, 3.0f);
    DecayPose(self, self->pitch, 2.0f);
    self->active = false;
}
