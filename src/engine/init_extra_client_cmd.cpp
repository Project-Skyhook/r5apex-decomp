// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
// Source Engine: Initializes extra client commands allowed to execute on clients.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <string.h>

struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};

struct StringLinks
{
    int left;
    int right;
    int parent;
    int tag;
};

struct FileKey
{
    const char* name;
    int index;
};

struct StringNode : StringLinks
{
    FileKey key;
};

struct StringTree
{
    bool (*lessFunc)(const FileKey*, const FileKey*);
    StringNode* elements;
    int allocationCount;
    int growSize;
    u8 pad18[8];
    int root;
};

extern "C" IMemAlloc* g_Global_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" StringTree g_Global_141732B10;
extern "C" StringLinks* TreeLinks_140226540(StringTree* tree, int index);
extern "C" int TreeInsert_140223970(StringTree* tree, const FileKey* key);

static FORCEINLINE char* DupString(const char* src)
{
    IMemAlloc* m = g_Global_14D40B538;
    if (!m)
    {
        m = CreateGlobalMemAlloc_140462930();
        g_Global_14D40B538 = m;
    }
    char* dst = static_cast<char*>(m->Alloc(strlen(src) + 1));
    if (dst)
        strcpy(dst, PointerOps::ThroughCarry(src));
    return dst;
}

static FORCEINLINE int FindString(StringTree* tree, const char* name)
{
    FileKey key;
    key.name = name;
    int current = tree->root;
    while (current != -1)
    {
        if (tree->lessFunc(&key, &tree->elements[current].key))
            current = TreeLinks_140226540(tree, current)->left;
        else if (tree->lessFunc(&tree->elements[current].key, &key))
            current = TreeLinks_140226540(tree, current)->right;
        else
            return current;
    }
    return -1;
}

static FORCEINLINE void InsertExtraCmd(const char* cmd)
{
    if (FindString(&g_Global_141732B10, cmd) == -1)
    {
        FileKey key;
        key.name = DupString(cmd);
        TreeInsert_140223970(&g_Global_141732B10, &key);
    }
}

// @decomp va=0x1402059c0 symbol=InitExtraClientCmdCanExecuteVars status=cleaned name=InitExtraClientCmdCanExecuteVars subsys=engine_core
extern "C" DECOMP_NOINLINE void InitExtraClientCmdCanExecuteVars()
{
    InsertExtraCmd("cancelselect");
    InsertExtraCmd("menuselect");
    InsertExtraCmd("playgamesound");
    InsertExtraCmd("_cl_classmenuopen");
    InsertExtraCmd("cl_buy_favorite");
    InsertExtraCmd("voice_modenable");
    InsertExtraCmd("togglescores");
    if (FindString(&g_Global_141732B10, "spec_next") == -1)
    {
        FileKey key;
        const char* src = "spec_next";
        IMemAlloc* m = g_Global_14D40B538;
        if (!m)
        {
            m = CreateGlobalMemAlloc_140462930();
            g_Global_14D40B538 = m;
        }
        char* dst = static_cast<char*>(m->Alloc(strlen(src) + 1));
        if (dst)
        {
            u64 offset = reinterpret_cast<u64>(dst) - reinterpret_cast<u64>(src);
            u64 cursor = reinterpret_cast<u64>(src);
            char ch;
            do
            {
                ch = *reinterpret_cast<const char*>(cursor);
                *reinterpret_cast<char*>(cursor + offset) = ch;
                ++cursor;
            } while (ch);
        }
        key.name = dst;
        TreeInsert_140223970(&g_Global_141732B10, &key);
    }
    InsertExtraCmd("spec_prev");
    InsertExtraCmd("spec_mode");
    InsertExtraCmd("spec_menu");
    InsertExtraCmd("spec_autodirector");
    FileKey lastKey;
    if (FindString(&g_Global_141732B10, "cc_lookup_crc") == -1) { lastKey.name = DupString("cc_lookup_crc"); TreeInsert_140223970(&g_Global_141732B10, &lastKey); }
    if (FindString(&g_Global_141732B10, "playgamesound") == -1) { lastKey.name = DupString("playgamesound"); TreeInsert_140223970(&g_Global_141732B10, &lastKey); }
}
