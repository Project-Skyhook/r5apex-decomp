// Server AI NPC activity change helper.
namespace AIChangeActivity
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
    char pad2[0xd04 - 0xe0];
    int activity;
    char pad3[0xfd8 - 0xd08];
    Header* header;
    int sequence;
    char pad4[0x5ac0 - 0xfe4];
    bool changed;
    char pad5[7];
    int seed;
    char pad6[0x5b40 - 0x5acc];
    int settings;
};
extern ModelInfo* models_14D4EC360;
extern void LockStudioHdr_140B4F170(NPC*);
struct Settings { char pad[0x1a5a]; bool enabled; char pad2[0x1e10 - 0x1a5b]; };
extern Settings* settings_165E4B850;
extern int Seed_140B40940(Header*, int, int);
extern void SetIdealActivity_140E96F40(NPC*, int);
}
using namespace AIChangeActivity;

// @decomp va=0x140e99090 symbol=AI_ChangeActivity_140E99090 status=cleaned name=AI_ChangeActivity subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_ChangeActivity_140E99090(NPC* self, bool success)
{
    if (!settings_165E4B850[self->settings].enabled)
        return;
    if (self->activity != 130 && self->activity != 133)
        return;
    int base = self->activity == 130 ? 130 : 133;
    int sequence = self->sequence;
    if (sequence != -1)
    {
        int index = self->modelIndex;
        if (!self->header && models_14D4EC360->GetModel(index))
            LockStudioHdr_140B4F170(self);
        Header* header = self->header;
        if (!header || !header->studio)
            header = nullptr;
        self->seed = Seed_140B40940(header, base, sequence);
    }
    int activity = success ? (self->activity == 130 ? 131 : 134)
                           : (self->activity == 130 ? 132 : 135);
    if (self->activity == activity)
        self->activity = 0;
    SetIdealActivity_140E96F40(self, activity);
    self->changed = true;
}
