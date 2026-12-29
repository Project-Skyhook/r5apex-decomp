// Server AI movement and ideal activity selection helpers.
namespace AIIdealActivity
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
    char pad3[0x5a6c - 0xfe0];
    int state;
    char pad4[0x40];
    int ideal, sequence, translated, requested;
    char pad5[0x5b40 - 0x5ac0];
    int settings;
};
extern ModelInfo* models_14D4EC360;
extern void LockStudioHdr_140B4F170(NPC*);
extern void Translate_140E96BC0(NPC*, int, int*, int*, int*);

static __forceinline void SetIdealActivity(NPC* self, int activity)
{
    int index = self->modelIndex;
    if (!self->header && models_14D4EC360->GetModel(index))
        LockStudioHdr_140B4F170(self);
    Header* header = self->header;
    if (!header || !header->studio)
        return;
    self->ideal = activity;
    if (activity == 441)
        return;
    int* requested = &self->requested;
    int* translated = &self->translated;
    int* sequence = &self->sequence;
    if (activity == 442)
    {
        *requested = activity;
        *translated = activity;
        *sequence = self->sequence;
        return;
    }
    Translate_140E96BC0(self, activity, sequence, translated, requested);
}
}
using namespace AIIdealActivity;

namespace AIIdealActivity
{
struct Settings { char pad[0x1a50]; bool run; char pad2[0x1e10 - 0x1a51]; };
extern Settings* settings_165E4B850;
}

// @decomp va=0x140ed59e0 symbol=AI_SelectMovementActivity_140ED59E0 status=cleaned name=AI_SelectMovementActivity subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_SelectMovementActivity_140ED59E0(NPC* self)
{
    if (settings_165E4B850[self->settings].run && self->state == 3)
        SetIdealActivity(self, 4);
    else
        SetIdealActivity(self, 2);
}
// @decomp va=0x140e96f40 symbol=AI_SetIdealActivity_140E96F40 status=cleaned name=AI_SetIdealActivity subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_SetIdealActivity_140E96F40(NPC* self, int activity)
{
    SetIdealActivity(self, activity);
}
