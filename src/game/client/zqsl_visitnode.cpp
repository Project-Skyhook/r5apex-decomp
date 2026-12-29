#include "tier0/platform.h"
namespace
{
struct Vec { float x, y, z; };
struct Node
{
    Vec min;
    unsigned children : 8, firstChild : 22;
    Vec max;
    unsigned count : 8, first : 22;
};
struct Tree { Node* nodes; unsigned* counts; };
struct Span { unsigned first, count; };
struct Result { Span spans[32768]; unsigned count; };
// The count array begins at the end of the first span buffer.
struct Counts { unsigned count; Span pad[32768]; };
extern "C" Counts g_Counts_1685F4A90[];
struct Variable { byte pad[0x6c]; int flags; };
struct Overlay
{
    struct Methods
    {
        byte pad[16];
        void (*Box)(Overlay*, Vec*, Vec*, Vec*, int, int, int, int, bool, float);
        byte gap[0xc0 - 24];
        void (*Text)(Overlay*, const Vec&, int, float, int, int, int, int, const char*, ...);
    } *methods;
};
extern "C" Tree* g_Tree_1685B4A80;
extern "C" void* g_Frustum_1685B4A88;
extern "C" Result g_Visible_1685B4A90[];
extern "C" Variable* g_Debug_142330728;
extern "C" Vec g_Origin_167215060;
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" __declspec(noalias) int Cull_140919600(void*, Node*, unsigned*);
}

// @decomp va=0x140919c60 symbol=VisitNode_140919C60 status=cleaned name=VisitVisibilityNode subsys=client_entities
extern "C" DECOMP_NOINLINE bool VisitNode_140919C60(int view, unsigned index, unsigned mask)
{
    Node& node = g_Tree_1685B4A80->nodes[index];
    int result = Cull_140919600(g_Frustum_1685B4A88, &node, &mask);
    if (!result)
        return false;
    unsigned children = node.children;
    unsigned count = node.count;
    if (result == 1)
    {
        unsigned first = node.firstChild;
        for (unsigned i = 0; i < children; ++i)
            VisitNode_140919C60(view, first + i, mask);
    }
    else if (children)
        count = g_Tree_1685B4A80->counts[index];
    if (count)
    {
        if (g_Debug_142330728->flags & 1)
        {
            g_Overlay_14D4ECC50->methods->Box(g_Overlay_14D4ECC50, &g_Origin_167215060, &node.min, &node.max, 0, 255, 0, 0, true, 0);
            float minX = node.min.x;
            float x = (minX + static_cast<volatile float&>(node.max.x));
            float y = (node.min.y + node.max.y);
            float z = (node.min.z + node.max.z);
            auto* methods = g_Overlay_14D4ECC50->methods;
            methods->Text(g_Overlay_14D4ECC50, Vec{x * 0.5f, y * 0.5f, z * 0.5f}, 0, 0.0f, 0, 255, 0, 255, "b%u", index);
        }
        Result& out = g_Visible_1685B4A90[view];
        Span& span = out.spans[g_Counts_1685F4A90[view].count];
        span.first = node.first;
        span.count = count;
        ++g_Counts_1685F4A90[view].count;
    }
    return true;
}
