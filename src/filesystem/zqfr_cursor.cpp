#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include <new>

namespace
{
struct Node { u16 left, right, parent, tag; int key; };
struct Table
{
    void* reserved;
    Node* nodes;
    byte pad[16];
    u16 root;
    byte pad2[14];
    bool insensitive;
    u16 hash;
    const char* search;
};
struct Cursors
{
    void** data;
    byte pad[16];
    int count;
    int reserved;
};
struct Input
{
    byte pad[0x1840];
    Cursors cursors;
    Table paths;
};
static_assert(offsetof(Input, paths) == offsetof(Input, cursors) + sizeof(Cursors), "Symbol table follows cursor storage");
struct Files
{
    struct Methods
    {
        void* slots[17];
        void (*Resolve)(Files*, const char*, const char*, char*, size_t, int, void*);
        void* pad[30];
        void (*Cache)(Files*, const char*);
    }* methods;
};
extern "C" {
extern Files* g_Files_14D40B390;
void NormalizeCase_1411C1878(char*);
u16 HashFold_140472550(const char*);
u16 Hash_140472500(const char*);
bool Less_14047FF00(Table*, const int*, const int*);
Node* RBTree_Links_140481fc0(Table*, u16);
u16* Insert_140480280(Table*, u16*, const char*);
void Grow_140226BF0(Cursors*, int, int);
__declspec(dllimport) void* LoadCursorFromFileA(const char*);
}
}

// @decomp va=0x1403a11e0 symbol=LoadFileCursor_1403A11E0 status=cleaned name=LoadFileCursor subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* LoadFileCursor_1403A11E0(Input* self, const char* file, const char* pathId)
{
    if (!g_Files_14D40B390)
        return nullptr;
    char path[512];
    char resolved[512];
    std::strncpy(path, file, sizeof(path));
    path[511] = 0;
    NormalizeCase_1411C1878(path);
    for (char* p = path; *p; ++p)
        if (*p == '/' || *p == '\\')
            *p = '\\';

    Table& table = self->paths;
    table.search = path;
    static_cast<volatile Table&>(table).hash = table.insensitive ? HashFold_140472550(path) : Hash_140472500(path);
    union { int key; u16 id; };
    key = -1;
    u16 index = static_cast<volatile Table&>(table).root;
    while (index != 0xffff)
    {
        Node& node = table.nodes[index];
        if (Less_14047FF00(&table, &key, &node.key))
            index = RBTree_Links_140481fc0(&table, index)->left;
        else if (Less_14047FF00(&table, &node.key, &key))
            index = RBTree_Links_140481fc0(&table, index)->right;
        else
            break;
    }
    table.search = nullptr;
    table.hash = 0;
    if (index != 0xffff)
        return self->cursors.data[index];

    g_Files_14D40B390->methods->Cache(g_Files_14D40B390, path);
    g_Files_14D40B390->methods->Resolve(g_Files_14D40B390, path, pathId, resolved, sizeof(resolved), 0, nullptr);
    void* cursor = LoadCursorFromFileA(resolved);

    // The symbol insertion reuses the lookup key storage.
    ::new (&id) u16;
    u64 addr;
    _addcarry_u64(0, reinterpret_cast<u64>(&self->cursors), sizeof(Cursors), &addr);
    Insert_140480280(reinterpret_cast<Table*>(addr), &id, path);
    int i = id;
    if (self->cursors.count <= i)
    {
        int desired = i + 1;
        if (self->cursors.count < desired)
            Grow_140226BF0(&self->cursors, self->cursors.count, desired - self->cursors.count);
    }
    self->cursors.data[i] = cursor;
    return cursor;
}

