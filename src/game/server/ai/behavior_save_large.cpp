// Server AI behavior list save-restore serialization helper.
#include <string.h>

namespace AIBehaviorSave
{
struct Map { char pad[16]; const char* name; };
struct Behavior { void** methods; };
struct NPC { void** methods; char pad[0x5a08 - 8]; Behavior* current; };
struct Save { void** methods; };
using Count = int (*)(NPC*);
using List = Behavior** (*)(NPC*);
using Begin = void (*)(Save*, const char*);
using Open = void (*)(Save*);
using Close = void (*)(Save*);
using WriteShort = void (*)(Save*, short*, int);
using WriteBool = void (*)(Save*, bool*, int);
using WriteString = void (*)(Save*, const char*);
using GetMap = Map* (*)(Behavior*);
using WriteBehavior = void (*)(Behavior*, Save*);
extern int SaveBase_140EB6640(NPC*, Save*);
extern const char* behaviorName_14172B8F0;

static __forceinline const char* ClassName(Behavior* behavior)
{
    return reinterpret_cast<GetMap>(behavior->methods[0])(behavior)->name;
}
}
using namespace AIBehaviorSave;

// @decomp va=0x140ede800 symbol=AI_SaveBehaviors_140EDE800 status=cleaned name=AI_SaveBehaviors subsys=ai_and_nav
extern "C" __declspec(noinline) int AI_SaveBehaviors_140EDE800(NPC* self, Save* save)
{
    int result = SaveBase_140EB6640(self, save);
    if (result)
    {
        int count = reinterpret_cast<Count>(self->methods[416])(self);
        Behavior** list = reinterpret_cast<List>(self->methods[415])(self);
        Behavior* active = self->current;
        reinterpret_cast<Begin>(save->methods[7])(save, "AI_Behaviors");
        short value = 2;
        reinterpret_cast<WriteShort>(save->methods[10])(save, &value, 1);
        value = static_cast<short>(count);
        reinterpret_cast<WriteShort>(save->methods[10])(save, &value, 1);
        for (int i = 0; i < count; ++i)
        {
            if (strcmp(ClassName(list[i]), behaviorName_14172B8F0) == 0)
                continue;
            reinterpret_cast<Open>(save->methods[6])(save);
            void** methods = save->methods;
            const char* name = ClassName(list[i]);
            reinterpret_cast<WriteString>(methods[22])(save, name);
            bool current = active == list[i];
            reinterpret_cast<WriteBool>(save->methods[14])(save, &current, 1);
            reinterpret_cast<WriteBehavior>(list[i]->methods[26])(list[i], save);
            reinterpret_cast<Close>(save->methods[8])(save);
        }
        reinterpret_cast<Close>(save->methods[8])(save);
    }
    return result;
}
