// Source Engine codecs/miles script compiler: parses block statement sequences.
namespace
{
struct Compiler
{
    int state;
    int token;
    void* arena;
    char pad[0x24];
    int previous;
    unsigned line;
    unsigned column;
};

struct Node
{
    int kind;
    unsigned location;
    char pad[0x28];
    Node* children[1];
};

extern "C" Node EmptyNode_1423CAF48;
extern "C" void HandlePreprocessor_1410791A0(Compiler*);
extern "C" Node* NewNode_141087610(void*, int, int);
extern "C" Node* ParseStatement_14106FC50(Compiler*);
extern "C" void EndStatement_1410694C0(Compiler*);
extern "C" __declspec(noreturn) void Error_141068FB0(Compiler*, const char*);
}

// @decomp va=0x14106fa90 symbol=Miles_ParseStatements_14106FA90 status=cleaned name=SQCompiler::Statements subsys=audio_and_miles
extern "C" __declspec(noinline) Node* Miles_ParseStatements_14106FA90(Compiler* self)
{
    int token = self->token;
    while (token >= 0x160 && token <= 0x164)
    {
        HandlePreprocessor_1410791A0(self);
        token = self->token;
    }

    unsigned location = self->line | (self->column << 22);
    Node* statements[256];
    int count = 0;
    int groups = 0;
    while (self->token != '}' && self->token > 0 && self->token != 0x12c && self->token != 0x12d)
    {
        if (count >= 256)
        {
            if (groups >= 256)
                Error_141068FB0(self, "Too many statements");
            Node* group = NewNode_141087610(self->arena, 1, count - groups);
            for (int i = groups; i < count; ++i)
                group->children[i - groups] = statements[i];
            statements[groups++] = group;
            count = groups;
        }
        statements[count++] = ParseStatement_14106FC50(self);
        if (self->previous != '}' && self->previous != ';')
            EndStatement_1410694C0(self);
        token = self->token;
    }

    if (!count)
        return &EmptyNode_1423CAF48;
    Node* result = NewNode_141087610(self->arena, 2, count);
    result->location = location;
    for (int i = 0; i < count; ++i)
        result->children[i] = statements[i];
    return result;
}
