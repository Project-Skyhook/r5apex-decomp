#include "tier1/utl_tree_ops.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 48>;

struct Allocator
{
    void (**vtable)(Allocator*, void*);
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void Tree_Unlink_140A24F60(Tree*, u16);

struct Storage
{
    void** data;
    s64 capacity;
    s64 growth;

    FORCEINLINE void Purge()
    {
        if (growth >= 0)
        {
            void** old = data;
            if (old)
            {
                Allocator* allocator = g_MemAlloc_14D40B538;
                if (!allocator)
                {
                    allocator = CreateGlobalMemAlloc_140462930();
                    old = data;
                    g_MemAlloc_14D40B538 = allocator;
                }
                allocator->vtable[5](allocator, old);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};
struct PointerArray
{
    Storage storage;
    s32 size;

    FORCEINLINE void Erase(void* pointer)
    {
        s32 index = 0;
        for (; index < size; ++index)
        {
            if (storage.data[index] == pointer)
                goto found;
        }
        return;

    found:
        if (index != -1 && size > 0)
        {
            if (index != size - 1)
                storage.data[index] = storage.data[size - 1];
            --size;
        }
    }
};
struct Record
{
    u16 left, right, parent, tag;
    Storage key;
    s64 keyLength;
    PointerArray* values;
};
struct Table
{
    byte prefix[0x3d8];
    Tree keys;

    FORCEINLINE Record& At(u16 index)
    {
        return reinterpret_cast<Record*>(keys.m_pElements)[index];
    }
};
}

// @decomp va=0x140a248c0 symbol=EraseIndexedPointer_140A248C0 status=cleaned name=ScriptMenu::vfunc_237 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void EraseIndexedPointer_140A248C0(Table* table, u16 index, void* value)
{
    table->At(index).values->Erase(value);
    PointerArray* values = table->At(index).values;
    if (table->At(index).values->size != 0)
        return;

    if (values)
    {
        values->size = 0;
        values->storage.Purge();
        values->storage.Purge();
        SizedDelete_14117FCF0(values, sizeof(PointerArray));
    }

    Tree* tree = &table->keys;
    if (index == 0xffffu)
        return;

    Tree_Unlink_140A24F60(tree, index);
    Record& record = reinterpret_cast<Record*>(tree->m_pElements)[index];
    record.keyLength = 0;
    record.key.Purge();
    reinterpret_cast<Record*>(tree->m_pElements)[index].left = index;
    reinterpret_cast<Record*>(tree->m_pElements)[index].right = tree->m_FirstFree;
    --reinterpret_cast<u16*>(&tree->m_Root)[1];
    tree->m_FirstFree = index;
}
