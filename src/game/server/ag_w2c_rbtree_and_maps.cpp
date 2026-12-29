// Server red-black tree insertion, entity cache insertion, and script key-value setter.

#include "tier0/platform.h"
#include "vscript/script_numeric.h"
#include <intrin.h>
#include <string.h>

namespace AgW2CRBTreeAndMaps
{

struct RBLinks
{
    u16 left;
    u16 right;
    u16 parent;
    u16 color;
};

struct StrKey
{
    const char* data;
    u8 pad08[0x10];
    size_t len;
};

struct StrRBNode
{
    u16 left;
    u16 right;
    u16 parent;
    u16 color;
    u8 key[0x20];
};

struct StrRBTree
{
    bool (*lessFunc)(const StrKey* a, const StrKey* b);
    StrRBNode* m_pElements;
    u8 pad10[0x10];
    u16 m_Root;
    u16 m_NumElements;
};

struct CacheRBNode
{
    u16 left;
    u16 right;
    u16 parent;
    u16 color;
    s32 key;
};

struct CacheRBTree
{
    bool (*lessFunc)(const s32* a, const s32* b);
    CacheRBNode* m_pElements;
    u8 pad10[0x10];
    u16 m_Root;
    u16 m_NumElements;
};

struct HandleObj
{
    u8 pad00[0x08];
    s32 id;
};

struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

struct Variant
{
    u64 value;
    u32 type;
    u32 flags;
};

struct ScriptVariant
{
    Variant data;
    int* refs;
};

static IMemAlloc* g_pMemAlloc;

extern "C"
{
    RBLinks* RBTreeLinks_140D289A0(void* tree, u16 idx);
    u16 RBTreeNewNode_140D287B0(void* tree);
    void RBTreeRebalance_140D296D0(void* tree, u16 idx);
    void CUtlString_Set_14047FA30(void* str, const char* src, size_t len);
    extern const char g_EmptyStr_141324120[];

    extern CacheRBTree g_EntityCache_1427BCBB8;
    u16 CacheRBTree_Find_140E5BBC0(CacheRBTree* tree, const s32* key);
    RBLinks* CacheRBTree_Links_140E7E3D0(CacheRBTree* tree, u16 idx);
    u16 CacheRBTree_NewNode_140E7E200(CacheRBTree* tree);
    void CacheRBTree_Rebalance_140E7F4C0(CacheRBTree* tree, u16 idx);

    IMemAlloc* CreateGlobalMemAlloc_140462930();
    void ReadVariant_1410598C0(ScriptNumeric::Value*, ScriptVariant*);
    bool SetValue_140B5C010(void*, const char*, const Variant&);
    void PushBool_141061CD0(ScriptNumeric::VM*, int);
    void Release_1405A8E60(ScriptVariant*);
    void Delete_14117FCF0(void*, size_t);
}

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

// @decomp va=0x140d11e40 symbol=StrRBTree_Insert_140D11E40 status=cleaned name=sub_140d11e40 subsys=server_and_world
// Inserts a new CUtlString node into the red-black tree and copies the key string.
extern "C" DECOMP_NOINLINE u16 StrRBTree_Insert_140D11E40(StrRBTree* tree, const StrKey* key)
{
    u16 current = tree->m_Root;
    u16 parent = 0xffff;
    bool leftchild = false;

    while (current != 0xffff)
    {
        parent = current;
        bool less = tree->lessFunc(key, reinterpret_cast<const StrKey*>(&tree->m_pElements[current].key));
        RBLinks* links = RBTreeLinks_140D289A0(tree, current);
        if (less)
        {
            current = links->left;
            leftchild = true;
        }
        else
        {
            current = links->right;
            leftchild = false;
        }
    }

    u16 newNode = RBTreeNewNode_140D287B0(tree);
    StrRBNode* n = &tree->m_pElements[newNode];
    n->parent = parent;
    n->left = 0xffff;
    n->right = 0xffff;
    n->color = 0;

    if (parent != 0xffff)
    {
        if (leftchild)
            tree->m_pElements[parent].left = newNode;
        else
            tree->m_pElements[parent].right = newNode;
    }
    else
    {
        tree->m_Root = newNode;
    }

    RBTreeRebalance_140D296D0(tree, newNode);
    tree->m_NumElements++;

    u8* dst = tree->m_pElements[newNode].key;
    *reinterpret_cast<u64*>(dst + 0x00) = 0;
    *reinterpret_cast<u64*>(dst + 0x08) = 0;
    *reinterpret_cast<u64*>(dst + 0x10) = 0;
    *reinterpret_cast<u64*>(dst + 0x18) = 0;

    const char* s;
    if (key->len == 0)
        s = g_EmptyStr_141324120;
    else
        s = key->data;
    size_t len = 0;
    if (s)
        len = strlen(s) + 1;
    CUtlString_Set_14047FA30(dst, s, len);
    return newNode;
}

// @decomp va=0x140de3350 symbol=EntityCache_Insert_140DE3350 status=cleaned name=sub_140de3350 subsys=server_and_world
// Inserts an entity handle key into the global entity cache red-black tree if not already present.
extern "C" DECOMP_NOINLINE void EntityCache_Insert_140DE3350(u64 self, HandleObj* obj)
{
    s32& key = *reinterpret_cast<s32*>(&self);
    key = obj ? obj->id : -1;
    if (CacheRBTree_Find_140E5BBC0(&g_EntityCache_1427BCBB8, &key) != 0xffff)
        return;

    u16 current = g_EntityCache_1427BCBB8.m_Root;
    u16 parent = 0xffff;
    bool leftchild = false;

    while (current != 0xffff)
    {
        parent = current;
        bool less = g_EntityCache_1427BCBB8.lessFunc(&key, &g_EntityCache_1427BCBB8.m_pElements[current].key);
        RBLinks* links = CacheRBTree_Links_140E7E3D0(&g_EntityCache_1427BCBB8, current);
        if (less)
        {
            current = links->left;
            leftchild = true;
        }
        else
        {
            current = links->right;
            leftchild = false;
        }
    }

    u16 newNode = CacheRBTree_NewNode_140E7E200(&g_EntityCache_1427BCBB8);
    CacheRBNode* elems = g_EntityCache_1427BCBB8.m_pElements;
    CacheRBNode& node = elems[newNode];
    node.parent = parent;
    node.left = 0xffff;
    node.right = 0xffff;
    node.color = 0;

    if (parent != 0xffff)
    {
        if (leftchild)
            g_EntityCache_1427BCBB8.m_pElements[parent].left = newNode;
        else
            g_EntityCache_1427BCBB8.m_pElements[parent].right = newNode;
    }
    else
    {
        g_EntityCache_1427BCBB8.m_Root = newNode;
    }

    CacheRBTree_Rebalance_140E7F4C0(&g_EntityCache_1427BCBB8, newNode);
    g_EntityCache_1427BCBB8.m_NumElements++;
    g_EntityCache_1427BCBB8.m_pElements[newNode].key = key;
}

// @decomp va=0x140d19e20 symbol=ScriptSetKeyValue_140D19E20 status=cleaned name=sub_140d19e20 subsys=server_and_world
// Script native that sets a named entity key-value from a variant argument and pushes the boolean result.
extern "C" DECOMP_NOINLINE int ScriptSetKeyValue_140D19E20(ScriptNumeric::VM* vm)
{
    void* receiver;
    if (!ScriptNumeric::SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ScriptVariant value;
    value.data.flags = 0;
    value.data.value = 0;
    value.refs = nullptr;
    __declspec(align(16)) union { __m128 vec; ScriptNumeric::Value arg; Variant data; } temp;
    temp.vec = _mm_loadu_ps(reinterpret_cast<const float*>(&vm->args[2]));
    ReadVariant_1410598C0(&temp.arg, &value);
    int status = 1;
    int* refs;
    if (value.data.flags & 1)
    {
        refs = static_cast<int*>(MemAlloc()->Alloc(sizeof(int)));
        _ReadWriteBarrier();
        value.refs = refs;
        *refs = 1;
    }
    else
    {
        refs = value.refs;
    }
    const char* key = vm->args[1].stringObject + 0x40;
    _mm_storeu_ps(reinterpret_cast<float*>(&temp.data), _mm_loadu_ps(reinterpret_cast<const float*>(&value.data)));
    PushBool_141061CD0(vm, SetValue_140B5C010(receiver, key, temp.data));
    if (refs && --*refs == 0)
    {
        Release_1405A8E60(&value);
        Delete_14117FCF0(value.refs, sizeof(int));
    }
    ScriptNumeric::SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        ScriptNumeric::SQ_HandleError_141055B50(shared->errorHandler, vm);
        status = -1;
    }
    return status;
}

} // namespace AgW2CRBTreeAndMaps
