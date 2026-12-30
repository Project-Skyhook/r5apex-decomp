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
struct Span { unsigned first, count; };
struct Result { Span spans[32768]; byte padding[4]; };
// The engine addresses each view count relative to the end of the first span buffer.
struct Counts { unsigned count; byte padding[sizeof(Span) * 32768]; };
static_assert(sizeof(Counts) == sizeof(Result), "Visibility buffer stride");
extern "C" Counts g_Counts_168CF4B20[];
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
extern "C" Node* g_Nodes_1693B4C08;
extern "C" unsigned* g_Sizes_1693B4C10;
extern "C" u64* g_Mask_168CB4B10;
extern "C" void* g_Frustum_168CB4B18;
extern "C" Result g_Visible_168CB4B20[];
extern "C" Variable* g_Debug_142330728;
extern "C" Vec g_Origin_167215060;
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" __declspec(noalias) int Cull_140919600(void*, Node*, unsigned*);
}

// @decomp va=0x140919690 symbol=VisitMaskedNode_140919690 status=cleaned name=VisitMaskedVisibilityNode subsys=client_entities
extern "C" DECOMP_NOINLINE bool VisitMaskedNode_140919690(int view, unsigned index, unsigned mask)
{
    Node& node = g_Nodes_1693B4C08[index];
    int result = Cull_140919600(g_Frustum_168CB4B18, &node, &mask);
    if (!result)
    {
        if (g_Debug_142330728->flags & 1)
        {
            g_Overlay_14D4ECC50->methods->Box(g_Overlay_14D4ECC50, &g_Origin_167215060, &node.min, &node.max, 255, 0, 0, 0, true, 0);
            float x = node.min.x + node.max.x;
            float y = (node.min.y + node.max.y);
            float z = (node.min.z + node.max.z);
            auto* methods = g_Overlay_14D4ECC50->methods;
            methods->Text(g_Overlay_14D4ECC50, Vec{x * 0.5f, y * 0.5f, z * 0.5f}, 0, 0.0f, 255, 0, 0, 255, "b%u", index);
        }
        return false;
    }
    unsigned children = node.children;
    unsigned count = node.count;
    if (result == 1)
    {
        unsigned first = node.firstChild;
        for (unsigned i = 0; i < children; ++i)
        {
            unsigned child = first + i;
            if (g_Mask_168CB4B10[child / 64] & (1ull << (child & 63)))
                VisitMaskedNode_140919690(view, child, mask);
        }
    }
    else if (children)
        count = g_Sizes_1693B4C10[index];
    if (count)
    {
        if (g_Debug_142330728->flags & 1)
        {
            g_Overlay_14D4ECC50->methods->Box(g_Overlay_14D4ECC50, &g_Origin_167215060, &node.min, &node.max, 0, 255, 0, 0, true, 0);
            float x = node.min.x + node.max.x;
            float y = (node.min.y + node.max.y);
            float z = (node.min.z + node.max.z);
            auto* methods = g_Overlay_14D4ECC50->methods;
            methods->Text(g_Overlay_14D4ECC50, Vec{x * 0.5f, y * 0.5f, z * 0.5f}, 0, 0.0f, 0, 255, 0, 255, "b%u", index);
        }
        Result& out = g_Visible_168CB4B20[view];
        Span& span = out.spans[g_Counts_168CF4B20[view].count];
        span.first = node.first;
        span.count = count;
        ++g_Counts_168CF4B20[view].count;
    }
    return true;
}
