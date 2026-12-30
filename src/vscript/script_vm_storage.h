#pragma once

#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptVMStorage
{
struct Object
{
    u32 type, flags;
    union { u64 key; int index; };
};
struct Entry { u64 key; int value; };
struct Bucket { Entry* entries; byte pad[24]; };
struct Table { Bucket* buckets; };
struct Native { u64 id, address; };
struct Node
{
    u16 left, right, parent, tag;
    u64 address, key;
};
struct Tree
{
    void* compare;
    Node* elements;
    byte pad[16];
    u16 root, count;
};
struct State
{
    void* vtable;
    void* vm;
    void* reserved;
    Object root;
    u64 stamp;
    byte pad[16];
    Tree bindings;
    byte gap[0x70];
    Object objects[37];
};
extern "C" State* g_AudioState_14D4EA680;
extern "C" Native g_NativeByPointer_169669A60[];
extern "C" Table g_KeyTable_1660AB280;
extern "C" int Miles_FindKey_1410525D0(Table*, const u64&);
extern "C" void WriteVM_141093CC0(void*, char**, int);
extern "C" Node* TreeLinks_14105B150(Tree*, u16);

static FORCEINLINE int Lookup(u64 key)
{
    Entry entry;
    entry.key = key;
    entry.value = 0;
    unsigned handle = Miles_FindKey_1410525D0(&g_KeyTable_1660AB280, entry.key);
    return g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value;
}

static FORCEINLINE void WriteObject(char*& output, const Object& value)
{
    *reinterpret_cast<Object*>(output) = value;
    Object* saved = reinterpret_cast<Object*>(output);
    if (saved->type & 0x8000000)
        saved->index = Lookup(saved->key);
    output += sizeof(Object);
}

static FORCEINLINE u16 Leftmost(Tree* tree, u16 index)
{
    while (TreeLinks_14105B150(tree, index)->left != 0xffff)
        index = TreeLinks_14105B150(tree, index)->left;
    return index;
}

static FORCEINLINE u16 Next(Tree* tree, u16 index)
{
    if (TreeLinks_14105B150(tree, index)->right != 0xffff)
        return Leftmost(tree, TreeLinks_14105B150(tree, index)->right);
    u16 parent = TreeLinks_14105B150(tree, index)->parent;
    while (TreeLinks_14105B150(tree, TreeLinks_14105B150(tree, index)->parent)->right == index)
    {
        index = parent;
        if (index == 0xffff)
            break;
        parent = TreeLinks_14105B150(tree, index)->parent;
    }
    return parent;
}

static FORCEINLINE u64 NativeId(u64 address)
{
    if (!address)
        return 0;
    u64 key = address >> 4;
    unsigned step = 0;
    int slot = key & 8191;
    while (g_NativeByPointer_169669A60[slot].address != address)
        slot = (static_cast<unsigned>(key) + ++step) & 8191;
    return g_NativeByPointer_169669A60[slot].id;
}

// Save the VM, its cached objects and the native bindings.
#ifdef SCRIPT_VM_STORAGE_IMPLEMENTATION
extern "C" DECOMP_NOINLINE int Miles_SaveVM_141057730(void*, char* output, int size)
#else
static DECOMP_NOINLINE int SaveVM_141057730(void*, char* output, int size)
#endif
{
    State* state = g_AudioState_14D4EA680;
    char* start = output;
    *reinterpret_cast<int*>(output) = 3;
    char* timestamp = output + 4;
    u64 stamp = state->stamp;
    output = timestamp;
    *reinterpret_cast<u64*>(timestamp) = stamp;
    void* vm = state->vm;
    output += 12;
    WriteVM_141093CC0(vm, &output, size - int(output - start));
    WriteObject(output, state->root);
    for (int i = 0; i < 37; ++i)
        WriteObject(output, state->objects[i]);

    Tree* tree = &state->bindings;
    *reinterpret_cast<int*>(output) = tree->count;
    u16 root = tree->root;
    output += 4;
    for (u16 index = Leftmost(tree, root); index != 0xffff; index = Next(tree, index))
    {
        *reinterpret_cast<u64*>(output) = NativeId(state->bindings.elements[index].address);
        int* destination = reinterpret_cast<int*>(output + 8);
        Node* elements = state->bindings.elements;
        output = reinterpret_cast<char*>(destination);
        u64 key = elements[index].key;
        _addcarry_u64(0, key, 0, &key);
        *destination = Lookup(key);
        output += 4;
    }
    return int(output - start);
}
}
