// @decomp-flags /d2SSAOptimizer-
#include "tier1/utl_tree_ops.h"

namespace
{
using NameTree = UtlTree::CUtlRBTree<int, 32>;
using NameNode = UtlTree::RBNode<int, 32>;

struct FileSearch
{
    u8 pad00[0x2C];
    char name[0x16C];
    NameTree names;
    u8 pad1C8[0x50];
};
static_assert(sizeof(FileSearch) == 0x218, "File search size");

struct BaseFileSystem
{
    u8 pad00[0xC0];
    FileSearch* searches;
};

struct FileKey
{
    const char* name;
    int index;
};

extern "C" bool AdvanceFileSearch_14038AAB0(BaseFileSystem*, FileSearch*);
extern "C" NameNode* TreeLinks_140226540(NameTree*, int);
extern "C" char* DuplicateFileName_1401B3310(const char*);
extern "C" int EngineInsertEntry_140223970(NameTree*, const FileKey*);

DECOMP_FORCEINLINE int FindName(NameTree* tree, const char* name)
{
    FileKey key;
    key.name = name;
    int node = tree->m_Root;
    while (node != -1)
    {
        if (tree->m_LessFunc(&key, tree->m_pElements[node].m_pad))
            node = TreeLinks_140226540(tree, node)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[node].m_pad, &key))
            node = TreeLinks_140226540(tree, node)->m_Right;
        else
            return node;
    }
    return -1;
}
}

// @decomp va=0x14038adc0 symbol=CBaseFileSystem_FindNext status=cleaned name=CBaseFileSystem::FindNext subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CBaseFileSystem_FindNext(BaseFileSystem* self, u16 index)
{
    FileSearch* entry = &self->searches[index];
    while (AdvanceFileSearch_14038AAB0(self, entry))
    {
        const char* name = entry->name;
        if (!name || FindName(&entry->names, name) == -1)
        {
            FileKey key;
            key.name = DuplicateFileName_1401B3310(name);
            key.index = 0;
            EngineInsertEntry_140223970(&entry->names, &key);
            return entry->name;
        }
    }

    return nullptr;
}
