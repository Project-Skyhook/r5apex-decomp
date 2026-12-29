// Server CAI_BlendedMotor state reset handler.
namespace AIMotor
{
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Header { void* data; void* studio; };
struct Vector { float x, y, z; void operator=(const Vector& v) { x = v.x; y = v.y; z = v.z; } };
struct NPC
{
    char pad[0xde];
    short modelIndex;
    char pad2[0x230 - 0xe0];
    unsigned flags;
    char pad3[0x450 - 0x234];
    Vector origin;
    char pad4[0xfd8 - 0x45c];
    Header* header;
    char pad5[0x59e4 - 0xfe0];
    int sprintTilt;
};
extern ModelInfo* models_14D4EC360;
extern void LockStudioHdr_140B4F170(NPC*);
extern void SetPoseParameter_140CC6BD0(NPC*, Header*, int, float);
extern void CalcAbsPosition_140D00790(NPC*);

struct Motor
{
    char pad[8];
    NPC* owner;
    char pad2[0xbc - 16];
    bool active;
    char pad3[0x140 - 0xbd];
    bool stateA, stateB;
    char pad4[0x170 - 0x142];
    Vector velocity;
    char pad5[8];
    Vector current, previous;
    float distance;
};

static __forceinline const Vector& GetAbsOrigin(NPC* owner)
{
    if ((unsigned char)(owner->flags >> 11) & 1)
        CalcAbsPosition_140D00790(owner);
    return owner->origin;
}
}
using namespace AIMotor;

// @decomp va=0x140eeee80 symbol=AI_ResetBlendedMotor_140EEEE80 status=cleaned name=CAI_BlendedMotor::ResetBlendedMotor subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_ResetBlendedMotor_140EEEE80(Motor* self)
{
    NPC* owner = self->owner;
    union { int bits; float value; } volatile invalid;
    invalid.bits = 0x7fc00000;
    self->velocity.x = invalid.value;
    self->active = true;
    self->velocity.y = 0;
    self->velocity.z = 0;
    int index = owner->sprintTilt;
    if (index >= 0)
    {
        if (!owner->header && models_14D4EC360->GetModel(owner->modelIndex))
            LockStudioHdr_140B4F170(owner);
        Header* header = owner->header;
        if (!header || !header->studio)
            header = nullptr;
        SetPoseParameter_140CC6BD0(owner, header, index, 0.0f);
        owner = self->owner;
    }
    self->previous = GetAbsOrigin(owner);
    self->current = GetAbsOrigin(self->owner);
    self->distance = 0;
    self->stateA = self->stateB = false;
}
