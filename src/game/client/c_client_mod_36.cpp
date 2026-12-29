// Client entities: parses KeyValues properties for C_TriggerSoundscape.
// @decomp-flags /std:c++17

#include "tier0/platform.h"

extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct SoundscapeNames
{
    char playEvent[64];
    char soundscapeName[64];
    char environment[64];
    char soundscape[64];
    char targetName[64];
};
struct SoundscapeTrigger
{
    byte pad00[0xa00];
    int priority;
    float fadeDistance;
    byte padA08[0x90];
    SoundscapeNames* names;
    byte padAA0[8];
    int parentModel;
    byte padAAC[0x20];
    int occlusionAdjustment;
    int floorOcclusionBase;
    int floorOcclusionIncrement;
    uint64_t link;
    byte padAE0[0x88];
    uint64_t linkTo;
};
struct ModelInfo
{
    struct Methods
    {
        void* pad00[2];
        int (*FindModel)(ModelInfo*, const char*);
    }* methods;
};
extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" unsigned g_SoundscapeLinkCount_16447CB88;
extern "C" void SetModel_1407DBE00(SoundscapeTrigger*, int);
extern "C" double ParseNumber_1411B2F0C(const char*);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" bool SetBaseEntityKeyValue_1407D59C0(SoundscapeTrigger*, const char*, const char*);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}

// @decomp va=0x1406c88b0 symbol=SetSoundscapeTriggerKeyValue_1406C88B0 status=cleaned name=C_TriggerSoundscape::KeyValue subsys=client_entities
extern "C" bool SetSoundscapeTriggerKeyValue_1406C88B0(SoundscapeTrigger* trigger, const char* key, const char* value)
{
    if (Compare_140466D30("model", key) == 0) {
        int model = 0;
        if (value && *value) {
            auto* info = g_ModelInfo_14D413E20;
            const int candidate = info->methods->FindModel(info, value);
            model = candidate < 0 ? 0 : candidate;
        }
        SetModel_1407DBE00(trigger, model);
        return true;
    }
    if (Compare_140466D30("priority", key) == 0) {
        trigger->priority = ParseInteger_1411ADD80(value);
        return true;
    }
    if (Compare_140466D30("fade_dist", key) == 0) {
        trigger->fadeDistance = static_cast<float>(ParseNumber_1411B2F0C(value));
        return true;
    }
    if (const int comparison = Compare_140466D30("play_event", key); comparison == 0) {
        auto* names = trigger->names;
        Copy_1411BD6D0(names->playEvent, value, sizeof(names->playEvent) + comparison);
        names->playEvent[sizeof(names->playEvent) - 1] = 0;
        return true;
    }
    if (const int comparison = Compare_140466D30("soundscape_name", key); comparison == 0) {
        auto* names = trigger->names;
        Copy_1411BD6D0(names->soundscapeName, value, sizeof(names->soundscapeName) + comparison);
        names->soundscapeName[sizeof(names->soundscapeName) - 1] = 0;
        return true;
    }
    if (const int comparison = Compare_140466D30("environment", key); comparison == 0) {
        auto* names = trigger->names;
        Copy_1411BD6D0(names->environment, value, sizeof(names->environment) + comparison);
        names->environment[sizeof(names->environment) - 1] = 0;
        return true;
    }
    if (const int comparison = Compare_140466D30("soundscape", key); comparison == 0) {
        auto* names = trigger->names;
        Copy_1411BD6D0(names->soundscape, value, sizeof(names->soundscape) + comparison);
        names->soundscape[sizeof(names->soundscape) - 1] = 0;
        return true;
    }
    if (const int comparison = Compare_140466D30("targetname", key); comparison == 0) {
        auto* names = trigger->names;
        Copy_1411BD6D0(names->targetName, value, sizeof(names->targetName) + comparison);
        names->targetName[sizeof(names->targetName) - 1] = 0;
        return true;
    }

    if (Compare_140466D30("parentBrushModel", key) == 0) {
        trigger->parentModel = 0;
        Scan_1401DBD60(value, "*%d", &trigger->parentModel);
        return true;
    }
    if (Compare_140466D30("occlusion_adjustment", key) == 0) {
        trigger->occlusionAdjustment = 0;
        return Scan_1401DBD60(value, "%d", &trigger->occlusionAdjustment) == 1;
    }
    if (Compare_140466D30("floor_occlusion_base", key) == 0) {
        Scan_1401DBD60(value, "%d", &trigger->floorOcclusionBase);
        return true;
    }
    if (Compare_140466D30("floor_occlusion_incremental", key) == 0) {
        Scan_1401DBD60(value, "%d", &trigger->floorOcclusionIncrement);
        return true;
    }
    if (Compare_140466D30("link_guid", key) == 0) {
        uint64_t link = 0;
        Scan_1401DBD60(value, "%llx", &link);
        trigger->link = link;
        ++g_SoundscapeLinkCount_16447CB88;
        return true;
    }
    if (Compare_140466D30("link_to_guid_0", key) == 0) {
        uint64_t link = 0;
        Scan_1401DBD60(value, "%llx", &link);
        trigger->linkTo = link;
        return true;
    }
    return SetBaseEntityKeyValue_1407D59C0(trigger, key, value);

}


