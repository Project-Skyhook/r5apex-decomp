// Squirrel compiler and lexer diagnostic reporting helpers
#include "tier0/platform.h"
#include <cstdarg>

namespace
{
using DiagnosticFn = void (*)(void*, const char*, va_list);

struct SourcePosition
{
    u8 pad[0x10];
    int line;
    int column;
};

struct DiagnosticState
{
    u8 pad[0x18];
    int line;
    int column;
};

struct Compiler
{
    u8 pad[0x4540];
    DiagnosticState* state;
    u8 reserved[8];
    DiagnosticFn report;
    void* context;
};

struct Lexer
{
    u8 pad[0x88];
    DiagnosticFn report;
    void* context;
};
}

// @decomp va=0x141084f60 symbol=SQCompiler_Report_141084F60 status=cleaned name=SQCompiler_Report subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQCompiler_Report_141084F60(Compiler* self, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    self->report(self->context, format, args);
    va_end(args);
}

// @decomp va=0x14108b3c0 symbol=SQLexer_Report_14108B3C0 status=cleaned name=SQLexer_Report subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQLexer_Report_14108B3C0(Lexer* self, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    self->report(self->context, format, args);
    va_end(args);
}

// @decomp va=0x141084f90 symbol=SQCompiler_ReportAt_141084F90 status=cleaned name=SQCompiler_ReportAt subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQCompiler_ReportAt_141084F90(Compiler* self, const SourcePosition* position, const char* format, ...)
{
    self->state->line = position->line;
    self->state->column = position->column;
    va_list args;
    va_start(args, format);
    self->report(self->context, format, args);
    va_end(args);
}
