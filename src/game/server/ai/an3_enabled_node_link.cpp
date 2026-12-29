// Server AI has enabled node link.
#include "tier0/platform.h"

namespace
{
struct Link
{
    short from;
    short to;
    byte pad[6];
    bool enabled;
};
struct Node
{
    int id;
    byte pad[0x38 - 4];
    int* links;
    byte tail[0x50 - 0x40];
    int linkCount;
};
extern "C" Link** g_links_165DB18D0;
}

// @decomp va=0x140f28910 symbol=HasEnabledNodeLink_140F28910 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool HasEnabledNodeLink_140F28910(const Node* node, const Node* destination)
{
    int linkCount = node->linkCount;
    if (linkCount > 0)
    {
        ptrdiff_t count = linkCount;
        const int* links = node->links;
        Link** table = g_links_165DB18D0;
        ptrdiff_t i = 0;
        do
        {
            const Link* link = table[*links];
            if (link->enabled)
            {
                short target = link->from;
                if (node->id == target)
                    target = link->to;
                if (target == destination->id)
                    return true;
            }
            ++i;
            ++links;
        } while (i < count);
    }
    return false;
}

