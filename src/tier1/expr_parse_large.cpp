// Source Engine tier1: MakeExpression implementation.
#include "tier0/platform.h"

namespace Expression
{
enum Kind { Conditional, Not, Constant };

struct Node
{
    Node* left;
    Node* right;
    Kind kind;
    union { char op; bool value; };
};

struct Evaluator
{
    Node* root;
    char token;
    const char* expression;
    int position;
    char identifier[128];
    bool (*getSymbol)(const char*);
    void (*syntaxError)(const char*);

    FORCEINLINE void NextToken()
    {
        while (expression[position] == ' ')
            ++position;
        token = expression[position++];
    }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* MemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE void Wrap(Node*& tree, Kind kind)
{
    Node* left = tree;
    tree = static_cast<Node*>(MemAlloc()->Alloc(sizeof(Node)));
    tree->left = left;
    tree->right = nullptr;
    tree->kind = kind;
}
extern "C" bool MakeTerm_1404720D0(Evaluator*, Node*&);
struct Message
{
    void* vtable;
    byte flags;
    char text[256];
    size_t length;

    FORCEINLINE operator const char*() const { return text; }
};
extern "C" Message* Format_140222110(Message*, const char*, ...);
}
using namespace Expression;

// @decomp va=0x1404721b0 symbol=MakeExpression_1404721B0 status=cleaned name=MakeExpression subsys=engine_core
extern "C" DECOMP_NOINLINE bool MakeExpression_1404721B0(Evaluator* e, Node*& tree)
{
    if (!MakeTerm_1404720D0(e, tree))
        return false;
    while (e->token == '|' || e->token == '&')
    {
        char op = e->token;
        char next = e->expression[e->position++];
        if ((next & op) != op)
        {
            if (e->syntaxError)
            {
                Message message;
                e->syntaxError(*Format_140222110(&message, "Bad expression operator: '%c%c', expected C style operator", op, next));
                return false;
            }
            break;
        }
        Wrap(tree, Conditional);
        tree->op = op;
        e->NextToken();
        if (!MakeTerm_1404720D0(e, tree->right))
            return false;
    }
    return true;
}
