// Server AI activity playback at target point helper.
namespace AIPlay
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
struct Vector { float x,y,z; };
struct Activity { int index; int flags; };
extern Activity* activities_1657892E8;
extern char lookup_1657895E0[];
extern int Lookup_140C95E10(void*, const char*);
extern bool IsInterruptable_140ED66E0(NPC*);
extern const char* GetSequenceName_140B4CCF0(NPC*, int);
extern const char* GetDebugName_140B61E30(NPC*);
extern void Error_1408DDB70(const char*, ...);
extern const char* GetActivityName_140B38F20(int);
extern int SelectSequence_140B4C6F0(NPC*, int, void*, int);
extern void Transform_140E8FFC0(NPC*, const Vector&, const Vector&, Vector&, Vector&);
extern void SetActivity_140E96D60(NPC*, int, int, int, int);
extern void Start_140B455D0(NPC*, int, const Vector&, const Vector&, float);
extern void Refresh_140EB9860(NPC*);
}
using namespace AIPlay;

// @decomp va=0x140eba200 symbol=AI_PlayActivityAtPoint_140EBA200 status=cleaned name=AI_PlayActivityAtPoint subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_PlayActivityAtPoint_140EBA200(NPC* self, const char* name, const Vector& origin, const Vector& angles, float duration)
{
    if (!IsInterruptable_140ED66E0(self))
    {
        Error_1408DDB70("AI %s - %s not interruptable, check IsInterruptable before playing scripted animation",
                        GetDebugName_140B61E30(self), GetSequenceName_140B4CCF0(self, self->sequence));
        return;
    }

    int index = Lookup_140C95E10(lookup_1657895E0, name);
    Activity* entry = index < 0 ? nullptr : &activities_1657892E8[index];
    if (!entry || entry->index == -1)
    {
        Error_1408DDB70("Activity '%s' does not exist", name);
        return;
    }

    int activity = entry->index;
    int sequence = SelectSequence_140B4C6F0(self, activity, self->modifiers, self->count);
    if (sequence == -1)
    {
        const char* model = self->model ? self->model : "";
        const char* activityName = GetActivityName_140B38F20(activity);
        Error_1408DDB70("No sequence available for activity '%s' with model '%s'",
                        activityName, model);
        return;
    }

    Vector pos, rot;
    Transform_140E8FFC0(self, origin, angles, pos, rot);
    SetActivity_140E96D60(self, activity, sequence, activity, activity);
    self->activity = activity;
    Start_140B455D0(self, sequence, pos, rot, duration);
    Refresh_140EB9860(self);
}
