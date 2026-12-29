// @decomp-ltcg
// Source Engine tier1: KeyValues_WriteSection implementation.
#include "tier0/platform.h"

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
