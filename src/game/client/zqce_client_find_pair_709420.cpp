namespace
{
using Index = unsigned short;
struct Pair
{
    int key;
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

extern "C" Links& GetLinks_14070EDA0(Tree*, Index);
}

// @decomp va=0x140709420 symbol=ClientFindPair_140709420 status=cleaned name=sub_140709420 subsys=client_entities
extern "C" __declspec(noinline) Index ClientFindPair_140709420(Tree* tree, const int& key)
{
    Pair probe;
    probe.key = key;
    Index i = tree->root;
    while (i != 0xffff)
    {
        if (tree->less(probe, tree->nodes[i].data))
            i = GetLinks_14070EDA0(tree, i).left;
        else if (tree->less(tree->nodes[i].data, probe))
            i = GetLinks_14070EDA0(tree, i).right;
        else
            break;
    }
    return i;
}
