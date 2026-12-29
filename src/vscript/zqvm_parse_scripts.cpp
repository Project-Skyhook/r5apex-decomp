// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>
namespace
{
static FORCEINLINE int CompareAscii(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
extern "C" {
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return CompareAscii(left, right);
}
}

struct Node
{
    const char* name;
    u32 type, count;
    union { s64 number; const char* text; const char** strings; };
    Node* next;
};
struct List { void* data; Node* head; };
using Resolver = bool (*)(const char*, int*, u64*, void*);
struct Options { int flags, mode; Resolver resolver; void* userData; };
struct Expression;
union Condition
{
    int value;
    byte active;
};
extern "C" bool ResolveSymbol_140C44FC0(const char*, int*, u64*, void*);
extern "C" bool ResolveSymbol_1408B0FC0(const char*, int*, u64*, void*);
extern "C" int Strcmp_1411C3A50(const char*, const char*);
extern "C" void* Parse_140438BB0(Options*, const char*, Expression**);
extern "C" int EvaluateExpression_1404384B0(Expression*);
extern "C" byte g_Pool_14171C180[];
extern "C" void (*g_Release_14171C188)(void*, void*);
extern "C" void Error_140464C60(const char*, ...);
}

// @decomp va=0x140c958e0 symbol=ParseScriptList_140C958E0 status=matched name=Script_ParseScriptList subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool ParseScriptList_140C958E0(int context, const char* file, const List* list,
    const char** scripts, int* __restrict count, const char** previous, int previousCount)
{
    Options options;
    options.mode = 3;
    options.flags = 0;
    options.resolver = context ? ResolveSymbol_1408B0FC0 : ResolveSymbol_140C44FC0;
    Node* node = list->head;
    if (!node)
        return true;
    if (!Strcmp_1411C3A50(node->name, "IsTestMap"))
        node = node->next;
    for (; node; node = node->next)
    {
        if (!strcmp(node->name, "When"))
        {
            Condition result;
            result.active = false;
            if (node->type == 2)
            {
                Expression* expr;
                if (!Parse_140438BB0(&options, node->text, &expr))
                    Error_140464C60("Error parsing \"When\" condition in \"%s\"\n", file);
                Expression* parsed = expr;
                result.value = EvaluateExpression_1404384B0(parsed);
                if (parsed)
                    g_Release_14171C188(g_Pool_14171C180, parsed);
                result.active = result.value > 0;
            }
            else if (node->type == 16)
                result.active = node->number > 0;
            else
                Error_140464C60("Expected string or bool value for \"When\" in \"%s\"\n", file);
            node = node->next;
            if (!node || strcmp(node->name, "Scripts"))
                Error_140464C60("\"When\" not followed by \"Scripts\" in \"%s\"\n", node->name, file);
            if (node->type != 0x1002 && (node->type != 0x1004 || node->count > 0))
                Error_140464C60("Expected array of strings in \"%s\"\n", file);
            if (result.active)
            {
                if (node->count + *count > 1024)
                    Error_140464C60("Too many scripts in \"%s\"; increase MAX_SCRIPT_FILES_TO_LOAD\n", file);
                for (u32 i = 0; i < node->count; ++i)
                {
                    const char*& name = node->strings[i];
                    for (int j = 0; j < *count; ++j)
                        if (!Compare_140466D30(name, scripts[j]))
                            Error_140464C60("Script \"%s\" is being loaded more than once from \"%s\"\n", name, file);
                    for (int j = 0; j < previousCount; ++j)
                        if (!Compare_140466D30(name, previous[j]))
                            Error_140464C60("Script \"%s\" is being loaded from \"%s\" but was already loaded from a different script list\n", name, file);
                    if (!CompareAscii(name, "init.nut"))
                        Error_140464C60("Script \"%s\" in \"%s\" has already been loaded from code\n", name, file);
                    scripts[*count] = name;
                    ++*count;
                }
            }
        }
        else
            Error_140464C60("Unexpected key \"%s\" in \"%s\"\n", node->name, file);
    }
    return true;
}
