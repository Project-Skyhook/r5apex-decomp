// Server AI CAI_EnemiesListSaveRestoreOps helper: save enemies.
#include "tier0/platform.h"

namespace
{
struct EnemyInfo
{
    byte data[0x6c];
};
struct Links
{
    byte left, right, parent, tag;
};
struct Entry
{
    Links links;
    byte key[12];
    EnemyInfo* info;
};
struct EnemyList
{
    void* compare;
    Entry* elements;
    size_t capacity, grow;
    byte root, count;
};
struct Field
{
    EnemyList* list;
};
extern "C" const Links* GetLinks_140F3F8A0(EnemyList*, byte);
extern "C" void RemoveAll_140F35B90(EnemyList*);
extern "C" void Delete_14117FCF0(void*, size_t);

static FORCEINLINE byte First(EnemyList* list)
{
    byte i = list->root;
    while (GetLinks_140F3F8A0(list, i)->left != 0xff)
        i = GetLinks_140F3F8A0(list, i)->left;
    return i;
}

static FORCEINLINE byte Next(EnemyList* list, byte i)
{
    if (GetLinks_140F3F8A0(list, i)->right != 0xff)
    {
        i = GetLinks_140F3F8A0(list, i)->right;
        while (GetLinks_140F3F8A0(list, i)->left != 0xff)
            i = GetLinks_140F3F8A0(list, i)->left;
        return i;
    }
    byte parent = GetLinks_140F3F8A0(list, i)->parent;
    while (GetLinks_140F3F8A0(list, GetLinks_140F3F8A0(list, i)->parent)->right == i)
    {
        i = parent;
        if (i == 0xff)
            break;
        parent = GetLinks_140F3F8A0(list, i)->parent;
    }
    return parent;
}
}

namespace
{
struct Save
{
    struct Methods
    {
        void* reserved[4];
        void (*WriteFields)(Save*, EnemyInfo*, const void*);
        void* reserved2[7];
        void (*WriteInt)(Save*, const int*, int);
    }* methods;
};
extern "C" byte g_EnemyInfoMap_14172BD60[];
}

// @decomp va=0x140f01ca0 symbol=SaveEnemies_140F01CA0 status=cleaned name=CAI_EnemiesListSaveRestoreOps::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveEnemies_140F01CA0(void*, Field* field, Save* save)
{
    EnemyList* list = field->list;
    int count = list->count;
    save->methods->WriteInt(save, &count, 1);
    for (byte i = First(list); i != 0xff; i = Next(list, i))
        save->methods->WriteFields(save, list->elements[i].info, g_EnemyInfoMap_14172BD60);
}
