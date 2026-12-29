// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <math.h>
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <string.h>

// --- Merged from zqec_desc62.cpp ---
namespace src_m0 {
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

// @decomp va=0x140470890 symbol=PrintConVarDescription_140470890 status=cleaned name=sub_140470890 subsys=engine_core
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
} // namespace src_m0

// --- Merged from zqsl_reslist.cpp ---
namespace src_m1 {
namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct String
{
    const char* data;
    s64 capacity, grow, length;
    const char* Get() const { return length ? data : ""; }
};
struct Path { void* methods; byte flags; char name[256]; size_t length; };
struct Files;
extern "C"
{
    extern Object g_CommandLine_141F07600;
    extern bool g_Ready_167208B0D;
    extern bool g_Enabled_141F06E30;
    extern char g_Current_141F06E31[260];
    extern char g_Root_167EDD7B0[];
    extern Object* g_FileSystem_14D40B390;
    extern String g_Directory_141F06F70;
    extern String g_Game_141F06F90;
    extern Files g_Files_141F06F38;
    char* Copy_1411BD6D0(char*, const char*, size_t);
    char* Cat_1411C1A80(char*, const char*, size_t);
    void Lower_1411C1878(char*);
    void SetString_14047FA30(String*, const char*, size_t);
    void Format_14047CBE0(char*, size_t, const char*, ...);
    Path* FormatPath_140222110(Path*, const char*, ...);
    void OnAccess_14044ACB0(const char*, const char*);
    void Clear_14026B460(Files*);
    __declspec(dllimport) unsigned long GetCurrentDirectoryA(unsigned long, char*);
}

static FORCEINLINE Object* Command()
{
    return !g_Ready_167208B0D ? nullptr : &g_CommandLine_141F07600;
}

static FORCEINLINE void Normalize(char* path)
{
    for (; *path; ++path)
        if (*path == '/' || *path == '\\')
            *path = '\\';
}
}

// @decomp va=0x14044a8d0 symbol=InitResourceList_14044A8D0 status=cleaned name=InitResourceList subsys=engine_core
extern "C" DECOMP_NOINLINE void InitResourceList_14044A8D0(const char* directory)
{
    if (Call<0x20, const char*>(Command(), "-edit", nullptr) ||
        !Call<0x20, const char*>(Command(), "-makereslists", nullptr))
        return;
    g_Enabled_141F06E30 = true;
    // Reuse the incoming argument slot for the directory returned by the command line.
    directory = nullptr;
    if (Call<0x20, const char*>(Command(), "-reslistdir", &directory) && directory)
    {
        char path[260];
        Copy_1411BD6D0(path, directory, sizeof(path));
        path[259] = 0;
        ptrdiff_t len = strlen(path);
        if (len > 0 && (path[len - 1] == '\\' || path[len - 1] == '/'))
            path[len - 1] = 0;
        Lower_1411C1878(path);
        Normalize(path);
        if (ptrdiff_t(strlen(path)) > 0)
        {
            _ReadWriteBarrier();
            SetString_14047FA30(&g_Directory_141F06F70, path, strlen(path) + 1);
        }
    }
    const char* game = Call<0x48, const char*>(Command(), "-game", "R2");
    char gamePath[260], output[260];
    Format_14047CBE0(gamePath, sizeof(gamePath), "%s/%s", g_Root_167EDD7B0, game);
    Normalize(gamePath);
    Lower_1411C1878(gamePath);
    SetString_14047FA30(&g_Game_141F06F90, gamePath, strlen(gamePath) + 1);
    Format_14047CBE0(output, sizeof(output), "%s\\%s", g_Game_141F06F90.Get(), g_Directory_141F06F70.Get());
    Call<0xb0, void>(g_FileSystem_14D40B390, output, "GAME");
    Call<0x1a8, void>(g_FileSystem_14D40B390, OnAccess_14044ACB0);
    if (!Call<0x58, int>(Command(), "-startmap") && !Call<0x58, int>(Command(), "-startstage"))
    {
        Clear_14026B460(&g_Files_141F06F38);
        Path temp;
        Path* result = FormatPath_140222110(&temp, "%s\\%s\\%s", g_Game_141F06F90.Get(), g_Directory_141F06F70.Get(), "all.lst");
        Call<0xa0, void>(g_FileSystem_14D40B390, result->name, "GAME");
    }
    GetCurrentDirectoryA(260, g_Current_141F06E31);
    size_t len = strlen(g_Current_141F06E31);
    size_t add = 1;
    if (len + add >= 260)
        add = 259 - len;
    if (add)
        Cat_1411C1A80(g_Current_141F06E31, "\\", add)[259] = 0;
    Lower_1411C1878(g_Current_141F06E31);
}
} // namespace src_m1
