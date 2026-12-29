// Server CStringTableSaveRestoreOps helpers: save table string and restore table string.
#include <malloc.h>
#include <string.h>

namespace StringTableOps
{
struct Table
{
    void* unused[8];
    int (*AddString)(Table**, bool, const char*, int, const void*);
    void* reserved;
    const char* (*GetString)(Table**, int);
};
struct Ops { void* methods; Table** table; };
struct Field { int* index; };

struct Save
{
    void* pad[12];
    void (*WriteInt)(Save**, const int*, int);
    void* reserved[9];
    void (*WriteString)(Save**, const char*);
};
struct Restore
{
    void* pad[14];
    int (*ReadInt)(Restore**);
    void* reserved[5];
    void (*ReadString)(Restore**, char*, int, int);
};
}
using namespace StringTableOps;

// @decomp va=0x140d53c80 symbol=SaveTableString status=cleaned name=CStringTableSaveRestoreOps::vfunc_0 subsys=server_and_world
extern "C" void SaveTableString(Ops* ops, Field* field, Save** save)
{
    const char* str = (*ops->table)->GetString(ops->table, *field->index);
    int length = int(strlen(str)) + 1;
    (*save)->WriteInt(save, &length, 1);
    (*save)->WriteString(save, str);
}

// @decomp va=0x140d53cf0 symbol=RestoreTableString status=cleaned name=CStringTableSaveRestoreOps::vfunc_1 subsys=server_and_world
extern "C" void RestoreTableString(Ops* ops, Field* field, Restore** restore)
{
    int* index = field->index;
    int length = (*restore)->ReadInt(restore);
    char* str = static_cast<char*>(_alloca((length + 15) & ~15));
    (*restore)->ReadString(restore, str, length, length);
    *index = (*ops->table)->AddString(ops->table, true, str, -1, nullptr);
}
