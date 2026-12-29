#include <intrin.h>
#include <string.h>
#include "tier1/utl_buffer_purge.h"

namespace
{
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
    byte pad[0x2d8];
    Node* root;
};
struct Output
{
    int* data;
    s64 capacity, grow;
    int count;
};
extern "C" void Grow_1401E9C50(Output*, s64);
extern "C" void Append_14029F440(Picks*);
extern "C" void Range_140507180(Node*, Picks*, bool&, bool&, int, int);
}

// @decomp va=0x140509aa0 symbol=Tree_GetRange_140509AA0 status=cleaned name=vgui::TreeView::GetItemsInRange subsys=vgui_and_input
extern "C" void Tree_GetRange_140509AA0(Tree* tree, int start, int target, Output* out)
{
    auto root = tree->root;
    struct Selection {
        bool finished;
        Picks picks;
    } selection;
    auto& picks = selection.picks;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&picks.storage.data), _mm_setzero_si128());
    picks.storage.growSize = 0;
    picks.count = 0;
    {
        bool done = false;
        auto& finished = selection.finished;
        finished = done;
        alignas(16) bool started = false;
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
    int count = picks.count;
    for (int i = 0; i < count; ++i) {
        auto item = static_cast<Node**>(picks.storage.data)[i];
        int index = out->count;
        s64 extra = index + 1 - out->capacity;
        if (extra > 0)
            Grow_1401E9C50(out, extra);
        ++out->count;
        out->data[index] = item->id;
    }
}
