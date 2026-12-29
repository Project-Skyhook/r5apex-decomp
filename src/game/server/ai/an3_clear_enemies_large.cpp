// Server AI CAI_EnemiesListSaveRestoreOps helper: clear enemies.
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

// @decomp va=0x140f02010 symbol=ClearEnemies_140F02010 status=cleaned name=CAI_EnemiesListSaveRestoreOps::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearEnemies_140F02010(void*, Field* field)
{
    EnemyList* list = field->list;
    for (byte i = First(list); i != 0xff; i = Next(list, i))
        Delete_14117FCF0(list->elements[i].info, sizeof(EnemyInfo));
    RemoveAll_140F35B90(list);
}
