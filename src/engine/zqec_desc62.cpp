// @decomp-flags /fp:precise
// @decomp-ltcg
#include <math.h>
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Var
{
    struct Methods
    {
        void* pad;
        bool (*Command)(Var*);
        bool (*Has)(Var*, int);
        void* pad2[3];
        const char* (*Name)(Var*);
        const char* (*Help)(Var*);
    }* methods;
    byte data[0x30];
    int flags;
    byte reserved[0xc];
    Var* parent;
    const char* initial;
    const char* text;
    byte pad[8];
    float number;
    int integer;
    bool hasMin;
    float minimum;
    bool hasMax;
    float maximum;
};
struct Flag
{
    int mask;
    const char* name;
};
extern "C"
{
extern Flag g_Flags_14171C1C0[10];
void Print_1404707D0(char*, size_t, const char*, ...);
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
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

int Format_14047CBE0(char*, size_t, const char*, ...);
char* Cat_1411C1A80(char*, const char*, size_t);
}
template<size_t N> static FORCEINLINE void Append(char (&out)[N], const char* text)
{
    size_t size = strlen(out);
    size_t length = strlen(text);
    if (size + length >= N)
        length = N - 1 - size;
    if (length)
        Cat_1411C1A80(out, text, length)[N - 1] = 0;
}
}

// @decomp va=0x140470890 symbol=PrintConVarDescription_140470890 status=matched name=sub_140470890 subsys=engine_core
extern "C" DECOMP_NOINLINE void PrintConVarDescription_140470890(Var* var)
{
    struct Buffers
    {
        char scratch[256];
        char output[4096];
    } b;
    b.output[0] = 0;
    if (!var->methods->Command(var))
    {
        float minimum = var->parent->minimum;
        bool hasMin = var->parent->hasMin;
        float maximum = var->parent->maximum;
        bool hasMax = var->parent->hasMax;
        if (var->methods->Has(var, 0x1000))
        {
            int integer = var->parent->integer;
            float number = var->parent->number;
            if (float(fabs(double(float(integer) - number))) < 1e-6)
                Format_14047CBE0(b.scratch, 256, "%d", integer);
            else
                Format_14047CBE0(b.scratch, 256, "%f", number);
        }
        else
        {
            const char* text = var->flags & 0x1000 ? "FCVAR_NEVER_AS_STRING" : var->parent->text ? var->parent->text : "";
            Format_14047CBE0(b.scratch, 256, "\"%s\"", text);
        }
        Print_1404707D0(b.output, 4096, "%s = %s", var->methods->Name(var), b.scratch);
        const char* initial = var->parent->initial;
        if (Compare_140466D30(b.scratch, initial))
            Print_1404707D0(b.output, 4096, " (default \"%s\")", initial);
        if (hasMin)
            Print_1404707D0(b.output, 4096, " min. %f", minimum);
        if (hasMax)
            Print_1404707D0(b.output, 4096, " max. %f", maximum);
    }
    else
        Print_1404707D0(b.output, 4096, "%s (cmd)", var->methods->Name(var));
    bool printed = false;
    Flag* current = g_Flags_14171C1C0;
    s64 remaining = 10;
    do
    {
        Flag& flag = *current;
        if (var->methods->Has(var, flag.mask))
        {
            if (!printed)
            {
                Format_14047CBE0(b.scratch, 128, " (%s", flag.name);
                printed = true;
            }
            else
                Format_14047CBE0(b.scratch, 128, ", %s", flag.name);
            Append(b.output, b.scratch);
        }
        ++current;
    } while (--remaining);
    if (printed)
        Append(b.output, ")");
    const char* help = var->methods->Help(var);
    if (help && *help)
    {
        for (;;)
        {
            int n = 0;
            while (*help && *help != '\n' && n < 4095)
                b.output[n++] = *help++;
            b.output[n] = 0;
            if (!*help)
                break;
            ++help;
        }
    }
}
