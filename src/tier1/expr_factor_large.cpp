// Source Engine tier1: CExpressionEvaluator::MakeFactor implementation.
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

struct Message
{
    void* vtable;
    byte flags;
    char text[256];
    size_t length;

    FORCEINLINE operator const char*() const { return text; }
};
extern "C" Message* Format_140222110(Message*, const char*, ...);
extern "C" bool MakeExpression_1404721B0(Evaluator*, Node*&);
extern "C" int IsAlnum_1411BAC6C(int);
extern "C" int IsDigit_1411BADD8(int);
extern "C" int ToInt_1411ADD80(const char*);

static FORCEINLINE bool ReadIdentifier(Evaluator* e, char token)
{
    if (token == '$')
    {
        e->identifier[0] = token;
        int i = 1;
        while ((IsAlnum_1411BAC6C(e->expression[e->position]) ||
                e->expression[e->position] == '_') && i < 128)
        {
            e->identifier[i] = e->expression[e->position];
            ++e->position;
            ++i;
        }
        if (i >= 127)
            return false;
        e->identifier[i] = 0;
        return true;
    }
    else if (IsDigit_1411BADD8(token))
    {
        e->identifier[0] = token;
        int i = 1;
        while (IsDigit_1411BADD8(e->expression[e->position]) && i < 128)
        {
            e->identifier[i] = e->expression[e->position];
            ++e->position;
            ++i;
        }
        if (i >= 127)
            return false;
        e->identifier[i] = 0;
        return true;
    }
    else
        return false;
}
}
using namespace Expression;

// @decomp va=0x140471e70 symbol=MakeFactor_140471E70 status=cleaned name=CExpressionEvaluator::MakeFactor subsys=engine_core
extern "C" DECOMP_NOINLINE bool MakeFactor_140471E70(Evaluator* e, Node*& tree)
{
    if (e->token == '(')
    {
        e->NextToken();
        if (!MakeExpression_1404721B0(e, tree))
            return false;
    }
    else if (ReadIdentifier(e, e->token))
    {
        tree = static_cast<Node*>(MemAlloc()->Alloc(sizeof(Node)));
        tree->left = nullptr;
        tree->right = nullptr;
        tree->kind = Constant;
        if (IsDigit_1411BADD8(e->identifier[0]))
            tree->value = ToInt_1411ADD80(e->identifier) != 0;
        else
            tree->value = e->getSymbol(e->identifier);
    }
    else if (e->token == '!')
        return true;
    else
    {
        if (e->syntaxError)
        {
            Message message;
            e->syntaxError(*Format_140222110(&message, "Bad expression token: %c", e->token));
        }
        return false;
    }
    e->NextToken();
    return true;
}
