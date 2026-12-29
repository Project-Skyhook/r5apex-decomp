// Server AI activity layer removal helper.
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

// @decomp va=0x140eb9b60 symbol=AI_RemoveActivityLayer_140EB9B60 status=cleaned name=AI_RemoveActivityLayer subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_RemoveActivityLayer_140EB9B60(NPC* self, const char* name)
{
    int index = self->modelIndex;
    if (!self->header && models_14D4EC360->GetModel(index))
        LockStudioHdr_140B4F170(self);
    Header* header = self->header;
    int activity;
    if (header && header->studio)
    {
        activity = LookupActivity_140B41320(header, name);
        if (activity == -1)
        {
            Error_1408DDB70("Invalid activity: %s", name);
            return;
        }
    }
    else
        activity = 0;
    int layer = FindLayer_140CCEBD0(self, activity);
    if (layer != -1)
        RemoveLayer_140CCED40(self, layer, 0.2f, 0.0f);
}
