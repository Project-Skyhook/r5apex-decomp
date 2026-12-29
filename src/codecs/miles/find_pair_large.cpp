// Source Engine vscript (codecs/miles): Miles_FindPair implementation.
namespace
{
using Index = unsigned short;
struct Pair
{
    void* key;
    void* value;
};

struct Links
{
    Index left, right, parent, color;
};

struct Node
{
    Links links;
    Pair data;
};

struct Tree
{
    bool (*less)(const Pair&, const Pair&);
    Node* nodes;
    char gap[16];
    Index root;
};

extern "C" Links& GetLinks_14105B150(Tree*, Index);
}

// @decomp va=0x14105acc0 symbol=Miles_FindPair_14105ACC0 status=cleaned name=Miles_FindPair subsys=audio_and_miles
extern "C" __declspec(noinline) Index Miles_FindPair_14105ACC0(Tree* tree, void* const& key)
{
    Pair probe;
    probe.key = key;
    Index i = tree->root;
    while (i != 0xffff)
    {
        if (tree->less(probe, tree->nodes[i].data))
            i = GetLinks_14105B150(tree, i).left;
        else if (tree->less(tree->nodes[i].data, probe))
            i = GetLinks_14105B150(tree, i).right;
        else
            break;
    }
    return i;
}
