// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <windows.h>

// --- Merged from ec3_kv_children_large.cpp ---
namespace src_u0 {
// Source Engine tier1: KeyValues__RecursiveSaveToFile implementation.
#define WIN32_LEAN_AND_MEAN

namespace
{
struct FileSystem
{
    virtual int Read(void*, size_t, void*) = 0;
    virtual int Write(const void*, size_t, void*) = 0;
};
struct KeyValues
{
    byte pad[3];
    byte nameLow;
    byte pad2[4];
    const char* text;
    const wchar_t* wide;
    union { int integer; float number; };
    byte pad3[12];
    signed char type;
    byte flags;
    u16 nameHigh;
    KeyValues* peer;
    KeyValues* child;
};
struct Buffer;
struct Symbols
{
    void** vtable;
};
extern "C" Symbols g_Symbols_141F105C0;
extern "C" void Put_14047EC90(Buffer*, const void*, size_t);
extern "C" void WriteEscaped_140473A50(KeyValues*, FileSystem*, void*, Buffer*, const char*);
extern "C" void WriteChildren_140473D60(KeyValues*, FileSystem*, void*, Buffer*, int);

template<int N>
FORCEINLINE void Write(FileSystem* fs, void* file, Buffer* buffer, const char (&text)[N])
{
    if (fs)
        fs->Write(text, N - 1, file);
    if (buffer)
        Put_14047EC90(buffer, text, N - 1);
}

static DECOMP_NOINLINE void WriteIndent(KeyValues*, FileSystem* fs, void* file, Buffer* buffer, int level)
{
    for (int i = 0; i < level; ++i)
        Write(fs, file, buffer, "\t");
}
}


static char g_Converted_16A289BC0[1024];
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" void KeyValues_WriteSection(KeyValues*, FileSystem*, void*, Buffer*, int);

static FORCEINLINE const char* Name(KeyValues* key)
{
    using Lookup = const char* (*)(Symbols*, int);
    return reinterpret_cast<Lookup>(g_Symbols_141F105C0.vtable[4])(
        &g_Symbols_141F105C0, (key->nameHigh << 8) | key->nameLow);
}

static void WriteData(KeyValues*, FileSystem* fs, void* file, Buffer* buffer, const char* text, size_t length)
{
    if (fs)
        fs->Write(text, length, file);
    if (buffer)
        Put_14047EC90(buffer, text, length);
}

static DECOMP_NOINLINE void WriteWideName(KeyValues*, FileSystem* fs, void* file, Buffer* buffer, const char* text, size_t length)
{
    if (fs)
        fs->Write(text, length, file);
    if (buffer)
        Put_14047EC90(buffer, text, length);
}

// @decomp va=0x140473d60 symbol=WriteChildren_140473D60 status=cleaned name=KeyValues__RecursiveSaveToFile subsys=engine_core
extern "C" DECOMP_NOINLINE void WriteChildren_140473D60(KeyValues* self, FileSystem* fs, void* file, Buffer* buffer, int level)
{
    for (KeyValues* key = self->child; key; key = key->peer)
    {
        if (key->child)
        {
            KeyValues_WriteSection(key, fs, file, buffer, level);
            continue;
        }
        switch (key->type)
        {
        case 1:
        {
            if (!key->text || !*key->text)
                break;
            WriteIndent(self, fs, file, buffer, level);
            Write(fs, file, buffer, "\"");
            WriteEscaped_140473A50(self, fs, file, buffer, Name(key));
            Write(fs, file, buffer, "\"\t\t\"");
            WriteEscaped_140473A50(self, fs, file, buffer, key->text);
            Write(fs, file, buffer, "\"\n");
            break;
        }
        case 2:
        {
            WriteIndent(self, fs, file, buffer, level);
            Write(fs, file, buffer, "\"");
            size_t length = strlen(Name(key));
            WriteData(self, fs, file, buffer, Name(key), length);
            Write(fs, file, buffer, "\"\t\t\"");
            char value[32];
            Format_14047CBE0(value, sizeof(value), "%d", key->integer);
            WriteData(self, fs, file, buffer, value, strlen(value));
            Write(fs, file, buffer, "\"\n");
            break;
        }
        case 3:
        {
            WriteIndent(self, fs, file, buffer, level);
            Write(fs, file, buffer, "\"");
            size_t length = strlen(Name(key));
            WriteData(self, fs, file, buffer, Name(key), length);
            Write(fs, file, buffer, "\"\t\t\"");
            char value[48];
            Format_14047CBE0(value, sizeof(value), "%f", key->number);
            WriteData(self, fs, file, buffer, value, strlen(value));
            Write(fs, file, buffer, "\"\n");
            break;
        }
        case 5:
        {
            const wchar_t* wide = key->wide;
            if (!wide)
                break;
            g_Converted_16A289BC0[0] = 0;
            int size = WideCharToMultiByte(CP_UTF8, 0, wide, -1, g_Converted_16A289BC0, 1024, nullptr, nullptr);
            g_Converted_16A289BC0[1023] = 0;
            if (!size)
                break;
            WriteIndent(self, fs, file, buffer, level);
            Write(fs, file, buffer, "\"");
            size_t length = strlen(Name(key));
            WriteWideName(self, fs, file, buffer, Name(key), length);
            Write(fs, file, buffer, "\"\t\t\"");
            WriteEscaped_140473A50(self, fs, file, buffer, g_Converted_16A289BC0);
            Write(fs, file, buffer, "\"\n");
            break;
        }
        case 7:
        {
            WriteIndent(self, fs, file, buffer, level);
            Write(fs, file, buffer, "\"");
            size_t length = strlen(Name(key));
            WriteData(self, fs, file, buffer, Name(key), length);
            Write(fs, file, buffer, "\"\t\t\"");
            char value[32];
            Format_14047CBE0(value, sizeof(value), "0x%016llX", *reinterpret_cast<const u64*>(key->text));
            WriteData(self, fs, file, buffer, value, strlen(value));
            Write(fs, file, buffer, "\"\n");
            break;
        }
        }
    }
}
} // namespace src_u0

// --- Merged from ec3_kv_section_large.cpp ---
namespace src_u1 {
// Source Engine tier1: KeyValues_WriteSection implementation.

namespace
{
struct FileSystem
{
    virtual int Read(void*, size_t, void*) = 0;
    virtual int Write(const void*, size_t, void*) = 0;
};
struct KeyValues
{
    byte pad[3];
    byte nameLow;
    byte pad2[4];
    const char* text;
    const wchar_t* wide;
    union { int integer; float number; };
    byte pad3[12];
    signed char type;
    byte flags;
    u16 nameHigh;
    KeyValues* peer;
    KeyValues* child;
};
struct Buffer;
struct Symbols
{
    void** vtable;
};
extern "C" Symbols g_Symbols_141F105C0;
extern "C" void Put_14047EC90(Buffer*, const void*, size_t);
extern "C" void WriteEscaped_140473A50(KeyValues*, FileSystem*, void*, Buffer*, const char*);
extern "C" void WriteChildren_140473D60(KeyValues*, FileSystem*, void*, Buffer*, int);

template<int N>
FORCEINLINE void Write(FileSystem* fs, void* file, Buffer* buffer, const char (&text)[N])
{
    if (fs)
        fs->Write(text, N - 1, file);
    if (buffer)
        Put_14047EC90(buffer, text, N - 1);
}

static DECOMP_NOINLINE void WriteIndent(KeyValues*, FileSystem* fs, void* file, Buffer* buffer, int level)
{
    for (int i = 0; i < level; ++i)
        Write(fs, file, buffer, "\t");
}
}


// @decomp va=0x140473ba0 symbol=KeyValues_WriteSection status=cleaned name=KeyValues_WriteSection subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_WriteSection(KeyValues* self, FileSystem* fs, void* file, Buffer* buffer, int level)
{
    WriteIndent(self, fs, file, buffer, level);
    Write(fs, file, buffer, "\"");
    using Lookup = const char* (*)(Symbols*, int);
    const char* name = self ? reinterpret_cast<Lookup>(g_Symbols_141F105C0.vtable[4])(
        &g_Symbols_141F105C0, (self->nameHigh << 8) | self->nameLow) : "";
    WriteEscaped_140473A50(self, fs, file, buffer, name);
    Write(fs, file, buffer, "\"\n");
    WriteIndent(self, fs, file, buffer, level);
    Write(fs, file, buffer, "{\n");
    WriteChildren_140473D60(self, fs, file, buffer, level + 1);
    WriteIndent(self, fs, file, buffer, level);
    Write(fs, file, buffer, "}\n");
}
} // namespace src_u1
