#include <intrin.h>
#include <string.h>
#include "tier1/utl_buffer_purge.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        reinterpret_cast<u16*>(&type)[0] = 0;
        reinterpret_cast<u16*>(&type)[1] = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};


struct Node;
struct Entry {
    Node* node;
    int prev, next;
};
struct Picks {
    BufferCleanup::Buffer storage;
    int count;
    FORCEINLINE ~Picks()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};
struct Node
{
    byte pad[0x27c];
    int id;
    byte gap[0x10];
    Node** children;
    byte gap2[0x10];
    int count, reserved;
    bool expanded;
};
struct Tree
{
    struct Methods {
        void* slots[56];
        void (*Post)(Tree*, KeyValues*);
        void* more[195];
        void (*Select)(Tree*, int, bool, bool, bool);
    }* methods;
    byte pad[0x278];
    Entry* entries;
    unsigned limit;
    byte gap[32];
    int last;
    byte unused[0x28];
    Node* root;
    byte pad2[0x28];
    int selected;
    byte pad3[0xc];
    int anchor;
};
extern "C" void Append_14029F440(Picks*);
extern "C" void Range_140507180(Node*, Picks*, bool&, bool&, int, int);
}

// @decomp va=0x140509750 symbol=Tree_Range_140509750 status=cleaned name=vgui::TreeView::SelectRange subsys=vgui_and_input
extern "C" void Tree_Range_140509750(Tree* tree, int target)
{
    int start = tree->anchor;
    if (unsigned(start) >= tree->limit || start > tree->last ||
        (tree->entries[start].prev == start && tree->entries[start].next != start)) {
        tree->methods->Select(tree, target, true, true, true);
        return;
    }
    auto root = tree->root;
    if (!root)
        return;
    Picks picks;
    {
        bool done, finished, started;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&picks.storage.data), _mm_setzero_si128());
        done = false;
        finished = done;
        picks.storage.growSize = 0;
        picks.count = 0;
        started = false;
        if (root->id == start || root->id == target) {
            started = true;
            Append_14029F440(&picks);
            *static_cast<Node**>(picks.storage.data) = root;
            if (start == target)
                goto select;
        }
        if (root->expanded) {
            int count = root->count;
            for (int i = 0; i < count; ++i) {
                if (!done) {
                    Range_140507180(root->children[i], &picks, finished, started, start, target);
                    done = finished;
                }
            }
        }
    }
select:
    tree->methods->Post(
        reinterpret_cast<Tree*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(tree)))),
        new KeyValues("TreeViewStartRangeSelection"));
    tree->selected = 0;
    int count = picks.count;
    for (int i = 0; i < count; ++i)
        tree->methods->Select(tree, static_cast<Node**>(picks.storage.data)[i]->id, false, true, true);
    tree->methods->Post(
        reinterpret_cast<Tree*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(tree)))),
        new KeyValues("TreeViewFinishRangeSelection"));
}
