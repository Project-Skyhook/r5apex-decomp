// Source Engine vscript (codecs/miles): Miles_CreateStructure implementation.
namespace
{
struct Type
{
    int kind;
    int fields[2];
    int next;
};

struct Structure
{
    void* vtable;
    int references;
    char pad[0x3c];
    char fields[1];
};

struct Value
{
    __int64 tag;
    Structure* structure;
};

struct Context
{
    char pad[0x60];
    void* allocator;
};

struct Compiler
{
    char pad[0x390];
    Context* context;
};

extern "C" int GetFieldCount_140B2D190(const Type*, Value*, const Type*);
extern "C" Structure* AllocStructure_140B36160(void*, int);
extern "C" void InitFields_14106DFF0(Compiler*, const Type*, void*, bool, bool);
}

// @decomp va=0x14106eb90 symbol=Miles_CreateStructure_14106EB90 status=cleaned name=Miles_CreateStructure subsys=audio_and_miles
extern "C" __declspec(noinline) Value* Miles_CreateStructure_14106EB90(Compiler* compiler, Value* result, const Type* type, bool initialize)
{
    const Type* field = type;
    while (field->kind == 1)
        field += field->next;
    int count = GetFieldCount_140B2D190(type, result, field);
    Structure* structure = AllocStructure_140B36160(compiler->context->allocator, count);
    result->tag = 0x8200000;
    result->structure = structure;
    ++structure->references;
    InitFields_14106DFF0(compiler, type, structure->fields, true, initialize);
    return result;
}
