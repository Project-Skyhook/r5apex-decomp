#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Var
{
    struct Methods
    {
        void* pad[2];
        bool (*Has)(Var*, int);
        void* pad2[3];
        const char* (*Name)(Var*);
        const char* (*Help)(Var*);
    }* methods;
    byte data[0x40];
    Var* parent;
    byte pad[0x18];
    float number;
    int integer;
};
struct FileSystem
{
    struct Methods
    {
        void* pad[29];
        int (*Print)(FileSystem*, void*, const char*, ...);
    }* methods;
};
struct Flag
{
    int mask;
    const char* name;
    const char* abbreviation;
};
extern "C"
{
extern Flag g_Flags_141716E60[16];
extern FileSystem* g_Files_14171A598;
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

// @decomp va=0x140212be0 symbol=PrintVar_140212BE0 status=matched name=sub_140212be0 subsys=engine_core
extern "C" DECOMP_NOINLINE void PrintVar_140212BE0(Var* var, bool write, void** file)
{
    struct Buffers
    {
        char text[32], value[32], field[64], description[128], flags[128], list[1024];
    } storage;
    storage.flags[0] = 0;
    storage.list[0] = 0;
    const intptr_t names = reinterpret_cast<intptr_t>(&g_Flags_141716E60) + offsetof(Flag, name);
    for (intptr_t p = names; p < names + intptr_t(sizeof(g_Flags_141716E60)); p += sizeof(Flag))
    {
        if (var->methods->Has(var, *reinterpret_cast<const int*>(p - 8)))
        {
            Format_14047CBE0(storage.text, sizeof(storage.text), ", %s", *reinterpret_cast<const char* const*>(p + 8));
            Append(storage.flags, storage.text);
            Format_14047CBE0(storage.field, sizeof(storage.field), "\"%s\",", *reinterpret_cast<const char* const*>(p));
        }
        else
            Format_14047CBE0(storage.field, sizeof(storage.field), ",");
        Append(storage.list, storage.field);
    }
    int integer = var->parent->integer;
    float number = var->parent->number;
    if (integer == int(number))
        Format_14047CBE0(storage.value, sizeof(storage.value), "%-8i", integer);
    else
        Format_14047CBE0(storage.value, sizeof(storage.value), "%-8.3f", number);
    if (write)
    {
        const char* help = var->methods->Help(var);
        storage.description[0] = 0;
        char* dest = storage.description;
        while (*help && dest - storage.description < 127)
        {
            _ReadBarrier();
            unsigned char c = *help++;
            *dest++ = c == '"' ? '\'' : c;
        }
        *dest = 0;
        g_Files_14171A598->methods->Print(g_Files_14171A598, *file, "\"%s\",\"%s\",%s,\"%s\"\n", var->methods->Name(var), storage.value, storage.list, storage.description);
    }
}
