// Server AI activity playback helper.
namespace AIPlayActivity
{
struct NPC
{
    char pad[0x68];
    const char* model;
    char pad2[0xfe0 - 0x70];
    int sequence;
    char pad3[0x5ab0 - 0xfe4];
    int activity;
    char pad4[0x1c];
    char modifiers[0x48];
    int count;
};
extern void Error_1408DDB70(const char*, ...);
extern const char* GetActivityName_140B38F20(int);
extern int SelectSequence_140B4C6F0(NPC*, int, void*, int);
extern void SetActivity_140E96D60(NPC*, int, int, int, int);
extern void Start_140B470B0(NPC*, int, float, bool);
extern void Refresh_140EB9860(NPC*);
}
using namespace AIPlayActivity;

// @decomp va=0x140eba070 symbol=AI_PlayActivity_140EBA070 status=cleaned name=AI_PlayActivity subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_PlayActivity_140EBA070(NPC* self, int activity, float duration)
{
    int sequence = SelectSequence_140B4C6F0(self, activity, self->modifiers, self->count);
    if (sequence == -1)
    {
        const char* model = self->model ? self->model : "";
        const char* name = activity == -1 ? "ACT_INVALID" : GetActivityName_140B38F20(activity);
        Error_1408DDB70("No sequence available for activity '%s' with model '%s'", name, model);
        return;
    }
    SetActivity_140E96D60(self, activity, sequence, activity, activity);
    self->activity = activity;
    Start_140B470B0(self, sequence, duration, true);
    Refresh_140EB9860(self);
}
