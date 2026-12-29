// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Header
{
    byte pad[0xc0];
    int sequenceCount;
    int sequenceOffset;
};
struct VirtualModel
{
    struct Sequence
    {
        void* group;
        void* descriptor;
        void* data;
    };
    byte pad[8];
    Sequence* sequences;
    byte pad2[16];
    int count;
};
struct Studio
{
    byte pad[8];
    Header* header;
    VirtualModel* model;
    byte pad2[0x858 - 0x18];
    void* mapping;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        void* (*GetModel)(ModelInfo*, int);
    }* methods;
};
struct NPC
{
    byte pad[0xde];
    short model;
    byte pad2[0xfd8 - 0xe0];
    Studio* studio;
    byte pad3[0x5ac8 - 0xfe0];
    int seed;
    byte pad4[4];
    unsigned short modifiers[36];
    long long modifierCount;
    int idleSequence, moveSequence;
};
extern "C" ModelInfo* g_Models_14D4EC360;
extern "C" int g_Version_141724334;
extern "C" byte g_Random_14241D000[];
extern "C" int Translate_140E96610(NPC*, int, void*);
extern "C" int SpecialSequence_140ED6560(NPC*);
extern "C" int SelectSequence_140B4C6F0(NPC*, int, unsigned short*, int);
extern "C" void LockStudio_140B4F170(NPC*);
extern "C" bool HasSequences_14033D9C0(Studio*);
extern "C" int GetVersion_14033DF50(Studio*);
extern "C" void SetVersion_14033E070(Studio*, int);
extern "C" int CountSequences_1401D1F60(Studio*);
extern "C" int IndexSequence_140B40390(Studio*, int);
extern "C" void IndexActivity_140B401B0(void*);
extern "C" void* CreateMapping_14033EC70(Studio*);
extern "C" int SelectWeighted_140B40E30(void*, void*, void*, void*, Studio*, int, unsigned short*, int, int);

DECOMP_NOINLINE int SelectSeeded_140B407C0(NPC*, void*, Studio* studio, int activity, unsigned short* modifiers, int count, int seed)
{
    if (!studio || !HasSequences_14033D9C0(studio))
        return -1;
    if (GetVersion_14033DF50(studio) < g_Version_141724334 && HasSequences_14033D9C0(studio))
    {
        for (int i = 0; i < CountSequences_1401D1F60(studio); ++i)
        {
            VirtualModel* model = studio->model;
            if (model ? (i >= model->count || !model->sequences[i].descriptor) : i >= studio->header->sequenceCount)
                continue;
            int fallback = IndexSequence_140B40390(studio, i);
            void* descriptor;
            if (studio->model)
                descriptor = studio->model->sequences[i].descriptor;
            else
            {
                Header* h = studio->header;
                int index = unsigned(i) < unsigned(h->sequenceCount) ? i : fallback;
                descriptor = reinterpret_cast<byte*>(h) + h->sequenceOffset + 0xd0 * index;
            }
            IndexActivity_140B401B0(descriptor);
        }
        SetVersion_14033E070(studio, g_Version_141724334);
    }
    if (!studio->mapping)
        studio->mapping = CreateMapping_14033EC70(studio);
    return SelectWeighted_140B40E30(studio->mapping, nullptr, g_Random_14241D000, nullptr, studio,
                                    activity, modifiers, count, seed);
}

FORCEINLINE int Select(NPC* npc, long long count, unsigned short* modifiers, int activity, int seed)
{
    if (seed == -1)
        return SelectSequence_140B4C6F0(npc, activity, modifiers, int(count));
    if (!npc->studio && g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, npc->model))
        LockStudio_140B4F170(npc);
    Studio* studio = npc->studio;
    return SelectSeeded_140B407C0(npc, nullptr, studio && studio->header ? studio : nullptr, activity, modifiers, int(count), seed);
}
}

// @decomp va=0x140e96bc0 symbol=ResolveActivity_140E96BC0 status=cleaned name=ResolveActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResolveActivity_140E96BC0(NPC* npc, int activity, int* seq, int* translated, void* context)
{
    *seq = -1;
    *translated = Translate_140E96610(npc, activity, context);
    if (activity == 43)
        *seq = SpecialSequence_140ED6560(npc);
    else if (npc->idleSequence != -1 && activity >= 1 && activity <= 5)
        *seq = npc->idleSequence;
    else if (npc->moveSequence != -1 && activity == 44)
        *seq = npc->moveSequence;
    if (*seq == -1)
    {
        auto* modifiers = npc->modifiers;
        int seed = npc->seed;
        int selected = *translated;
        long long count = npc->modifierCount;
        *seq = Select(npc, count, modifiers, selected, seed);
        if (*seq == -1)
        {
            if (*translated == 20)
            {
                *translated = 11;
                *seq = SelectSequence_140B4C6F0(npc, *translated, npc->modifiers, int(npc->modifierCount));
            }
            if (*translated >= 37 && *translated <= 42)
            {
                *translated = Translate_140E96610(npc, 20, context);
                *seq = SelectSequence_140B4C6F0(npc, *translated, npc->modifiers, int(npc->modifierCount));
            }
        }
        if (*seq == -1)
            *seq = 0;
    }
    npc->seed = -1;
}
