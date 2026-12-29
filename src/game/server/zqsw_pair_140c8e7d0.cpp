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

extern "C" Links& GetLinks_140C8E7D0(Tree*, Index);
}

// @decomp va=0x140c7bb30 symbol=FindPair_140C7BB30 status=cleaned name=FindPair subsys=server_and_world
extern "C" __declspec(noinline) Index FindPair_140C7BB30(Tree* tree, void* const& key)
{
    Pair probe;
    probe.key = key;
    Index i = tree->root;
    while (i != 0xffff)
    {
        if (tree->less(probe, tree->nodes[i].data))
            i = GetLinks_140C8E7D0(tree, i).left;
        else if (tree->less(tree->nodes[i].data, probe))
            i = GetLinks_140C8E7D0(tree, i).right;
        else
            break;
    }
    return i;
}
