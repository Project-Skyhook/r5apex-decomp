#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Map { byte pad[16]; const char* name; };
struct Behavior { void** methods; };
struct NPC { void** methods; byte pad[0x5a08 - 8]; Behavior* current; };
struct Restore { void** methods; };
using Count = int (*)(NPC*);
using List = Behavior** (*)(NPC*);
using Begin = void (*)(Restore*, char*);
using Open = void (*)(Restore*);
using Close = void (*)(Restore*);
using ReadShort = void (*)(Restore*, short*, int, int);
using ReadBool = void (*)(Restore*, bool*, int, int);
using ReadString = void (*)(Restore*, char*, int, int);
using GetMap = Map* (*)(Behavior*);
using ReadBehavior = void (*)(Behavior*, Restore*);
extern "C" int RestoreBase_140EB68F0(NPC*, Restore*);
extern "C" int CompareName_1411C3A50(const char*, const char*);

static FORCEINLINE const char* ClassName(Behavior* behavior)
{
    return reinterpret_cast<GetMap>(behavior->methods[0])(behavior)->name;
}

static FORCEINLINE int RestoreList(Restore* save, Behavior** list, int count)
{
    char block[32];
    int active = -1;
    reinterpret_cast<Begin>(save->methods[6])(save, block);
    if (CompareName_1411C3A50(block, "AI_Behaviors") == 0)
    {
        short version;
        reinterpret_cast<ReadShort>(save->methods[12])(save, &version, 1, 0);
        if (version == 2)
        {
            short entries;
            reinterpret_cast<ReadShort>(save->methods[12])(save, &entries, 1, 0);
            for (int i = 0; i < entries; ++i)
            {
                reinterpret_cast<Open>(save->methods[5])(save);
                char name[256];
                reinterpret_cast<ReadString>(save->methods[20])(save, name, 256, 0);
                bool current;
                reinterpret_cast<ReadBool>(save->methods[16])(save, &current, 1, 0);
                for (int j = 0; j < count; ++j)
                {
                    if (strcmp(ClassName(list[j]), name) == 0)
                    {
                        if (current)
                            active = j;
                        reinterpret_cast<ReadBehavior>(list[j]->methods[27])(list[j], save);
                    }
                }
                reinterpret_cast<Close>(save->methods[8])(save);
            }
        }
    }
    reinterpret_cast<Close>(save->methods[8])(save);
    return active;
}
}

// @decomp va=0x140ede960 symbol=AI_RestoreBehaviors_140EDE960 status=cleaned name=AI_RestoreBehaviors subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_RestoreBehaviors_140EDE960(NPC* self, Restore* save)
{
    int result = RestoreBase_140EB68F0(self, save);
    if (result)
    {
        int count = reinterpret_cast<Count>(self->methods[416])(self);
        Behavior** list = reinterpret_cast<List>(self->methods[415])(self);
        int active = RestoreList(save, list, count);
        if (active != -1)
            self->current = reinterpret_cast<List>(self->methods[415])(self)[active];
        else
            reinterpret_cast<NPC*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))))->current = nullptr;
    }
    return result;
}

