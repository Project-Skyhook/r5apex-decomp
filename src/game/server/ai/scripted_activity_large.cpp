// Server AI scripted activity playback helper.
namespace AIActivity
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
    int sequence;
};
extern ModelInfo* models_14D4EC360;
extern void LockStudioHdr_140B4F170(NPC*);
extern int LookupActivity_140B41320(Header*, const char*);
extern void Error_1408DDB70(const char*, ...);
extern int FindLayer_140CCEBD0(NPC*, int);
extern void RemoveLayer_140CCED40(NPC*, int, float, float);
}
using namespace AIActivity;


struct Activity { int index; int flags; };
extern Activity* activities_1657892E8;
extern char lookup_1657895E0[];
extern int Lookup_140C95E10(void*, const char*);
extern bool IsInterruptable_140ED66E0(NPC*);
extern const char* GetSequenceName_140B4CCF0(NPC*, int);
extern const char* GetDebugName_140B61E30(NPC*);
extern void PlayActivity_140EBA070(NPC*, int, float);
extern void Restart_140CC92B0(NPC*);

// @decomp va=0x140eba130 symbol=AI_PlayScriptedActivity_140EBA130 status=cleaned name=AI_PlayScriptedActivity subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_PlayScriptedActivity_140EBA130(NPC* self, const char* name, bool restart, float duration)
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
    PlayActivity_140EBA070(self, entry->index, duration);
    if (restart)
        Restart_140CC92B0(self);
}
